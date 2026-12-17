#include "pixel_getter.h"
#include <QDebug>

pixel_getter::pixel_getter(QObject* parent) : QObject(parent) {}

QVector<quint32> pixel_getter::pack(const uint32_t h[256]) const
{
    QVector<quint32> v(256);
    for (int i = 0; i < 256; ++i) v[i] = h[i];
    return v;
}

void pixel_getter::got_image(const QString& file)
{
    image = QImage(file);
    if (image.isNull()) {
        qWarning() << "Не удалось загрузить:" << file;
        return;
    }

    image = image.convertToFormat(QImage::Format_RGB32);
    width = image.width();
    height = image.height();
    byte_per_line = image.bytesPerLine();
    pointer = image.constBits();

    const int N = width * height;
    R0.resize(N); G0.resize(N); B0.resize(N);

    for (int y = 0; y < height; ++y) {
        const uint8_t* row = pointer + y * byte_per_line;
        const int base = y * width;
        for (int x = 0; x < width; ++x) {
            const uint8_t* px = row + x * 4;
            B0[base + x] = px[0];
            G0[base + x] = px[1];
            R0[base + x] = px[2];
        }
    }


    image = QImage(file).convertToFormat(QImage::Format_RGB32);
    calculate_histograms(R0, G0, B0);
    emit original_ready(image, pack(histR), pack(histG), pack(histB));
}

void pixel_getter::process_all()
{
    if (width == 0 || height == 0) return;


    R = R0; G = G0; B = B0;
    proc.equalize_rgb(R, G, B, width, height);
    rebuild_image_from(R, G, B);
    calculate_histograms(R, G, B);
    emit equalized_ready(image, pack(histR), pack(histG), pack(histB));




    R = R0; G = G0; B = B0;
    proc.linear_contrast_rgb(R, G, B, width, height);
    rebuild_image_from(R, G, B);
    calculate_histograms(R, G, B);
    emit contrasted_ready(image, pack(histR), pack(histG), pack(histB));
}

void pixel_getter::filter_box(int radius, int edgeMode)
{
    if (width == 0 || height == 0) return;

    R = R0; G = G0; B = B0;

    const auto mode = (edgeMode == 0)
                          ? processing_layer::EdgeMode::Clamp
                          : processing_layer::EdgeMode::Reflect;

    proc.box_filter_rgb(R, G, B, width, height, radius, mode);

    rebuild_image_from(R, G, B);
    calculate_histograms(R, G, B);
    emit smoothed_ready(image, pack(histR), pack(histG), pack(histB));
}

void pixel_getter::filter_gaussian(int radius, double sigma, int edgeMode)
{
    if (width == 0 || height == 0) return;

    R = R0; G = G0; B = B0;

    const auto mode = (edgeMode == 0)
                          ? processing_layer::EdgeMode::Clamp
                          : processing_layer::EdgeMode::Reflect;

    proc.gaussian_filter_rgb(R, G, B, width, height, radius, sigma, mode);

    rebuild_image_from(R, G, B);
    calculate_histograms(R, G, B);
    emit smoothed_ready(image, pack(histR), pack(histG), pack(histB));
}

void pixel_getter::rebuild_image_from(const QVector<uint8_t>& R,
                                      const QVector<uint8_t>& G,
                                      const QVector<uint8_t>& B)
{
    image = QImage(width, height, QImage::Format_RGB32);
    const int BPLout = image.bytesPerLine();
    uint8_t* dst = image.bits();

    for (int y = 0; y < height; ++y) {
        uint8_t* row = dst + y * BPLout;
        const int base = y * width;
        for (int x = 0; x < width; ++x) {
            uint8_t* px = row + x * 4;
            px[0] = B[base + x];
            px[1] = G[base + x];
            px[2] = R[base + x];
            px[3] = 255;
        }
    }
}

void pixel_getter::calculate_histograms(const QVector<uint8_t>& R,
                                      const QVector<uint8_t>& G,
                                      const QVector<uint8_t>& B)
{
    for (int i = 0; i < 256; ++i) {
        histR[i] = 0; histG[i] = 0; histB[i] = 0;
    }
    for (int y = 0; y < height; ++y) {
        const int base = y * width;
        for (int x = 0; x < width; ++x) {
            ++histR[R[base + x]];
            ++histG[G[base + x]];
            ++histB[B[base + x]];
        }
    }
}