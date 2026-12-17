#include "widget.h"
#include <QtMath>



Widget::Widget(QWidget *parent) : QOpenGLWidget(parent)
{
    buildLetterA();
}

Widget::~Widget() {}


void Widget::buildLetterA()
{

    const float w1 = 1.0f; // длина нижней стороны
    const float w2 = 0.2f; // длина верхней
    const float w3 = 0.25f; // длина отверстия снизу
    const float w4 = 0.18f; // длина перекладины
    const float h1 = 2.0f; // высота буквы
    const float depth = 0.4f; // глубина Z
    const float h2top  = 1.0f;    // верх перекладины
    const float h2bot  = 0.4f;    // низ перекладины
    const float h3base = 1.0f;    // основание треугольника (зазор 0.2 над перекладиной)
    const float h3top  = 1.8f;    // вершина треугольника


    QVector<QVector3D> front;
    front << QVector3D(-w1,  0.0f,  0.0f)   // 0
          << QVector3D(-w2,  h1,    0.0f)   // 1
          << QVector3D( w2,  h1,    0.0f)   // 2
          << QVector3D( w1,  0.0f,  0.0f)   // 3
          << QVector3D( w3,  0.0f,  0.0f)   // 4
          << QVector3D( -w3,  0.0f,  0.0f)   // 5
         // << QVector3D( w4,  h2top, 0.0f)   // 6: правый верх перекладины
          << QVector3D( w4,  h2bot, 0.0f)   // 7(6): правый низ перекладины
          << QVector3D(-w4,  h2bot, 0.0f)   // 8(7): левый низ перекладины
          //<< QVector3D(-w4,  h2top, 0.0f)   // 9: левый верх перекладины
          << QVector3D( w4,  h3base,0.0f)   // 10(8): правый угол основания треугольника
          << QVector3D( 0.0f,h3top, 0.0f)   // 11(9): вершина треугольника
          << QVector3D(-w4,  h3base,0.0f);  // 12(10): левый угол основания треугольника

    // Задняя грань
    QVector<QVector3D> back;
    for (const QVector3D &v : front) back << QVector3D(v.x(), v.y(), -depth);
    for (QVector3D &v : front)       v.setZ(depth);

    m_vertices.clear(); m_edges.clear();
    for (const auto &v : front) m_vertices << v;
    for (const auto &v : back)  m_vertices << v;

    const int N = front.size();   // = 12


    m_edges
        // Внешний контур буквы
        << QPair<int,int>(0,1)     // левая внешняя ножка
        << QPair<int,int>(1,2)     // верх буквы
        << QPair<int,int>(2,3)     // правая внешняя ножка
        << QPair<int,int>(3,4)     // низ правой ножки
        << QPair<int,int>(4,6)     // правая ножка до верха перекладины
        << QPair<int,int>(5,7)
        << QPair<int,int>(5,0)     // левая ножка до основания

        // Перекладина
         //<< QPair<int,int>(6,9)  // ВЕРХ перекладины
       /* << QPair<int,int>(6,7) */    // правая сторона
        << QPair<int,int>(6,7)     // нижняя сторона
        /*<< QPair<int,int>(8,9) */    // левая сторона
        // верхняя сторона уже нарисована (5,8) выше

        // Внутренний треугольник
        << QPair<int,int>(8,9)    // правая сторона
        << QPair<int,int>(9,10)   // левая сторона
        << QPair<int,int>(10,8);   // основание

    // ------------------------------------------------------------
    //  Задняя грань: копия передних рёбер со сдвигом на N
    // ------------------------------------------------------------
    const int frontEdges = m_edges.size();
    for (int i = 0; i < frontEdges; ++i)
        m_edges << QPair<int,int>(m_edges[i].first + N,
                                   m_edges[i].second + N);

    for (int i = 0; i < N; ++i)
        m_edges << QPair<int,int>(i, i + N);
}

void Widget::setTranslation(float tx, float ty, float tz)
{
    m_translation = QVector3D(tx, ty, tz);
    update();
}

