#include "segmentgrid.h"
#include <algorithm>
#include <cmath>

void SegmentGrid::build(const QVector<float>& coords, int count,
                        const QRectF& worldBounds, int cellsX, int cellsY) {
    m_bounds = worldBounds;
    m_cellsX = std::max(1, cellsX);
    m_cellsY = std::max(1, cellsY);
    m_cells.assign(m_cellsX * m_cellsY, QVector<int>());

    if (count == 0 || worldBounds.width() <= 0 || worldBounds.height() <= 0)
        return;


    for (auto& c : m_cells)
        c.reserve(std::max(4, count / (m_cellsX * m_cellsY) * 3));

    auto cellOf = [&](double x, double y, int& cx, int& cy) {
        cx = int((x - m_bounds.left()) / m_bounds.width()  * m_cellsX);
        cy = int((y - m_bounds.top())  / m_bounds.height() * m_cellsY);
        cx = std::clamp(cx, 0, m_cellsX - 1);
        cy = std::clamp(cy, 0, m_cellsY - 1);
    };

    for (int i = 0; i < count; ++i) {
        float x1 = coords[4*i+0], y1 = coords[4*i+1];
        float x2 = coords[4*i+2], y2 = coords[4*i+3];

        double minX = std::min(x1, x2), maxX = std::max(x1, x2);
        double minY = std::min(y1, y2), maxY = std::max(y1, y2);

        int cx1, cy1, cx2, cy2;
        cellOf(minX, minY, cx1, cy1);
        cellOf(maxX, maxY, cx2, cy2);
        for (int cy = cy1; cy <= cy2; ++cy)
            for (int cx = cx1; cx <= cx2; ++cx)
                m_cells[cy * m_cellsX + cx].push_back(i);
    }
}

void SegmentGrid::query(const QRectF& rect, QVector<int>& out) const {
    out.clear();
    if (m_cellsX == 0) return;


    QRectF normalizedRect = rect.normalized();

    auto cellOf = [&](double x, double y, int& cx, int& cy) {
        cx = int((x - m_bounds.left()) / m_bounds.width()  * m_cellsX);
        cy = int((y - m_bounds.top())  / m_bounds.height() * m_cellsY);
        cx = std::clamp(cx, 0, m_cellsX - 1);
        cy = std::clamp(cy, 0, m_cellsY - 1);
    };

    int cx1, cy1, cx2, cy2;
    cellOf(normalizedRect.left(),  normalizedRect.top(),    cx1, cy1);
    cellOf(normalizedRect.right(), normalizedRect.bottom(), cx2, cy2);


    if (cy1 > cy2) std::swap(cy1, cy2);
    if (cx1 > cx2) std::swap(cx1, cx2);

    for (int cy = cy1; cy <= cy2; ++cy)
        for (int cx = cx1; cx <= cx2; ++cx) {
            const auto& cell = m_cells[cy * m_cellsX + cx];
            out.append(cell);
        }

    std::sort(out.begin(), out.end());
    out.erase(std::unique(out.begin(), out.end()), out.end());
}
