#include "clipscene.h"
#include "clipalgorithms.h"
#include <QPen>
#include <QBrush>
#include <QFont>
#include <QGraphicsSceneMouseEvent>
#include <QtMath>
#include <algorithm>
#include <numeric>


namespace {
constexpr double kGridStep = 50.0;
}


VertexHandle::VertexHandle(ClipScene* scene, Kind kind, int index, const QPointF& scenePos)
    : QGraphicsEllipseItem(-6, -6, 12, 12),
    m_scene(scene), m_kind(kind), m_index(index)
{
    setPos(scenePos);
    setBrush(QBrush(Qt::magenta));
    setPen(QPen(Qt::black, 1));
    setZValue(120);
    setAcceptedMouseButtons(Qt::LeftButton);
}

void VertexHandle::mousePressEvent(QGraphicsSceneMouseEvent* e) {
    e->accept();
    m_scene->beginHandleDrag(int(m_kind), m_index);
}
void VertexHandle::mouseMoveEvent(QGraphicsSceneMouseEvent* e) {
    e->accept();
    m_scene->updateHandleDrag(e->scenePos());
}
void VertexHandle::mouseReleaseEvent(QGraphicsSceneMouseEvent* e) {
    e->accept();
    m_scene->endHandleDrag();
}


ClipRectItem::ClipRectItem(ClipScene* scene, const QRectF& sceneRect)
    : QGraphicsRectItem(sceneRect), m_scene(scene)
{
    setPen(QPen(Qt::darkRed, 2));
    setBrush(QBrush(QColor(255, 220, 220, 40)));
    setZValue(100);
    setAcceptedMouseButtons(Qt::LeftButton);
}
void ClipRectItem::mousePressEvent(QGraphicsSceneMouseEvent* e) {
    e->accept();
    m_scene->beginBodyDrag(e->scenePos());
}
void ClipRectItem::mouseMoveEvent(QGraphicsSceneMouseEvent* e) {
    e->accept();
    m_scene->updateBodyDrag(e->scenePos());
}
void ClipRectItem::mouseReleaseEvent(QGraphicsSceneMouseEvent* e) {
    e->accept();
    m_scene->endBodyDrag();
}


ClipPolygonItem::ClipPolygonItem(ClipScene* scene, const QPolygonF& scenePoly)
    : QGraphicsPolygonItem(scenePoly), m_scene(scene)
{
    setPen(QPen(Qt::darkRed, 2));
    setBrush(QBrush(QColor(255, 220, 220, 40)));
    setZValue(100);
    setAcceptedMouseButtons(Qt::LeftButton);
}
void ClipPolygonItem::mousePressEvent(QGraphicsSceneMouseEvent* e) {
    e->accept();
    m_scene->beginBodyDrag(e->scenePos());
}
void ClipPolygonItem::mouseMoveEvent(QGraphicsSceneMouseEvent* e) {
    e->accept();
    m_scene->updateBodyDrag(e->scenePos());
}
void ClipPolygonItem::mouseReleaseEvent(QGraphicsSceneMouseEvent* e) {
    e->accept();
    m_scene->endBodyDrag();
}


ClipScene::ClipScene(QObject* parent) : QGraphicsScene(parent) {
    setSceneRect(0, 0, 1200, 800);
    setBackgroundBrush(Qt::white);

    // m_worldBounds инициализирован в заголовке через worldRect().
    recalcTransform();

    m_recomputeTimer = new QTimer(this);
    m_recomputeTimer->setSingleShot(true);
    m_recomputeTimer->setInterval(16);
    connect(m_recomputeTimer, &QTimer::timeout, this, [this]{
        m_recomputePending = false;
        computeClipping();
        refreshResultItems();
        emitClipInfo();
    });
}

// ---------------------------------------------------------------------------
// Позиция мирового начала координат на экране.
// Считается один раз из статических границ мира, чтобы всё помещалось
// с отступами. От данных не зависит.
// ---------------------------------------------------------------------------
void ClipScene::recalcTransform() {
    const double margin = 60.0;
    const QRectF w = AxesBounds;

    double availW = 1200.0 - 2 * margin;
    double availH = 800.0  - 2 * margin;
    if (w.width() > 0 && w.height() > 0) {
        double fit = std::min(availW / w.width(), availH / w.height());
        if (fit > 0) m_scale = std::min(m_scale, fit);
    }

    m_ox = margin - w.left() * m_scale;
    m_oy = margin + w.bottom() * m_scale;
}

