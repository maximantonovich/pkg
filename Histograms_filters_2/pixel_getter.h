#ifndef PIXEL_GETTER_H
#define PIXEL_GETTER_H

#include <QObject>
#include <QImage>
#include <QVector>
#include <cstdint>
#include "processing_layer.h"

class pixel_getter : public QObject
{
    Q_OBJECT

private:
    QImage image;
    int width = 0, height = 0, byte_per_line = 0;
    const uint8_t* pointer = nullptr;

    QVector<uint8_t> R0, G0, B0;
    QVector<uint8_t> R, G, B;

    uint32_t histR[256]{}, histG[256]{}, histB[256]{};

    processing_layer proc;


private:
    void rebuild_image_from(const QVector<uint8_t>& R,
                            const QVector<uint8_t>& G,
                            const QVector<uint8_t>& B);


    void calculate_histograms(const QVector<uint8_t>& R,
                            const QVector<uint8_t>& G,
                            const QVector<uint8_t>& B);

    QVector<quint32> pack(const uint32_t h[256]) const;

public:
    explicit pixel_getter(QObject* parent = nullptr);
    quint32 totalPixels() const { return width * height; }

public slots:
    void got_image(const QString& file);
    void process_all();
    void filter_box(int radius, int edgeMode);
    void filter_gaussian(int radius, double sigma, int edgeMode);

signals:
    void original_ready(QImage img,
                        QVector<quint32> hR,
                        QVector<quint32> hG,
                        QVector<quint32> hB);
    void equalized_ready(QImage img,
                         QVector<quint32> hR,
                         QVector<quint32> hG,
                         QVector<quint32> hB);
    void contrasted_ready(QImage img,
                          QVector<quint32> hR,
                          QVector<quint32> hG,
                          QVector<quint32> hB);
    void smoothed_ready(QImage img,
                        QVector<quint32> hR,
                        QVector<quint32> hG,
                        QVector<quint32> hB);
};

#endif // PIXEL_GETTER_H