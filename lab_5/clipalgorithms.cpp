#include "clipalgorithms.h"
#include <QtMath>
#include <algorithm>

namespace Clip {

bool aabbOverlaps(const QPointF& a, const QPointF& b, const QRectF& r) {
    double minX = std::min(a.x(), b.x());
    double maxX = std::max(a.x(), b.x());
    double minY = std::min(a.y(), b.y());
    double maxY = std::max(a.y(), b.y());
    if (maxX < r.left()   || minX > r.right())  return false;
    if (maxY < r.top()    || minY > r.bottom()) return false;
    return true;
}

std::optional<QPair<QPointF, QPointF>>
liangBarsky(QPointF a, QPointF b, const QRectF& r) {
    double dx = b.x() - a.x();
    double dy = b.y() - a.y();
    double p[4] = {-dx, dx, -dy, dy};
    double q[4] = {a.x() - r.left(), r.right() - a.x(),
                   a.y() - r.top(),  r.bottom() - a.y()};

    double u1 = 0.0, u2 = 1.0;
    for (int i = 0; i < 4; ++i) {
        if (qFuzzyIsNull(p[i])) {
            if (q[i] < 0) return std::nullopt;
        } else {
            double t = q[i] / p[i];
            if (p[i] < 0) {
                if (t > u2) return std::nullopt;
                if (t > u1) u1 = t;
            } else {
                if (t < u1) return std::nullopt;
                if (t < u2) u2 = t;
            }
        }
    }
    return qMakePair(QPointF(a.x() + u1 * dx, a.y() + u1 * dy),
                     QPointF(a.x() + u2 * dx, a.y() + u2 * dy));
}

double signedArea(const QVector<QPointF>& poly) {
    double s = 0.0;
    for (int i = 0; i < poly.size(); ++i) {
        QPointF a = poly[i];
        QPointF b = poly[(i + 1) % poly.size()];
        s += a.x() * b.y() - b.x() * a.y();
    }
    return s / 2.0;
}

bool pointInConvexPolygon(const QPointF& p, const QVector<QPointF>& poly) {
    if (poly.size() < 3) return false;
    double sgn = (signedArea(poly) >= 0) ? 1.0 : -1.0;
    for (int i = 0; i < poly.size(); ++i) {
        QPointF P1 = poly[i];
        QPointF P2 = poly[(i + 1) % poly.size()];
        double nx = -sgn * (P2.y() - P1.y());
        double ny =  sgn * (P2.x() - P1.x());
        if (nx * (p.x() - P1.x()) + ny * (p.y() - P1.y()) < 0)
            return false;
    }
    return true;
}


std::optional<QPair<QPointF, QPointF>>
cyrusBeck(QPointF a, QPointF b, const QVector<QPointF>& poly) {
    if (poly.size() < 3) return std::nullopt;

    double dx = b.x() - a.x();
    double dy = b.y() - a.y();
    double tE = 0.0, tL = 1.0;


    double area = signedArea(poly);
    if (qFuzzyIsNull(area)) return std::nullopt;
    double sign = (area > 0) ? 1.0 : -1.0;

    for (int i = 0; i < poly.size(); ++i) {
        QPointF P1 = poly[i];
        QPointF P2 = poly[(i + 1) % poly.size()];


        double edgeX = P2.x() - P1.x();
        double edgeY = P2.y() - P1.y();


        double nx = -sign * edgeY;
        double ny =  sign * edgeX;


        double W = nx * (a.x() - P1.x()) + ny * (a.y() - P1.y());
        double D = nx * dx + ny * dy;

        if (qFuzzyIsNull(D)) {
            if (W < 0) return std::nullopt;
        } else {
            double t = -W / D;
            if (D > 0) {
                if (t > tE) tE = t;
            }
            else {
                if (t < tL) tL = t;
            }
        }
    }

    if (tE > tL + 1e-7) return std::nullopt;

    return qMakePair(QPointF(a.x() + tE * dx, a.y() + tE * dy),
                     QPointF(a.x() + tL * dx, a.y() + tL * dy));
}
}