void ClipScene::setData(const InputData& data) {
    m_data = data;
    m_clipRect = data.clipRect;
    m_clipPoly = data.polygon;
    m_mode = data.hasPolygon() ? Polygon : Rect;


    m_grid.build(m_data.segmentCoords, m_data.segmentCount, AxesBounds, 64, 64);

    m_totalSegments = m_data.segmentCount;
    m_aabbRejected  = 0;

    recalcTransform();
    rebuildStatic();
    computeClipping();
    refreshResultItems();

    if (m_mode == Rect) emit clipRectChanged(m_clipRect);
    else                emit clipPolygonChanged(m_clipPoly);
}

void ClipScene::setScale(double s) {
    m_scale = s;
    recalcTransform();
    rebuildStatic();
    computeClipping();
    refreshResultItems();
    emitClipInfo();
}

void ClipScene::setMode(ClipMode m) {
    if (m_mode == m) return;

    if (m == Polygon && m_clipPoly.size() < 3) {
        QPointF c = m_clipRect.center();
        double w = m_clipRect.width()  / 2.0;
        double h = m_clipRect.height() / 2.0;
        m_clipPoly = {
            QPointF(c.x() - w, c.y()),
            QPointF(c.x(),     c.y() + h),
            QPointF(c.x() + w, c.y()),
            QPointF(c.x(),     c.y() - h)
        };
    }
    m_mode = m;

    rebuildStatic();
    computeClipping();
    refreshResultItems();

    if (m_mode == Rect) emit clipRectChanged(m_clipRect);
    else                emit clipPolygonChanged(m_clipPoly);
}

void ClipScene::clearResults() {
    m_clippedLines.clear();
    m_aabbRejected = 0;
    if (m_resultBatch) m_resultBatch->clear();
}


void ClipScene::beginBodyDrag(const QPointF& scenePos) {
    if (m_dragKind != DragNone) return;
    m_dragKind       = DragBody;
    m_dragStartScene = scenePos;
    m_dragRectStart  = m_clipRect;
    m_dragPolyStart  = m_clipPoly;
}

void ClipScene::updateBodyDrag(const QPointF& scenePos) {
    if (m_dragKind != DragBody) return;

    QPointF delta = scenePos - m_dragStartScene;
    double dwx =  delta.x() / m_scale;
    double dwy = -delta.y() / m_scale;

    if (m_mode == Rect) {
        m_clipRect = m_dragRectStart.translated(dwx, dwy);
    } else {
        m_clipPoly = m_dragPolyStart;
        for (auto& p : m_clipPoly) { p.rx() += dwx; p.ry() += dwy; }
    }
    updateClipperItemGeometry();
    scheduleRecompute();
}

void ClipScene::endBodyDrag() {
    if (m_dragKind != DragBody) return;
    m_dragKind = DragNone;
}

void ClipScene::beginHandleDrag(int kind, int index) {
    if (m_dragKind != DragNone) return;
    m_dragKind        = DragHandle;
    m_dragHandleKind  = kind;
    m_dragHandleIndex = index;
    m_dragRectStart   = m_clipRect;
    m_dragPolyStart   = m_clipPoly;
}

void ClipScene::updateHandleDrag(const QPointF& scenePos) {
    if (m_dragKind != DragHandle) return;

    QPointF world = toWorld(scenePos);

    if (m_dragHandleKind == int(VertexHandle::RectCorner)) {
        QRectF r = m_dragRectStart;
        double x1 = r.left(), x2 = r.right();
        double y1 = r.top(),  y2 = r.bottom();
        switch (m_dragHandleIndex) {
        case 0: x1 = world.x(); y1 = world.y(); break;
        case 1: x2 = world.x(); y1 = world.y(); break;
        case 2: x2 = world.x(); y2 = world.y(); break;
        case 3: x1 = world.x(); y2 = world.y(); break;
        }
        if (x1 > x2) std::swap(x1, x2);
        if (y1 > y2) std::swap(y1, y2);
        double minDim = 1.0 / m_scale;
        if (x2 - x1 < minDim) x2 = x1 + minDim;
        if (y2 - y1 < minDim) y2 = y1 + minDim;
        m_clipRect = QRectF(QPointF(x1, y1), QPointF(x2, y2));
    } else {
        m_clipPoly = m_dragPolyStart;
        if (m_dragHandleIndex >= 0 && m_dragHandleIndex < m_clipPoly.size())
            m_clipPoly[m_dragHandleIndex] = world;
    }
    updateClipperItemGeometry();
    scheduleRecompute();
}

void ClipScene::endHandleDrag() {
    if (m_dragKind != DragHandle) return;
    m_dragKind = DragNone;
    m_dragHandleIndex = -1;
}

void ClipScene::scheduleRecompute() {
    if (m_recomputePending) return;
    m_recomputePending = true;
    m_recomputeTimer->start();
}


