#include "VirtualGrid.h"

VirtualGrid::VirtualGrid(int width, int height)
{
    width_ = width;
    height_ = height;
    grid.fill(0, width*height);
}

void VirtualGrid::clear()
{
    grid.fill(0);
}