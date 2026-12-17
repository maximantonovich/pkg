#ifndef UI_H
#define UI_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QComboBox>
#include <QImage>
#include <QVector>

class UI : public QWidget
{
    Q_OBJECT

private:
    QPushButton* file_getter;
    QPushButton* process_btn;
    QPushButton* smooth_btn;

    QComboBox* filter_combo;
    QComboBox* edge_combo;

    QLabel* img_orig;
    QLabel* img_eq;
    QLabel* img_lc;
    QLabel* img_smooth;

    QLabel* hist_orig;
    QLabel* hist_eq;
    QLabel* hist_lc;
    QLabel* hist_smooth;

    QImage draw_histograms(const QVector<quint32>& hR,
                            const QVector<quint32>& hG,
                            const QVector<quint32>& hB,
                           int canvasWidth, int canvasHeight) const;


    void show_image(QLabel* lbl, const QImage& img);

    void show_hist(QLabel* lbl,
                   QVector<quint32> hR,
                   QVector<quint32> hG,
                   QVector<quint32> hB);
public:
    explicit UI(QWidget* parent = nullptr);
    ~UI() override;

signals:
    void got_file(const QString& file);
    void request_process_all();
    void request_smooth(int filter, int edgeMode);

public slots:
    void on_original(QImage img,
                     QVector<quint32> hR,
                     QVector<quint32> hG,
                     QVector<quint32> hB);

    void on_equalized(QImage img,
                      QVector<quint32> hR,
                      QVector<quint32> hG,
                      QVector<quint32> hB);

    void on_contrasted(QImage img,
                       QVector<quint32> hR,
                       QVector<quint32> hG,
                       QVector<quint32> hB);

    void on_smoothed(QImage img,
                     QVector<quint32> hR,
                     QVector<quint32> hG,
                     QVector<quint32> hB);
};

#endif // UI_H