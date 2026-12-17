#include "CanvasWidget.h"
#include <QPainter>
#include <QPaintEvent>
#include <QWheelEvent>
#include <QFont>
#include <algorithm>
#include <cmath>
#include <cstdint>

CanvasWidget::CanvasWidget(QWidget *parent) : QWidget(parent)
{
    setMinimumSize(400, 300);
    setAutoFillBackground(true);
    setFocusPolicy(Qt::StrongFocus);
}

void CanvasWidget::setGrid(VirtualGrid* g)
{
    grid_ = g;
    resetView();
}

void CanvasWidget::setScale(double s)
{
    scale_ = std::max(0.5, s);
    update();
}

void CanvasWidget::resetView()
{
    scale_ = 8.0;
    offsetX_ = 0.0;
    offsetY_ = 0.0;
    update();
}


void CanvasWidget::zoomAt(double screenX, double screenY, double factor)
{

    double gx = screenToGridX(screenX);
    double gy = screenToGridY(screenY);

    double newScale = scale_ * factor;
    newScale = std::clamp(newScale, 0.5, 80.0);

    offsetX_ = screenX - gx * newScale;
    offsetY_ = screenY - gy * newScale;
    scale_   = newScale;

    update();
}

void CanvasWidget::wheelEvent(QWheelEvent* event)
{

    const int delta = event->angleDelta().y();
    if (delta == 0) { event->ignore(); return; }


    double factor = std::pow(1.15, delta / 120.0);

    QPointF pos = event->position();
    zoomAt(pos.x(), pos.y(), factor);

    event->accept();
}


void CanvasWidget::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.fillRect(rect(), Qt::white);
    if (!grid_) return;

    drawGrid(p);
    drawPixels(p);
    drawAxes(p);
    drawLabels(p);
}


void CanvasWidget::drawGrid(QPainter& p)
{
    p.setPen(QPen(QColor(220, 220, 220), 1));
    int w = grid_->GetWidth(), h = grid_->GetHeight();

    double x0 = gridToScreenX(0.0);
    double y0 = gridToScreenY(0.0);
    double x1 = gridToScreenX(double(w));
    double y1 = gridToScreenY(double(h));

    for (int gx = 0; gx <= w; ++gx) {
        double px = gridToScreenX(gx);
        p.drawLine(QPointF(px, y0), QPointF(px, y1));
    }
    for (int gy = 0; gy <= h; ++gy) {
        double py = gridToScreenY(gy);
        p.drawLine(QPointF(x0, py), QPointF(x1, py));
    }
}

void CanvasWidget::drawPixels(QPainter& p)
{
    int w = grid_->GetWidth(), h = grid_->GetHeight();


    double cell = std::max(scale_, 1.0);

    for (int gy = 0; gy < h; ++gy) {
        for (int gx = 0; gx < w; ++gx) {
            uint8_t v = grid_->get(gx, gy);
            if (v == 0) continue;

            int alpha = (v == 1) ? 255 : v;
            double px = gridToScreenX(gx);
            double py = gridToScreenY(gy);
            p.fillRect(QRectF(px, py, cell, cell), QColor(0, 0, 0, alpha));
        }
    }
}


void CanvasWidget::drawAxes(QPainter& p)
{
    int w = grid_->GetWidth(), h = grid_->GetHeight();
    double cx = w / 2.0, cy = h / 2.0;

    p.setPen(QPen(Qt::black, 2));

    double axisX = gridToScreenY(cy);
    double axisY = gridToScreenX(cx);

    p.drawLine(QPointF(gridToScreenX(0), axisX),
               QPointF(gridToScreenX(w), axisX));
    p.drawLine(QPointF(axisY, gridToScreenY(0)),
               QPointF(axisY, gridToScreenY(h)));
}


void CanvasWidget::drawLabels(QPainter& p)
{
    p.setPen(Qt::black);
    QFont f = p.font(); f.setPointSize(8); p.setFont(f);

    int w = grid_->GetWidth(), h = grid_->GetHeight();
    int cx = w / 2, cy = h / 2;


    int step = std::max(1, int(std::ceil(50.0 / scale_)));

    double axisX = gridToScreenY(cy);
    double axisY = gridToScreenX(cx);

    for (int gx = 0; gx < w; gx += step) {
        double px = gridToScreenX(gx);
        p.drawText(QPointF(px + 2, axisX + 14), QString::number(gx - cx));
    }
    for (int gy = 0; gy < h; gy += step) {
        double py = gridToScreenY(gy);
        p.drawText(QPointF(axisY + 4, py + 12), QString::number(cy - gy));
    }
}