void Widget::setScale(float sx, float sy, float sz)
{
    m_scale = QVector3D(sx, sy, sz);
    update();
}

void Widget::setRotationAxis(const QVector3D &axis, float angleDeg)
{
    m_rotAxis = axis.normalized();
    m_rotAngleDeg = angleDeg;
    update();
}

void Widget::resetTransformations()
{
    m_translation = QVector3D(0, 0, 0);
    m_scale       = QVector3D(1, 1, 1);
    m_rotAxis     = QVector3D(0, 1, 0);
    m_rotAngleDeg = 0.0f;
    update();
}

QMatrix4x4 Widget::modelMatrix() const
{
    QMatrix4x4 m;
    m.translate(m_translation);
    m.rotate(m_rotAngleDeg, m_rotAxis);
    m.scale(m_scale);
    return m;
}

QMatrix4x4 Widget::currentViewMatrix() const
{
    if (m_projMode == Perspective) {
        return m_view;
    }


    QMatrix4x4 v;
    if (m_projMode == OrthoXY) {
        v.lookAt(QVector3D(0, 0, 100),
                 QVector3D(0, 1, 0),
                 QVector3D(0, 1, 0));
    } else if (m_projMode == OrthoXZ) {
        v.lookAt(QVector3D(0, 10, 0),
                 QVector3D(0, 1, 0),
                 QVector3D(0, 0, 1));
    } else if (m_projMode == OrthoYZ) {
        v.lookAt(QVector3D(10, 0, 0),
                 QVector3D(0, 1, 0),
                 QVector3D(0, 1, 0));
    }
    return v;
}


QString Widget::modelMatrixString() const
{
    QMatrix4x4 m = modelMatrix();
    QString s;
    s += "Итоговая матрица преобразования (Model):\n\n";
    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 4; ++col)
            s += QString("%1").arg(m(row, col), 8, 'f', 3);
        s += "\n";
    }
    s += QString("\nПеренос: (%1, %2, %3)\n")
             .arg(m_translation.x()).arg(m_translation.y()).arg(m_translation.z());
    s += QString("Масштаб: (%1, %2, %3)\n")
             .arg(m_scale.x()).arg(m_scale.y()).arg(m_scale.z());
    s += QString("Ось вращения: (%1, %2, %3), угол: %4°")
             .arg(m_rotAxis.x(), 0, 'f', 3)
             .arg(m_rotAxis.y(), 0, 'f', 3)
             .arg(m_rotAxis.z(), 0, 'f', 3)
             .arg(m_rotAngleDeg, 0, 'f', 1);
    return s;
}


void Widget::setProjectionMode(ProjectionMode m)
{
    m_projMode = m;
    updateProjectionMatrix();
    update();
}


void Widget::updateProjectionMatrix()
{
    const int w = width();
    const int h = height();
    float aspect = float(w) / float(h ? h : 1);

    m_projection.setToIdentity();
    if (m_projMode == Perspective) {
        m_projection.perspective(45.0f, aspect, 0.1f, 100.0f);
    } else {
        const float halfH = 3.0f;
        const float halfW = halfH * aspect;
        m_projection.ortho(-halfW, halfW, -halfH, halfH, 0.1f, 100.0f);
    }
}


void Widget::initializeGL()
{
    if (!initializeOpenGLFunctions()) {
        qWarning("QOpenGLFunctions_1_0 not available!");
    }
    glClearColor(0.12f, 0.12f, 0.15f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LINE_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
}

void Widget::resizeGL(int /*w*/, int /*h*/)
{
    updateProjectionMatrix();
}

void Widget::paintGL()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    m_view.setToIdentity();
    float yaw   = qDegreesToRadians(m_rotY);
    float pitch = qDegreesToRadians(m_rotX);
    QVector3D eye(
        m_distance * qCos(pitch) * qSin(yaw),
        m_distance * qSin(pitch),
        m_distance * qCos(pitch) * qCos(yaw)
        );
    QVector3D up(0.0f, 1.0f, 0.0f);
    if (qAbs(m_rotX) > 89.0f) up = QVector3D(0.0f, -1.0f, 0.0f);
    m_view.lookAt(eye, QVector3D(0, 1, 0), up);

    if (m_projMode == Perspective) {
        drawAxes();
    } else {
        drawProjectionAxes();
    }

    drawEdges();
}


