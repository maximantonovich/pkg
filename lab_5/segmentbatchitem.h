#pragma once
#include <QGraphicsItem>
#include <QVector>
#include <QLineF>
#include <QColor>

class SegmentBatchItem : public QGraphicsItem {
public:
    explicit SegmentBatchItem(QGraphicsItem* parent = nullptr);

    void setLines(const QVector<QLineF>& sceneLines);
    void setColor(const QColor& c) { m_color = c; update(); }
    void clear();
    int  count() const { return m_lines.size(); }

    QRectF boundingRect() const override;
    void paint(QPainter* painter,
               const QStyleOptionGraphicsItem* option,
               QWidget* widget) override;

    int type() const override { return UserType + 100; }

private:
    QVector<QLineF> m_lines;
    QColor          m_color = Qt::blue;
    QRectF          m_bbox;
};