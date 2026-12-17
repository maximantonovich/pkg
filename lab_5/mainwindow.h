#pragma once
#include <QMainWindow>
#include <QRectF>
#include <QVector>
#include <QPointF>

class ClipScene;
class QGraphicsView;
class QLabel;
class QDoubleSpinBox;
class QCheckBox;
class QComboBox;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget* parent = nullptr);

private slots:
    void openFile();
    void runClipping();
    void resetView();
    void onScaleChanged(double s);
    void onModeChanged(int idx);
    void onClipRectChanged(const QRectF& r);
    void onClipPolygonChanged(const QVector<QPointF>& poly);

private:
    ClipScene*      m_scene       = nullptr;
    QGraphicsView*  m_view        = nullptr;
    QLabel*         m_status      = nullptr;
    QLabel*         m_info        = nullptr;
    QLabel*         m_clipperInfo = nullptr;
    QDoubleSpinBox* m_scaleBox    = nullptr;
    QCheckBox*      m_aabbBox     = nullptr;
    QComboBox*      m_modeBox     = nullptr;
};