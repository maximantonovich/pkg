#ifndef UI_H
#define UI_H

#include <QWidget>
#include <QSpinBox>
#include <QComboBox>
#include <QSlider>
#include <QLabel>
#include "VirtualGrid.h"
#include "CanvasWidget.h"
#include "RasterEngine.h"

class UI : public QWidget
{
    Q_OBJECT
public:
    explicit UI(QWidget *parent = nullptr);
    ~UI() = default;

private slots:
    void onDrawClicked();
    void onClearClicked();
    void onScaleChanged(int value);
    void onBenchmarkClicked();

private:
    VirtualGrid*  grid_   = nullptr;
    CanvasWidget* canvas_ = nullptr;

    QSpinBox* x1_ = nullptr; QSpinBox* y1_ = nullptr;
    QSpinBox* x2_ = nullptr; QSpinBox* y2_ = nullptr;
    QSpinBox* radius_ = nullptr;
    QSpinBox* cx_;
    QSpinBox* cy_;
    QComboBox* algoBox_ = nullptr;
    QSlider*  scaleSlider_ = nullptr;
    QLabel*   infoLabel_ = nullptr;
};
#endif // UI_H