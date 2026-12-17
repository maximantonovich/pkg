#include "ui.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QPushButton>
#include <QPoint>
#include "Benchmark.h"
#include "benchmarkdialog.h"
#include <QDebug>

UI::UI(QWidget *parent) : QWidget(parent)
{
    grid_   = new VirtualGrid(120, 100);
    canvas_ = new CanvasWidget(this);
    canvas_->setGrid(grid_);

    int halfW = grid_->GetWidth()  / 2;
    int halfH = grid_->GetHeight() / 2;

    x1_ = new QSpinBox; y1_ = new QSpinBox;
    x2_ = new QSpinBox; y2_ = new QSpinBox;
    radius_ = new QSpinBox;

    x1_->setRange(-halfW, halfW);
    x2_->setRange(-halfW, halfW);
    y1_->setRange(-halfH, halfH);
    y2_->setRange(-halfH, halfH);

    x1_->setValue(-40); y1_->setValue(-30);
    x2_->setValue( 40); y2_->setValue( 30);


    radius_->setRange(0, std::min(halfW, halfH) - 1);
    radius_->setValue(30);


    algoBox_ = new QComboBox;
    algoBox_->addItems({"Step-by-step", "ЦДА (DDA)",
                        "Брезенхем (линия)", "Брезенхем (окружность)",
                        "Ву (Wu)"});


    scaleSlider_ = new QSlider(Qt::Horizontal);
    scaleSlider_->setRange(1, 30);
    scaleSlider_->setValue(8);


    cx_ = new QSpinBox;
    cy_ = new QSpinBox;

    cx_->setRange(-halfW, halfW);
    cy_->setRange(-halfH, halfH);

    cx_->setValue(0);
    cy_->setValue(0);


    auto* btnDraw  = new QPushButton("Построить");
    auto* btnBench = new QPushButton("Бенчмарк");

    connect(btnBench, &QPushButton::clicked, this, [this]() {
        BenchmarkDialog dlg(this);
        dlg.exec();});
    auto* btnClear = new QPushButton("Очистить");
    infoLabel_ = new QLabel("Готово");

    auto* form = new QFormLayout;




    form->addRow("X1:", x1_); form->addRow("Y1:", y1_);
    form->addRow("X2:", x2_); form->addRow("Y2:", y2_);
    form->addRow("Центр окружности X:", cx_);
    form->addRow("Центр окружности Y:", cy_);
    form->addRow("R (радиус):", radius_);
    form->addRow("Алгоритм:", algoBox_);
    form->addRow("Алгоритм:", algoBox_);
    form->addRow("Масштаб:", scaleSlider_);
    form->addRow(btnDraw);
    form->addRow(btnBench);
    form->addRow(btnClear);
    form->addRow(infoLabel_);

    auto* panel = new QWidget;
    panel->setLayout(form);
    panel->setFixedWidth(260);

    auto* root = new QHBoxLayout(this);
    root->addWidget(panel);
    root->addWidget(canvas_, 1);

    connect(btnDraw,      &QPushButton::clicked, this, &UI::onDrawClicked);
    connect(btnClear,     &QPushButton::clicked, this, &UI::onClearClicked);
    connect(scaleSlider_, &QSlider::valueChanged, this, &UI::onScaleChanged);
}

void UI::onDrawClicked()
{
    grid_->clear();

    int cx = grid_->GetWidth()  / 2;
    int cy = grid_->GetHeight() / 2;

    auto toGrid = [cx, cy](int x, int y) {
        return QPoint(cx + x, cy - y);
    };

    QPoint p1 = toGrid(x1_->value(), y1_->value());
    QPoint p2 = toGrid(x2_->value(), y2_->value());


    QPoint circleCenter = toGrid(cx_->value(), cy_->value());

    int idx = algoBox_->currentIndex();
    switch (idx) {
    case 0:
        RasterEngine::drawStepByStep(*grid_, p1, p2);
        break;
    case 1:
        RasterEngine::drawDDA(*grid_, p1, p2);
        break;
    case 2:
        RasterEngine::drawBresenhamLine(*grid_, p1, p2);
        break;
    case 3:
        RasterEngine::drawBresenhamCircle(*grid_, circleCenter, radius_->value());
        break;
    case 4:
        RasterEngine::drawWuLine(*grid_, p1, p2);
        break;
    }

    canvas_->update();
    infoLabel_->setText("Построено");
}


void UI::onClearClicked()
{
    grid_->clear();
    canvas_->update();
    infoLabel_->setText("Очищено");
}

void UI::onScaleChanged(int v)
{
    canvas_->setScale(double(v));
}


void UI::onBenchmarkClicked()
{
    VirtualGrid benchGrid(1920, 1080);

    auto segs = Benchmark::generateSun(100000, 1920, 1080);
    auto cirs = Benchmark::generateCircles(50000, 1920, 1080);

    qDebug() << "=== Benchmark start ===";

    auto r1 = Benchmark::timeStepByStep(benchGrid, segs);
    auto r2 = Benchmark::timeDDA(benchGrid, segs);
    auto r3 = Benchmark::timeBresenham(benchGrid, segs);
    auto r4 = Benchmark::timeCircle(benchGrid, cirs);

    for (const auto& r : {r1, r2, r3, r4}) {
        qDebug().noquote()
        << QString("%1: N=%2, total=%3 ms, %4 microsecs/prim")
                .arg(r.algorithm)
                .arg(r.count)
                .arg(r.totalMs, 0, 'f', 2)
                .arg(r.perPrimitiveUs, 0, 'f', 3);
    }

    qDebug() << "=== Benchmark done ===";
}