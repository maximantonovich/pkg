#include "processing_layer.h"
#include <cmath>
#include <algorithm>



void processing_layer::equalize_rgb(QVector<uint8_t>& R,
                                    QVector<uint8_t>& G,
                                    QVector<uint8_t>& B,
                                    int width, int height)
{
    const int N = width * height;
    if (N <= 0) return;
    if (R.size() < N || G.size() < N || B.size() < N) return;

    QVector<uint8_t> luma(N);
    build_luma(R, G, B, luma, width, height);

    uint32_t histY[256]{};
    build_histogram(luma, histY, width, height);

    uint8_t lut[256]{};
    build_lut(histY, lut, N);

    apply_lut_rgb(R, G, B, luma, lut, width, height);
}






void processing_layer::linear_contrast_rgb(QVector<uint8_t>& R,
                                           QVector<uint8_t>& G,
                                           QVector<uint8_t>& B,
                                           int width, int height,
                                           double lowPercent,
                                           double highPercent)
{
    const int N = width * height;
    if (N <= 0) return;
    if (R.size() < N || G.size() < N || B.size() < N) return;


    QVector<uint8_t> luma(N);
    build_luma(R, G, B, luma, width, height);


    uint32_t hist[256]{};
    build_histogram(luma, hist, width, height);


    uint8_t a = 0, b = 255;

    if (lowPercent > 0.0 || highPercent < 100.0) {
        const uint64_t Nu = static_cast<uint64_t>(N);
        const uint64_t lowCount  = static_cast<uint64_t>(Nu * lowPercent  / 100.0);
        const uint64_t highCount = static_cast<uint64_t>(Nu * highPercent / 100.0);

        uint64_t cum = 0;
        for (int k = 0; k < 256; ++k) {
            cum += hist[k];
            if (cum >= lowCount) { a = static_cast<uint8_t>(k); break; }
        }
        cum = 0;
        for (int k = 0; k < 256; ++k) {
            cum += hist[k];
            if (cum >= highCount) { b = static_cast<uint8_t>(k); break; }
        }
    } else {
        int kmin = 0, kmax = 255;
        while (kmin < 256 && hist[kmin] == 0) ++kmin;
        while (kmax >= 0  && hist[kmax] == 0) --kmax;
        if (kmin > kmax) return;
        a = static_cast<uint8_t>(kmin);
        b = static_cast<uint8_t>(kmax);
    }

    if (b <= a) return;


    uint8_t lut[256]{};
    const double scale = 255.0 / (b - a);
    for (int k = 0; k < 256; ++k) {
        const double v = (k - a) * scale;
        if (v <= 0.0)        lut[k] = 0;
        else if (v >= 255.0) lut[k] = 255;
        else                 lut[k] = static_cast<uint8_t>(std::round(v));
    }


    apply_lut_rgb(R, G, B, luma, lut, width, height);
}



void processing_layer::build_luma(const QVector<uint8_t>& R,
                                  const QVector<uint8_t>& G,
                                  const QVector<uint8_t>& B,
                                  QVector<uint8_t>& luma,
                                  int width, int height)
{
    for (int y = 0; y < height; ++y) {
        const int base = y * width;
        for (int x = 0; x < width; ++x) {
            const int i = base + x;
            luma[i] = static_cast<uint8_t>(
                (212 * R[i] + 715 * G[i] + 72 * B[i]) / 1000);
        }
    }
}

void processing_layer::build_histogram(const QVector<uint8_t>& src,
                                       uint32_t hist[256],
                                       int width, int height)
{
    for (int i = 0; i < 256; ++i) hist[i] = 0;

    for (int y = 0; y < height; ++y) {
        const int base = y * width;
        for (int x = 0; x < width; ++x) {
            ++hist[src[base + x]];
        }
    }
}

void processing_layer::build_lut(const uint32_t hist[256],
                                 uint8_t lut[256],
                                 int N)
{
    uint64_t cum = 0;
    const uint64_t Nu = static_cast<uint64_t>(N);
    for (int k = 0; k < 256; ++k) {
        cum += hist[k];
        lut[k] = static_cast<uint8_t>(std::round(255.0 * cum / Nu));
    }
}

