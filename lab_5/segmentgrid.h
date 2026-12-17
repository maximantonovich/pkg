#pragma once
#include <QVector>
#include <QRectF>

class SegmentGrid {
public:
    void build(const QVector<float>& coords, int count,
               const QRectF& worldBounds, int cellsX = 64, int cellsY = 64);

    void query(const QRectF& rect, QVector<int>& out) const;

    bool isEmpty() const { return m_cellsX == 0; }
    QRectF bounds() const { return m_bounds; }

private:
    int m_cellsX = 0, m_cellsY = 0;
    QRectF m_bounds;
    QVector<QVector<int>> m_cells;
};