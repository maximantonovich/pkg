#pragma once
#include <QString>
#include <QDir>
#include "image_info.h"

class QFile;

class Image_parser {
public:
    image_info get_info(const QDir& dir, const QString& file_name);

private:
    void parsePng (QFile& f, image_info& info);
    void parseJpeg(QFile& f, image_info& info);
    void parseBmp (QFile& f, image_info& info);
    void parseGif (QFile& f, image_info& info);
};