void ClipScene::updateClipperItemGeometry() {
    if (m_mode == Rect && m_clipRectItem) {
        QPointF tl = toScene(QPointF(m_clipRect.left(),  m_clipRect.bottom()));
        QPointF br = toScene(QPointF(m_clipRect.right(), m_clipRect.top()));
        QRectF sr = QRectF(tl, br).normalized();
        m_clipRectItem->setRect(sr);

        QPointF c[4] = { sr.topLeft(), sr.topRight(),
                        sr.bottomRight(), sr.bottomLeft() };
        for (int i = 0; i < m_handles.size() && i < 4; ++i)
            m_handles[i]->setPos(c[i]);
    } else if (m_mode == Polygon && m_clipPolyItem) {
        QPolygonF sp;
        for (const auto& p : m_clipPoly) sp << toScene(p);
        m_clipPolyItem->setPolygon(sp);
        for (int i = 0; i < m_handles.size() && i < sp.size(); ++i)
            m_handles[i]->setPos(sp[i]);
    }
}

void ClipScene::emitClipInfo() {
    if (m_mode == Rect) emit clipRectChanged(m_clipRect);
    else                emit clipPolygonChanged(m_clipPoly);

    emit statusMessage(QString("%1: видимых %2 из %3"));
}

void ClipScene::rebuildStatic() {
    clear();
    m_clipRectItem = nullptr;
    m_clipPolyItem = nullptr;
    m_baseBatch = nullptr;
    m_resultBatch = nullptr;
    m_handles.clear();

    drawGrid();
    drawAxes();
    drawBasePolygon();

    m_baseBatch = new SegmentBatchItem;
    m_baseBatch->setColor(Qt::darkGreen);
    addItem(m_baseBatch);
    m_baseBatch->setZValue(10);
    drawBaseSegments();

    m_resultBatch = new SegmentBatchItem;
    m_resultBatch->setColor(Qt::blue);
    addItem(m_resultBatch);
    m_resultBatch->setZValue(110);

    rebuildClipper();
}

void ClipScene::rebuildClipper() {
    if (m_clipRectItem) { removeItem(m_clipRectItem); delete m_clipRectItem; m_clipRectItem = nullptr; }
    if (m_clipPolyItem) { removeItem(m_clipPolyItem); delete m_clipPolyItem; m_clipPolyItem = nullptr; }
    for (auto* h : m_handles) { if (h) { removeItem(h); delete h; } }
    m_handles.clear();

    if (m_mode == Rect) {
        m_clipRectItem = new ClipRectItem(this, QRectF());
        addItem(m_clipRectItem);
        m_clipRectItem->setPos(0, 0);

        for (int i = 0; i < 4; ++i) {
            auto* h = new VertexHandle(this, VertexHandle::RectCorner, i, QPointF());
            addItem(h);
            m_handles.push_back(h);
        }
    } else if (m_mode == Polygon && m_clipPoly.size() >= 3) {
        m_clipPolyItem = new ClipPolygonItem(this, QPolygonF());
        addItem(m_clipPolyItem);
        m_clipPolyItem->setPos(0, 0);

        for (int i = 0; i < m_clipPoly.size(); ++i) {
            auto* h = new VertexHandle(this, VertexHandle::PolyVertex, i, QPointF());
            addItem(h);
            m_handles.push_back(h);
        }
    }
    updateClipperItemGeometry();
}


void ClipScene::computeClipping() {
    m_clippedLines.clear();

    auto fillCandidates = [&](const QRectF& queryRect, QVector<int>& out) {
        out.clear();
        if (!m_useAABB || m_grid.isEmpty()) {
            out.resize(m_totalSegments);
            std::iota(out.begin(), out.end(), 0);
            return;
        }
        const QRectF r = queryRect.normalized().intersected(m_grid.bounds());
        if (r.isEmpty()) return;
        m_grid.query(r, out);
    };


    auto pushClippedToWorld = [&](const QPointF& p1, const QPointF& p2) {
        auto w = Clip::liangBarsky(p1, p2, AxesBounds);
        if (!w) return;
        m_clippedLines.push_back(QLineF(toScene(w->first), toScene(w->second)));
    };

    if (m_mode == Rect) {
        QVector<int> candidates;
        fillCandidates(m_clipRect, candidates);

        m_clippedLines.reserve(candidates.size());
        for (int i : candidates) {
            QPointF a = m_data.a(i), b = m_data.b(i);
            auto r = Clip::liangBarsky(a, b, m_clipRect);
            if (!r) continue;
            pushClippedToWorld(r->first, r->second);
        }
        m_aabbRejected = m_totalSegments - candidates.size();
    } else {
        if (m_clipPoly.size() >= 3) {
            QRectF polyBBox = QRectF(m_clipPoly[0], QSizeF(0,0));
            for (const auto& p : m_clipPoly) polyBBox = polyBBox.united(QRectF(p, QSizeF(0,0)));
            polyBBox = polyBBox.adjusted(-1, -1, 1, 1);

            QVector<int> candidates;
            fillCandidates(polyBBox, candidates);

            m_clippedLines.reserve(candidates.size());
            for (int i : candidates) {
                QPointF a = m_data.a(i), b = m_data.b(i);
                auto r = Clip::cyrusBeck(a, b, m_clipPoly);
                if (!r) continue;
                pushClippedToWorld(r->first, r->second);
            }
            m_aabbRejected = m_totalSegments - candidates.size();
        } else {
            m_aabbRejected = m_totalSegments;
        }
    }
}