void processing_layer::apply_lut_rgb(QVector<uint8_t>& R,
                                     QVector<uint8_t>& G,
                                     QVector<uint8_t>& B,
                                     const QVector<uint8_t>& luma,
                                     const uint8_t lut[256],
                                     int width, int height)
{
    for (int y = 0; y < height; ++y) {
        const int base = y * width;
        for (int x = 0; x < width; ++x) {
            const int i = base + x;
            const uint8_t yOld = luma[i];
            if (yOld == 0) continue;
            const uint8_t yNew = lut[yOld];
            const float k = static_cast<float>(yNew) / yOld;

            R[i] = static_cast<uint8_t>(std::min(255, static_cast<int>(R[i] * k)));
            G[i] = static_cast<uint8_t>(std::min(255, static_cast<int>(G[i] * k)));
            B[i] = static_cast<uint8_t>(std::min(255, static_cast<int>(B[i] * k)));
        }
    }
}







int processing_layer::pad_index(int i, int size, EdgeMode mode)
{
    if (size <= 0) return 0;

    if (mode == EdgeMode::Clamp) {
        if (i < 0) return 0;
        if (i >= size) return size - 1;
        return i;
    }


    int period = 2 * (size - 1);
    if (period <= 0) return 0;

    int m = i % period;
    if (m < 0) m += period;
    if (m >= size) m = period - m;
    return m;
}

void processing_layer::convolve1d_horizontal(const QVector<uint8_t>& src,
                                             QVector<double>& dst,
                                             int width, int height,
                                             const QVector<double>& kernel,
                                             int radius,
                                             EdgeMode mode)
{
    for (int y = 0; y < height; ++y) {
        const int base = y * width;
        for (int x = 0; x < width; ++x) {
            double sum = 0.0;
            for (int k = -radius; k <= radius; ++k) {
                const int xx = pad_index(x + k, width, mode);
                sum += kernel[k + radius] * src[base + xx];
            }
            dst[base + x] = sum;
        }
    }
}

void processing_layer::convolve1d_vertical(const QVector<double>& src,
                                           QVector<uint8_t>& dst,
                                           int width, int height,
                                           const QVector<double>& kernel,
                                           int radius,
                                           EdgeMode mode)
{
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            double sum = 0.0;
            for (int k = -radius; k <= radius; ++k) {
                const int yy = pad_index(y + k, height, mode);
                sum += kernel[k + radius] * src[yy * width + x];
            }
            if (sum < 0.0) sum = 0.0;
            if (sum > 255.0) sum = 255.0;
            dst[y * width + x] = static_cast<uint8_t>(std::round(sum));
        }
    }
}

void processing_layer::separable_convolution(QVector<uint8_t>& R,
                                             QVector<uint8_t>& G,
                                             QVector<uint8_t>& B,
                                             int width, int height,
                                             const QVector<double>& kernel,
                                             int radius,
                                             EdgeMode mode)
{
    const int N = width * height;
    if (N <= 0) return;
    if (R.size() < N || G.size() < N || B.size() < N) return;

    QVector<double> tmpR(N), tmpG(N), tmpB(N);


    convolve1d_horizontal(R, tmpR, width, height, kernel, radius, mode);
    convolve1d_horizontal(G, tmpG, width, height, kernel, radius, mode);
    convolve1d_horizontal(B, tmpB, width, height, kernel, radius, mode);


    convolve1d_vertical(tmpR, R, width, height, kernel, radius, mode);
    convolve1d_vertical(tmpG, G, width, height, kernel, radius, mode);
    convolve1d_vertical(tmpB, B, width, height, kernel, radius, mode);
}






void processing_layer::box_filter_rgb(QVector<uint8_t>& R,
                                    QVector<uint8_t>& G,
                                    QVector<uint8_t>& B,
                                    int width, int height,
                                    int radius, EdgeMode mode)
{
    if (radius <= 0) return;
    const int size = 2 * radius + 1;
    const double w = 1.0 / size;

    QVector<double> kernel(size, w);
    separable_convolution(R, G, B, width, height, kernel, radius, mode);
}

void processing_layer::gaussian_filter_rgb(QVector<uint8_t>& R,
                                         QVector<uint8_t>& G,
                                         QVector<uint8_t>& B,
                                         int width, int height,
                                         int radius, double sigma,
                                         EdgeMode mode)
{
    if (radius <= 0 || sigma <= 0.0) return;

    const int size = 2 * radius + 1;
    QVector<double> kernel(size);

    const double twoSigmaSq = 2.0 * sigma * sigma;
    double sum = 0.0;

    for (int k = -radius; k <= radius; ++k) {
        const double v = std::exp(-(k * k) / twoSigmaSq);
        kernel[k + radius] = v;
        sum += v;
    }
    for (double& v : kernel) v /= sum;

    separable_convolution(R, G, B, width, height, kernel, radius, mode);
}