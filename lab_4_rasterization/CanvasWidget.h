#ifndef CANVASWIDGET_H
#define CANVASWIDGET_H

#include <QWidget>
#include "VirtualGrid.h"

class CanvasWidget : public QWidget
{
    Q_OBJECT
public:
    explicit CanvasWidget(QWidget *parent = nullptr);

    void setGrid(VirtualGrid* g);
    void setScale(double pxPerCell);
    double scale() const { return scale_; }

    void resetView();

protected:
    void paintEvent(QPaintEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;

private:
    VirtualGrid* grid_ = nullptr;

    double scale_   = 8.0;
    double offsetX_ = 0.0;
    double offsetY_ = 0.0;

    void drawGrid(QPainter& p);
    void drawAxes(QPainter& p);
    void drawPixels(QPainter& p);
    void drawLabels(QPainter& p);


    double gridToScreenX(double gx) const { return gx * scale_ + offsetX_; }
    double gridToScreenY(double gy) const { return gy * scale_ + offsetY_; }
    double screenToGridX(double sx) const { return (sx - offsetX_) / scale_; }
    double screenToGridY(double sy) const { return (sy - offsetY_) / scale_; }

    void zoomAt(double screenX, double screenY, double factor);
};
#endif // CANVASWIDGET_H