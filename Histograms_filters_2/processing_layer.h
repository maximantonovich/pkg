#ifndef PROCESSING_LAYER_H
#define PROCESSING_LAYER_H

#include <QVector>
#include <cstdint>

class processing_layer
{
public:
    enum class EdgeMode {
        Clamp,
        Reflect
    };




    void equalize_rgb(QVector<uint8_t>& R,
                      QVector<uint8_t>& G,
                      QVector<uint8_t>& B,
                      int width, int height);






    void linear_contrast_rgb(QVector<uint8_t>& R,
                             QVector<uint8_t>& G,
                             QVector<uint8_t>& B,
                             int width, int height,
                             double lowPercent = 1.0,
                             double highPercent = 99.0);




    void box_filter_rgb(QVector<uint8_t>& R, QVector<uint8_t>& G,
                      QVector<uint8_t>& B, int width, int height,
                      int radius, EdgeMode mode);

    void gaussian_filter_rgb(QVector<uint8_t>& R, QVector<uint8_t>& G,
                           QVector<uint8_t>& B, int width, int height,
                           int radius, double sigma, EdgeMode mode);



private:


    void build_luma(const QVector<uint8_t>& R,
                    const QVector<uint8_t>& G,
                    const QVector<uint8_t>& B,
                    QVector<uint8_t>& luma,
                    int width, int height);

    void build_histogram(const QVector<uint8_t>& src,
                         uint32_t hist[256],
                         int width, int height);

    void build_lut(const uint32_t hist[256],
                   uint8_t lut[256],
                   int N);

    void apply_lut_rgb(QVector<uint8_t>& R,
                       QVector<uint8_t>& G,
                       QVector<uint8_t>& B,
                       const QVector<uint8_t>& luma,
                       const uint8_t lut[256],
                       int width, int height);




    static int pad_index(int i, int size, EdgeMode mode);

    static void convolve1d_horizontal(const QVector<uint8_t>& src,
                                      QVector<double>& dst,
                                      int width, int height,
                                      const QVector<double>& kernel,
                                      int radius,
                                      EdgeMode mode);

    static void convolve1d_vertical(const QVector<double>& src,
                                    QVector<uint8_t>& dst,
                                    int width, int height,
                                    const QVector<double>& kernel,
                                    int radius,
                                    EdgeMode mode);

    void separable_convolution(QVector<uint8_t>& R,
                               QVector<uint8_t>& G,
                               QVector<uint8_t>& B,
                               int width, int height,
                               const QVector<double>& kernel,
                               int radius,
                               EdgeMode mode);
};

#endif // PROCESSING_LAYER_H