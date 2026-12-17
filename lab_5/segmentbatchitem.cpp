#include "segmentbatchitem.h"
#include <QPainter>
#include <algorithm>
#include <QStyleOptionGraphicsItem>

SegmentBatchItem::SegmentBatchItem(QGraphicsItem* parent) : QGraphicsItem(parent) {
    setFlag(ItemUsesExtendedStyleOption, true);
    setAcceptedMouseButtons(Qt::NoButton);
}

void SegmentBatchItem::setLines(const QVector<QLineF>& sceneLines) {
    prepareGeometryChange();
    m_lines = sceneLines;
    if (m_lines.isEmpty()) {
        m_bbox = QRectF();
    } else {
        qreal minX = m_lines[0].x1(), maxX = minX;
        qreal minY = m_lines[0].y1(), maxY = minY;
        for (const auto& l : m_lines) {
            minX = std::min({minX, l.x1(), l.x2()});
            maxX = std::max({maxX, l.x1(), l.x2()});
            minY = std::min({minY, l.y1(), l.y2()});
            maxY = std::max({maxY, l.y1(), l.y2()});
        }
        m_bbox = QRectF(QPointF(minX, minY), QPointF(maxX, maxY));
    }
    update();
}

void SegmentBatchItem::clear() {
    prepareGeometryChange();
    m_lines.clear();
    m_bbox = QRectF();
    update();
}

QRectF SegmentBatchItem::boundingRect() const {
    return m_bbox.adjusted(-2, -2, 2, 2);
}

void SegmentBatchItem::paint(QPainter* painter,
                             const QStyleOptionGraphicsItem*,
                             QWidget*) {
    if (m_lines.isEmpty()) return;

    painter->setRenderHint(QPainter::Antialiasing, false);
    QPen pen(m_color);
    pen.setWidthF(1.5);
    painter->setPen(pen);

    painter->drawLines(m_lines);
}