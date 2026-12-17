#pragma once
#include <QPointF>
#include <QRectF>
#include <QVector>
#include <optional>
#include <QPair>

namespace Clip {

bool aabbOverlaps(const QPointF& a, const QPointF& b, const QRectF& r);

std::optional<QPair<QPointF, QPointF>>
liangBarsky(QPointF a, QPointF b, const QRectF& r);

std::optional<QPair<QPointF, QPointF>>
cyrusBeck(QPointF a, QPointF b, const QVector<QPointF>& poly);

double signedArea(const QVector<QPointF>& poly);
bool pointInConvexPolygon(const QPointF& p, const QVector<QPointF>& poly);

} // namespace Clip