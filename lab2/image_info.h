#pragma once
#include <QString>
#include <utility>

struct image_info
{
    QString name;
    QString format;
    int pixel_size = 0;
    std::pair<int,int> resolution = {0, 0};
    QString compression;
};