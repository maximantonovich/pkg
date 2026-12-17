#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "widget.h"

class QDoubleSpinBox;
class QPushButton;
class QComboBox;
class QTextEdit;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);

private slots:
    void onTransformChanged();
    void onProjectionChanged(int index);
    void onResetClicked();
    void updateMatrixDisplay();

private:
    Widget *m_gl = nullptr;

    // 6b
    QDoubleSpinBox *m_tx, *m_ty, *m_tz;
    QDoubleSpinBox *m_sx, *m_sy, *m_sz;
    QDoubleSpinBox *m_axisX, *m_axisY, *m_axisZ, *m_angle;
    QTextEdit      *m_matrixView;

    // 6c
    QComboBox      *m_projCombo;
};

#endif // MAINWINDOW_H