void ClipScene::applyClipping() {
    computeClipping();
    refreshResultItems();
    emitClipInfo();
}


void ClipScene::clearResultItems() {
    if (m_resultBatch) m_resultBatch->clear();
}

void ClipScene::refreshResultItems() {
    if (!m_resultBatch) return;
    m_resultBatch->setLines(m_clippedLines);
}


void ClipScene::drawGrid() {
    if (AxesBounds.isNull() || AxesBounds.isEmpty()) return;

    QPen gridPen(QColor(230, 230, 230));
    const QRectF& w = AxesBounds;

    for (double x = std::ceil(w.left() / kGridStep) * kGridStep;
         x <= w.right() + 1e-9; x += kGridStep) {
        addLine(QLineF(toScene(QPointF(x, w.top())),
                       toScene(QPointF(x, w.bottom()))), gridPen);
    }
    for (double y = std::ceil(w.top() / kGridStep) * kGridStep;
         y <= w.bottom() + 1e-9; y += kGridStep) {
        addLine(QLineF(toScene(QPointF(w.left(),  y)),
                       toScene(QPointF(w.right(), y))), gridPen);
    }
}

void ClipScene::drawAxes() {
    if (AxesBounds.isNull() || AxesBounds.isEmpty()) return;

    const QRectF& w = AxesBounds;

    QPen axisPen(Qt::black, 1.5);
    addLine(QLineF(toScene(QPointF(w.left(),  0)),
                   toScene(QPointF(w.right(), 0))), axisPen);
    addLine(QLineF(toScene(QPointF(0, w.top())),
                   toScene(QPointF(0, w.bottom()))), axisPen);

    QFont f = font(); f.setPointSize(8); setFont(f);
    QPen tickPen(Qt::black);

    double axisY = 0.0;
    if (axisY < w.top() || axisY > w.bottom()) axisY = w.top();

    int idx = 0;
    const int maxTicks = 40;
    for (double x = std::ceil(w.left() / kGridStep) * kGridStep;
         x <= w.right() && idx < maxTicks; x += kGridStep, ++idx) {
        QPointF p0 = toScene(QPointF(x, axisY));
        addLine(QLineF(p0 + QPointF(0, -4), p0 + QPointF(0, 4)), tickPen);
        auto* t = addText(QString::number(x, 'g', 6));
        t->setDefaultTextColor(Qt::darkGray);
        t->setPos(p0 + QPointF(-15, 5));
    }

    double axisX = 0.0;
    if (axisX < w.left() || axisX > w.right()) axisX = w.left();

    idx = 0;
    for (double y = std::ceil(w.top() / kGridStep) * kGridStep;
         y <= w.bottom() && idx < maxTicks; y += kGridStep, ++idx) {
        QPointF p0 = toScene(QPointF(axisX, y));
        addLine(QLineF(p0 + QPointF(-4, 0), p0 + QPointF(4, 0)), tickPen);
        auto* t = addText(QString::number(y, 'g', 6));
        t->setDefaultTextColor(Qt::darkGray);
        t->setPos(p0 + QPointF(-30, -8));
    }

    auto* lx = addText("X");
    lx->setPos(toScene(QPointF(w.right(), axisY)) + QPointF(5, -18));
    auto* ly = addText("Y");
    ly->setPos(toScene(QPointF(axisX, w.top())) + QPointF(5, -5));
}

void ClipScene::drawBaseSegments() {
    if (!m_baseBatch) return;

    QVector<QLineF> lines;
    lines.reserve(m_data.segmentCount);

    for (int i = 0; i < m_data.segmentCount; ++i) {
        QPointF a = m_data.a(i);
        QPointF b = m_data.b(i);


        auto clipped = Clip::liangBarsky(a, b, AxesBounds);
        if (!clipped) continue;

        lines.push_back(QLineF(toScene(clipped->first), toScene(clipped->second)));
    }

    m_baseBatch->setLines(lines);
}

void ClipScene::drawBasePolygon() {
    if (m_mode == Polygon) return;
    if (!m_data.hasPolygon()) return;

    QPolygonF sp;
    for (const auto& p : m_data.polygon) sp << toScene(p);
    addPolygon(sp, QPen(Qt::darkYellow, 1.5, Qt::DashLine), QBrush(Qt::NoBrush));
}