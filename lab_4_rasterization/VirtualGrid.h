#ifndef VIRTUALGRID_H
#define VIRTUALGRID_H

#include <QVector>
#include <cstdint>

class VirtualGrid
{
private:
    QVector<uint8_t> grid;
    int width_;
    int height_;
public:
    VirtualGrid(int, int);
    ~VirtualGrid() = default;

    int GetWidth() const { return width_; }
    int GetHeight() const { return height_; }

    void clear();
    void set(int x, int y, uint8_t v) {
        if (x >= 0 && x < width_ && y >= 0 && y < height_)
            grid[static_cast<size_t>(y) * width_ + x] = v;
    }
    uint8_t get(int x, int y) const {
        if (x < 0 || x >= width_ || y < 0 || y >= height_) return 0;
        return grid[static_cast<size_t>(y) * width_ + x];
    }
};

#endif // VIRTUALGRID_H