void Widget::drawAxes()
{
    QMatrix4x4 mvp = m_projection * m_view;

    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(mvp.constData());
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glColor3f(1, 0, 0); glVertex3f(0, 0, 0); glVertex3f(3, 0, 0);
    glColor3f(0, 1, 0); glVertex3f(0, 0, 0); glVertex3f(0, 3, 0);
    glColor3f(0.3f, 0.6f, 1.0f); glVertex3f(0, 0, 0); glVertex3f(0, 0, 3);
    glEnd();
    glLineWidth(1.0f);
}


void Widget::drawProjectionAxes()
{
    QMatrix4x4 mvp = m_projection * currentViewMatrix();
    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(mvp.constData());
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glLineWidth(1.5f);
    glBegin(GL_LINES);
    if (m_projMode == OrthoXY) {
        glColor3f(1, 0, 0); glVertex3f(-3, 0, 0); glVertex3f(3, 0, 0);
        glColor3f(0, 1, 0); glVertex3f(0, -3, 0); glVertex3f(0, 3, 0);
    } else if (m_projMode == OrthoXZ) {
        glColor3f(1, 0, 0); glVertex3f(-3, 0, 0); glVertex3f(3, 0, 0);
        glColor3f(0.3f, 0.6f, 1.0f); glVertex3f(0, 0, -3); glVertex3f(0, 0, 3);
    } else if (m_projMode == OrthoYZ) {
        glColor3f(0, 1, 0); glVertex3f(0, -3, 0); glVertex3f(0, 3, 0);
        glColor3f(0.3f, 0.6f, 1.0f); glVertex3f(0, 0, -3); glVertex3f(0, 0, 3);
    }
    glEnd();
    glLineWidth(1.0f);
}


void Widget::drawEdges()
{
    QMatrix4x4 model = modelMatrix();

    QMatrix4x4 center;
    center.translate(0.0f, -1.0f, 0.0f);

    QMatrix4x4 mvp = m_projection * currentViewMatrix() * center * model;

    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(mvp.constData());
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glLineWidth(2.0f);
    glColor3f(0.95f, 0.85f, 0.2f);
    glBegin(GL_LINES);
    for (const auto &e : m_edges) {
        const QVector3D &a = m_vertices[e.first];
        const QVector3D &b = m_vertices[e.second];
        glVertex3f(a.x(), a.y(), a.z());
        glVertex3f(b.x(), b.y(), b.z());
    }
    glEnd();

    glPointSize(5.0f);
    glColor3f(1.0f, 0.4f, 0.4f);
    glBegin(GL_POINTS);
    for (const QVector3D &v : m_vertices)
        glVertex3f(v.x(), v.y(), v.z());
    glEnd();
}


void Widget::mousePressEvent(QMouseEvent *e) { m_lastPos = e->pos(); }

void Widget::mouseMoveEvent(QMouseEvent *e)
{

    if (m_projMode != Perspective) {
        m_lastPos = e->pos();
        return;
    }

    QPoint delta = e->pos() - m_lastPos;
    m_rotY += delta.x() * 0.5f;
    m_rotX += delta.y() * 0.5f;
    m_rotX = qBound(-89.9f, m_rotX, 89.9f);
    m_lastPos = e->pos();
    update();
}

void Widget::wheelEvent(QWheelEvent *e)
{
    m_distance += (e->angleDelta().y() > 0) ? -0.3f : 0.3f;
    m_distance = qBound(2.0f, m_distance, 20.0f);
    update();
}



