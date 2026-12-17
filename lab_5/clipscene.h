#pragma once
#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include <QGraphicsPolygonItem>
#include <QGraphicsEllipseItem>
#include <QRectF>
#include <QVector>
#include <QPointF>
#include <QLineF>
#include <QTimer>
#include "inputdata.h"
#include "segmentgrid.h"
#include "segmentbatchitem.h"

class ClipScene;

class VertexHandle : public QGraphicsEllipseItem {
public:
    enum Kind { RectCorner = 0, PolyVertex = 1 };
    VertexHandle(ClipScene* scene, Kind kind, int index, const QPointF& scenePos);
    int  index() const { return m_index; }
    Kind kind()  const { return m_kind; }
protected:
    void mousePressEvent(QGraphicsSceneMouseEvent* e) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent* e) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent* e) override;
private:
    ClipScene* m_scene;
    Kind       m_kind;
    int        m_index;
};

class ClipRectItem : public QGraphicsRectItem {
public:
    ClipRectItem(ClipScene* scene, const QRectF& sceneRect);
protected:
    void mousePressEvent(QGraphicsSceneMouseEvent* e) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent* e) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent* e) override;
private:
    ClipScene* m_scene;
};

class ClipPolygonItem : public QGraphicsPolygonItem {
public:
    ClipPolygonItem(ClipScene* scene, const QPolygonF& scenePoly);
protected:
    void mousePressEvent(QGraphicsSceneMouseEvent* e) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent* e) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent* e) override;
private:
    ClipScene* m_scene;
};

class ClipScene : public QGraphicsScene {
    Q_OBJECT
public:
    enum ClipMode { Rect, Polygon };
    enum DragKind { DragNone, DragBody, DragHandle };


    static constexpr double AxesLeft   = -100.0;
    static constexpr double AxesRight  =  700.0;
    static constexpr double AxesTop    = -100.0;
    static constexpr double AxesBottom =  600.0;

    static QRectF worldRect() {
        return QRectF(QPointF(AxesLeft, AxesTop),
                      QPointF(AxesRight, AxesBottom));
    }

    explicit ClipScene(QObject* parent = nullptr);

    void setData(const InputData& data);
    void applyClipping();
    void clearResults();
    void setScale(double s);
    double scale() const { return m_scale; }

    void setUseAABB(bool on) { m_useAABB = on; }
    bool useAABB() const { return m_useAABB; }

    void setMode(ClipMode m);
    ClipMode mode() const { return m_mode; }

    QRectF clipRect() const { return m_clipRect; }
    QVector<QPointF> clipPolygon() const { return m_clipPoly; }
    QRectF worldBounds() const { return AxesBounds; }

    void beginBodyDrag(const QPointF& scenePos);
    void updateBodyDrag(const QPointF& scenePos);
    void endBodyDrag();
    void beginHandleDrag(int kind, int index);
    void updateHandleDrag(const QPointF& scenePos);
    void endHandleDrag();

signals:
    void statusMessage(const QString& msg);
    void clipRectChanged(const QRectF& r);
    void clipPolygonChanged(const QVector<QPointF>& poly);

private:
    friend class ClipRectItem;
    friend class ClipPolygonItem;
    friend class VertexHandle;

    void computeClipping();
    void refreshResultItems();
    void clearResultItems();
    void rebuildStatic();
    void rebuildClipper();
    void updateClipperItemGeometry();
    void emitClipInfo();
    void scheduleRecompute();
    void recalcTransform();

    void drawAxes();
    void drawGrid();
    void drawBaseSegments();
    void drawBasePolygon();

    inline QPointF toScene(QPointF w) const {
        return QPointF(m_ox + w.x() * m_scale,
                       m_oy - w.y() * m_scale);
    }
    inline QPointF toWorld(QPointF s) const {
        return QPointF((s.x() - m_ox) / m_scale,
                       (m_oy - s.y()) / m_scale);
    }

    InputData m_data;
    SegmentGrid m_grid;

    double m_scale = 1.0;
    double m_ox = 80.0, m_oy = 620.0;

    bool      m_useAABB = true;
    ClipMode  m_mode    = Rect;

    QRectF           m_clipRect;
    QVector<QPointF> m_clipPoly;


    QRectF AxesBounds = worldRect();

    QVector<QLineF> m_clippedLines;

    ClipRectItem*    m_clipRectItem = nullptr;
    ClipPolygonItem* m_clipPolyItem = nullptr;
    QVector<VertexHandle*> m_handles;

    SegmentBatchItem* m_baseBatch   = nullptr;
    SegmentBatchItem* m_resultBatch = nullptr;

    DragKind m_dragKind = DragNone;
    QPointF  m_dragStartScene;
    QRectF   m_dragRectStart;
    QVector<QPointF> m_dragPolyStart;
    int      m_dragHandleIndex = -1;
    int      m_dragHandleKind  = 0;

    QTimer* m_recomputeTimer = nullptr;
    bool    m_recomputePending = false;

    int m_aabbRejected  = 0;
    int m_totalSegments = 0;
};