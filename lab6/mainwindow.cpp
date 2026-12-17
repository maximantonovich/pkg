#include "mainwindow.h"
#include <QStatusBar>
#include <QDockWidget>
#include <QWidget>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QComboBox>
#include <QTextEdit>
#include <QLabel>
#include <QScrollArea>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle("3D буква 'A'");
    resize(1200, 750);

    m_gl = new Widget(this);
    setCentralWidget(m_gl);


    QDockWidget *dock = new QDockWidget("Управление", this);
    dock->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);

    QWidget *panel = new QWidget;
    QVBoxLayout *lay = new QVBoxLayout(panel);


    QGroupBox *gbT = new QGroupBox("Перенос");
    QFormLayout *fT = new QFormLayout(gbT);
    m_tx = new QDoubleSpinBox; m_tx->setRange(-5, 5); m_tx->setSingleStep(0.1);
    m_ty = new QDoubleSpinBox; m_ty->setRange(-5, 5); m_ty->setSingleStep(0.1);
    m_tz = new QDoubleSpinBox; m_tz->setRange(-5, 5); m_tz->setSingleStep(0.1);
    fT->addRow("x:", m_tx); fT->addRow("y:", m_ty); fT->addRow("z:", m_tz);
    lay->addWidget(gbT);


    QGroupBox *gbS = new QGroupBox("Масштабирование");
    QFormLayout *fS = new QFormLayout(gbS);
    m_sx = new QDoubleSpinBox; m_sx->setRange(0.1, 5); m_sx->setValue(1); m_sx->setSingleStep(0.1);
    m_sy = new QDoubleSpinBox; m_sy->setRange(0.1, 5); m_sy->setValue(1); m_sy->setSingleStep(0.1);
    m_sz = new QDoubleSpinBox; m_sz->setRange(0.1, 5); m_sz->setValue(1); m_sz->setSingleStep(0.1);
    fS->addRow("x:", m_sx); fS->addRow("y:", m_sy); fS->addRow("z:", m_sz);
    lay->addWidget(gbS);


    QGroupBox *gbR = new QGroupBox("Вращение вокруг произвольной оси");
    QFormLayout *fR = new QFormLayout(gbR);
    m_axisX = new QDoubleSpinBox; m_axisX->setRange(-1, 1); m_axisX->setValue(0); m_axisX->setSingleStep(0.1);
    m_axisY = new QDoubleSpinBox; m_axisY->setRange(-1, 1); m_axisY->setValue(1); m_axisY->setSingleStep(0.1);
    m_axisZ = new QDoubleSpinBox; m_axisZ->setRange(-1, 1); m_axisZ->setValue(0); m_axisZ->setSingleStep(0.1);
    m_angle = new QDoubleSpinBox; m_angle->setRange(-360, 360); m_angle->setSingleStep(5);
    fR->addRow("X:", m_axisX);
    fR->addRow("Y:", m_axisY);
    fR->addRow("Z:", m_axisZ);
    fR->addRow("угол:", m_angle);
    lay->addWidget(gbR);

    QGroupBox *gbP = new QGroupBox("Проекция");
    QFormLayout *fP = new QFormLayout(gbP);
    m_projCombo = new QComboBox;
    m_projCombo->addItems({
        "3D",
        "Oxy",
        "Oxz",
        "Oyz"
    });
    fP->addRow("Режим:", m_projCombo);
    lay->addWidget(gbP);


    QPushButton *btnReset = new QPushButton("Сбросить преобразования");
    lay->addWidget(btnReset);


    lay->addWidget(new QLabel("Итоговая матрица преобразования:"));
    m_matrixView = new QTextEdit;
    m_matrixView->setReadOnly(true);
    m_matrixView->setFontFamily("Courier");
    m_matrixView->setMinimumHeight(180);
    lay->addWidget(m_matrixView);

    lay->addStretch();

    QScrollArea *scroll = new QScrollArea;
    scroll->setWidget(panel);
    scroll->setWidgetResizable(true);
    dock->setWidget(scroll);
    addDockWidget(Qt::RightDockWidgetArea, dock);


    auto connectAll = [this](QDoubleSpinBox *sb) {
        connect(sb, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
                this, &MainWindow::onTransformChanged);
    };
    for (QDoubleSpinBox *sb : {m_tx, m_ty, m_tz, m_sx, m_sy, m_sz,
                               m_axisX, m_axisY, m_axisZ, m_angle})
        connectAll(sb);

    connect(m_projCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onProjectionChanged);
    connect(btnReset, &QPushButton::clicked, this, &MainWindow::onResetClicked);

    updateMatrixDisplay();

    statusBar()->showMessage(
        "ЛКМ — вращение камеры | Колесо — масштаб");
}

void MainWindow::onTransformChanged()
{
    m_gl->setTranslation(m_tx->value(), m_ty->value(), m_tz->value());
    m_gl->setScale(m_sx->value(), m_sy->value(), m_sz->value());
    QVector3D axis(m_axisX->value(), m_axisY->value(), m_axisZ->value());
    m_gl->setRotationAxis(axis, m_angle->value());
    updateMatrixDisplay();
}

void MainWindow::onProjectionChanged(int index)
{
    Widget::ProjectionMode m = Widget::Perspective;
    switch (index) {
    case 0: m = Widget::Perspective; break;
    case 1: m = Widget::OrthoXY;     break;
    case 2: m = Widget::OrthoXZ;     break;
    case 3: m = Widget::OrthoYZ;     break;
    }
    m_gl->setProjectionMode(m);
}

void MainWindow::onResetClicked()
{
    m_tx->setValue(0); m_ty->setValue(0); m_tz->setValue(0);
    m_sx->setValue(1); m_sy->setValue(1); m_sz->setValue(1);
    m_axisX->setValue(0); m_axisY->setValue(1); m_axisZ->setValue(0);
    m_angle->setValue(0);
    m_gl->resetTransformations();
    updateMatrixDisplay();
}

void MainWindow::updateMatrixDisplay()
{
    m_matrixView->setText(m_gl->modelMatrixString());
}