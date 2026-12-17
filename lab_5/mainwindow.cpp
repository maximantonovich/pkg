#include "mainwindow.h"
#include "clipscene.h"
#include "inputdata.h"
#include <QGraphicsView>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>
#include <QMessageBox>
#include <QStatusBar>
#include <QGroupBox>
#include <QCheckBox>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QElapsedTimer>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    m_scene = new ClipScene(this);
    m_view  = new QGraphicsView(m_scene);
    m_view->setRenderHint(QPainter::Antialiasing, false);
    m_view->setDragMode(QGraphicsView::NoDrag);
    m_view->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);

    auto* panel = new QWidget;
    panel->setFixedWidth(300);
    auto* v = new QVBoxLayout(panel);

    v->addWidget(new QLabel("Режим отсекателя:"));
    m_modeBox = new QComboBox;
    m_modeBox->addItem("Прямоугольное окно(Лианг-Барски");
    m_modeBox->addItem("Выпуклый многоугольник(Сайрус-Бек)");
    connect(m_modeBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onModeChanged);
    v->addWidget(m_modeBox);

    auto* btnOpen  = new QPushButton("Открыть файл…");
    auto* btnClip  = new QPushButton("Пересчитать отсечение");
    auto* btnReset = new QPushButton("Сбросить результат");


    connect(btnOpen,  &QPushButton::clicked, this, &MainWindow::openFile);
    connect(btnClip,  &QPushButton::clicked, this, &MainWindow::runClipping);
    connect(btnReset, &QPushButton::clicked, m_scene, &ClipScene::clearResults);


    m_scaleBox = new QDoubleSpinBox;
    m_scaleBox->setRange(0.01, 20.0);
    m_scaleBox->setSingleStep(0.1);
    m_scaleBox->setValue(1.0);
    m_scaleBox->setPrefix("Масштаб: ");
    connect(m_scaleBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &MainWindow::onScaleChanged);

    m_aabbBox = new QCheckBox("AABB-фильтр (сетка)");
    m_aabbBox->setChecked(false);
    connect(m_aabbBox, &QCheckBox::toggled,
            [this](bool on){ m_scene->setUseAABB(on); });

    m_info        = new QLabel("Файл не загружен");
    m_info->setWordWrap(true);
    m_clipperInfo = new QLabel("Отсекатель: —");
    m_clipperInfo->setWordWrap(true);

    auto* infoBox = new QGroupBox("Информация");
    auto* iv = new QVBoxLayout(infoBox);
    iv->addWidget(m_info);
    iv->addWidget(m_clipperInfo);

    v->addWidget(btnOpen);
    v->addWidget(btnClip);
    v->addWidget(btnReset);

    v->addWidget(m_scaleBox);
    v->addWidget(m_aabbBox);
    v->addWidget(infoBox);
    v->addStretch();

    auto* central = new QWidget;
    auto* hl = new QHBoxLayout(central);
    hl->addWidget(m_view, 1);
    hl->addWidget(panel);
    setCentralWidget(central);

    m_status = new QLabel("Готов");
    statusBar()->addWidget(m_status, 1);
    connect(m_scene, &ClipScene::statusMessage, m_status, &QLabel::setText);
    connect(m_scene, &ClipScene::clipRectChanged,
            this, &MainWindow::onClipRectChanged);
    connect(m_scene, &ClipScene::clipPolygonChanged,
            this, &MainWindow::onClipPolygonChanged);
}

void MainWindow::onClipRectChanged(const QRectF& r) {
    m_clipperInfo->setText(QString(
                               "Прямоугольник:<br>X: %1…%2<br>Y: %3…%4")
                               .arg(r.left(),   0, 'f', 1).arg(r.right(),  0, 'f', 1)
                               .arg(r.top(),    0, 'f', 1).arg(r.bottom(), 0, 'f', 1));
}

void MainWindow::onClipPolygonChanged(const QVector<QPointF>& poly) {
    if (poly.size() < 3) {
        m_clipperInfo->setText("Многоугольник: —");
        return;
    }
    m_clipperInfo->setText(QString("Многоугольник: %1 вершин").arg(poly.size()));
}

void MainWindow::openFile() {
    QString path = QFileDialog::getOpenFileName(
        this, "Открыть файл с данными", QString(),
        "Текстовые файлы (*.txt);;Все файлы (*)");
    if (path.isEmpty()) return;

    QElapsedTimer t; t.start();
    InputData data; QString err;
    if (!parseInputFile(path, data, err)) {
        QMessageBox::warning(this, "Ошибка", err);
        return;
    }
    qint64 parseMs = t.elapsed();

    t.restart();
    m_scene->setData(data);
    qint64 setupMs = t.elapsed();

    m_modeBox->blockSignals(true);
    m_modeBox->setCurrentIndex(m_scene->mode() == ClipScene::Rect ? 0 : 1);
    m_modeBox->blockSignals(false);

    m_info->setText(QString(
                        "Отрезков: %1<br>Парсинг: %2 мс<br>Построение: %3 мс")
                        .arg(data.segmentCount)
                        .arg(parseMs)
                        .arg(setupMs));

    resetView();
    m_status->setText("Файл загружен: " + path);
}

void MainWindow::onModeChanged(int idx) {
    m_scene->setMode(idx == 0 ? ClipScene::Rect : ClipScene::Polygon);
    resetView();
}

void MainWindow::runClipping() {
    m_scene->applyClipping();
}

void MainWindow::resetView() {
    m_view->fitInView(m_scene->itemsBoundingRect().adjusted(-30, -30, 30, 30),
                      Qt::KeepAspectRatio);
}

void MainWindow::onScaleChanged(double s) {
    m_scene->setScale(s);
    resetView();
}