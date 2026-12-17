#ifndef RASTERENGINE_H
#define RASTERENGINE_H

#include "VirtualGrid.h"
#include <QPoint>

class RasterEngine
{
public:
    RasterEngine();

    static void drawStepByStep(VirtualGrid& g, QPoint p0, QPoint p1);
    static void drawDDA(VirtualGrid& g, QPoint p0, QPoint p1);
    static void drawBresenhamLine(VirtualGrid& g, QPoint p0, QPoint p1);
    static void drawWuLine(VirtualGrid& g, QPoint p0, QPoint p1);
    static void drawBresenhamCircle(VirtualGrid& g, QPoint c, int radius);
};

#endif // RASTERENGINE_H