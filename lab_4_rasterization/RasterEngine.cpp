#include "RasterEngine.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <utility>

RasterEngine::RasterEngine() {}


void RasterEngine::drawStepByStep(VirtualGrid& g, QPoint p1, QPoint p2)
{

    int dx = std::abs(p2.x() - p1.x());
    int dy = std::abs(p2.y() - p1.y());


    if(p1.x() == p2.x())
    {
        int j = std::max(p1.y(), p2.y());
        for(int i = std::min(p1.y(), p2.y()); i <= j; i++)
        {
            g.set(p1.x(), i, 255);
        }
        return;
    }

    float k = float((p2.y() - p1.y())) / float((p2.x() - p1.x()));
    float b = p1.y() - k* p1.x();




    if(dx >= dy)
    {
        int j = std::max(p1.x(), p2.x());
        for(int i = std::min(p1.x(),p2.x());i <= j; i++)
        {
            float y = k*i + b;
            g.set(i, (int)(std::round(y)), 255);
        }
    }
    else
    {
        int j = std::max(p1.y(), p2.y());
        for(int i = std::min(p1.y(),p2.y());i <= j; i++)
        {
            float x=(i - b)/k;
            g.set(int(std::round(x)), i, 255);
        }
    }

}




void RasterEngine::drawDDA(VirtualGrid& g, QPoint p1, QPoint p2)
{


    int dx = p2.x() - p1.x();
    int dy = p2.y() - p1.y();

    int steps = std::max(std::abs(dx), std::abs(dy));


    if (steps == 0)
    {
        g.set(p1.x(), p1.y(), 1);
        return;
    }

    float xInc = (float)(dx) / steps;
    float yInc = (float)(dy) / steps;

    float x = p1.x();
    float y = p1.y();

    for (int i = 0; i <= steps; ++i) {
        g.set((int)(std::floor(x + 0.5)), (int)(std::floor(y + 0.5)), 255);
        x += xInc;
        y += yInc;
    }
}







void RasterEngine::drawBresenhamLine(VirtualGrid& g, QPoint p1, QPoint p2)
{
    int x0 = p1.x(), y0 = p1.y();
    int x1 = p2.x(), y1 = p2.y();

    int dx = std::abs(x1 - x0);
    int dy = std::abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;

    int x = x0, y = y0;


    if (dx >= dy)
    {
        int D = 2 * dy - dx;
        for (int i = 0; i <= dx; ++i)
        {
            g.set(x, y, 255);
            if (D < 0)
            {
                D += 2 * dy;
            } else
            {
                y += sy;
                D += 2 * dy - 2 * dx;
            }
            x += sx;
        }
    }

    else
    {
        int D = 2 * dx - dy;
        for (int i = 0; i <= dy; ++i)
        {
            g.set(x, y, 255);
            if (D < 0)
            {
                D += 2 * dx;
            } else
            {
                x += sx;
                D += 2 * dx - 2 * dy;
            }
            y += sy;
        }
    }
}







static inline double fpart(double x)
{
    return x - std::floor(x);
}

static inline double rfpart(double x)
{
    return 1.0 - fpart(x);
}

static inline uint8_t toAlpha(double brightness)
{
    double clamped = std::clamp(brightness, 0.0, 1.0);
    return static_cast<uint8_t>(std::round(clamped * 255.0));
}

static inline void plotWu(VirtualGrid& g, bool steep, int x, int y, double brightness)
{
    uint8_t a = toAlpha(brightness);
    if (a == 0) return;

    if (steep)
    {
        uint8_t prev = g.get(y, x);
        g.set(y, x, std::max(prev, a));
    }
    else
    {
        uint8_t prev = g.get(x, y);
        g.set(x, y, std::max(prev, a));
    }
}

void RasterEngine::drawWuLine(VirtualGrid& g, QPoint p1, QPoint p2)
{
    double x0 = static_cast<double>(p1.x());
    double y0 = static_cast<double>(p1.y());
    double x1 = static_cast<double>(p2.x());
    double y1 = static_cast<double>(p2.y());

    bool steep = std::abs(y1 - y0) > std::abs(x1 - x0);

    if (steep)
    {
        std::swap(x0, y0);
        std::swap(x1, y1);
    }
    if (x0 > x1)
    {
        std::swap(x0, x1);
        std::swap(y0, y1);
    }

    double dx = x1 - x0;
    double dy = y1 - y0;
    double gradient = (dx == 0.0) ? 1.0 : dy / dx;


    double xend = std::round(x0);
    double yend = y0 + gradient * (xend - x0);
    double xgap = rfpart(x0 + 0.5);
    int xpxl1 = static_cast<int>(xend);
    int ypxl1 = static_cast<int>(std::floor(yend));

    plotWu(g, steep, xpxl1, ypxl1, rfpart(yend) * xgap);
    plotWu(g, steep, xpxl1, ypxl1 + 1, fpart(yend) * xgap);

    double intery = yend + gradient;


    xend = std::round(x1);
    yend = y1 + gradient * (xend - x1);
    xgap = fpart(x1 + 0.5);
    int xpxl2 = static_cast<int>(xend);
    int ypxl2 = static_cast<int>(std::floor(yend));

    plotWu(g, steep, xpxl2, ypxl2, rfpart(yend) * xgap);
    plotWu(g, steep, xpxl2, ypxl2 + 1, fpart(yend) * xgap);


    for (int x = xpxl1 + 1; x < xpxl2; ++x)
    {
        int yFloor = static_cast<int>(std::floor(intery));
        plotWu(g, steep, x, yFloor, rfpart(intery));
        plotWu(g, steep, x, yFloor + 1, fpart(intery));
        intery += gradient;
    }
}










static inline void set8(VirtualGrid& g, int cx, int cy, int x, int y)
{
    g.set(cx + x, cy + y, 255);
    g.set(cx + y, cy + x, 255);
    g.set(cx + y, cy - x, 255);
    g.set(cx + x, cy - y, 255);
    g.set(cx - x, cy - y, 255);
    g.set(cx - y, cy - x, 255);
    g.set(cx - y, cy + x, 255);
    g.set(cx - x, cy + y, 255);
}

void RasterEngine::drawBresenhamCircle(VirtualGrid& g, QPoint center, int R)
{
    if (R < 0) return;

    int x = 0;
    int y = R;
    int D = 3 - 2 * R;




    g.set(center.x(), center.y(), 255);
    while (x <= y)
    {
        set8(g, center.x(), center.y(), x, y);

        if (D < 0)
        {
            D += 4 * x + 6;
        }
        else
        {
            D += 4 * (x - y) + 10;
            y -= 1;
        }
        x += 1;
    }
}