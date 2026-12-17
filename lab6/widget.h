#ifndef WIDGET_H
#define WIDGET_H

#include <QOpenGLWidget>
#include <QOpenGLFunctions_1_0>
#include <QMatrix4x4>
#include <QVector3D>
#include <QVector>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QString>

class Widget : public QOpenGLWidget, protected QOpenGLFunctions_1_0
{
    Q_OBJECT
public:
    explicit Widget(QWidget *parent = nullptr);
    ~Widget() override;


    void setTranslation(float tx, float ty, float tz);
    void setScale(float sx, float sy, float sz);
    void setRotationAxis(const QVector3D &axis, float angleDeg);
    void resetTransformations();

    QMatrix4x4 modelMatrix() const;
    QString    modelMatrixString() const;


    enum ProjectionMode {
        Perspective = 0,
        OrthoXY,
        OrthoXZ,
        OrthoYZ
    };
    void setProjectionMode(ProjectionMode m);
    ProjectionMode projectionMode() const { return m_projMode; }

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

    void mousePressEvent(QMouseEvent *e) override;
    void mouseMoveEvent(QMouseEvent *e) override;
    void wheelEvent(QWheelEvent *e) override;

private:
    void buildLetterA();
    void drawAxes();
    void drawEdges();
    void drawProjectionAxes();
    void updateProjectionMatrix();
    QMatrix4x4 currentViewMatrix() const;



    QVector<QVector3D>      m_vertices;
    QVector<QPair<int,int>> m_edges;


    QVector3D m_translation {0, 0, 0};
    QVector3D m_scale       {1, 1, 1};
    QVector3D m_rotAxis     {0, 1, 0};
    float     m_rotAngleDeg = 0.0f;


    QMatrix4x4 m_projection;
    QMatrix4x4 m_view;
    float m_rotX = 20.0f;
    float m_rotY = 30.0f;
    float m_distance = 6.0f;
    QPoint m_lastPos;


    ProjectionMode m_projMode = Perspective;
};

#endif // WIDGET_H