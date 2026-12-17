#pragma once
#include <QVector>
#include <QPointF>
#include <QRectF>
#include <QString>

struct InputData {
    QVector<float> segmentCoords;
    int segmentCount = 0;

    QRectF clipRect;
    QVector<QPointF> polygon;

    bool hasPolygon() const { return polygon.size() >= 3; }

    inline QPointF a(int i) const { return QPointF(segmentCoords[4*i+0], segmentCoords[4*i+1]); }
    inline QPointF b(int i) const { return QPointF(segmentCoords[4*i+2], segmentCoords[4*i+3]); }
};

bool parseInputFile(const QString& path, InputData& out, QString& err);