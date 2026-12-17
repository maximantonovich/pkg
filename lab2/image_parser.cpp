#include "image_parser.h"
#include <QFile>
#include <QtEndian>





static quint32 readBE32(QFile& f) {
    uchar b[4];
    if (f.read(reinterpret_cast<char*>(b), 4) != 4) return 0;
    return qFromBigEndian<quint32>(b);
}
static quint16 readBE16(QFile& f) {
    uchar b[2];
    if (f.read(reinterpret_cast<char*>(b), 2) != 2) return 0;
    return qFromBigEndian<quint16>(b);
}
static quint32 readLE32(QFile& f) {
    uchar b[4];
    if (f.read(reinterpret_cast<char*>(b), 4) != 4) return 0;
    return qFromLittleEndian<quint32>(b);
}
static quint16 readLE16(QFile& f) {
    uchar b[2];
    if (f.read(reinterpret_cast<char*>(b), 2) != 2) return 0;
    return qFromLittleEndian<quint16>(b);
}
static quint8 readU8(QFile& f) {
    uchar b = 0;
    f.read(reinterpret_cast<char*>(&b), 1);
    return quint8(b);
}








image_info Image_parser::get_info(const QDir &dir, const QString &file_name)
{
    image_info info;
    info.name = file_name;
    info.resolution = {0, 0};

    QString fullPath = dir.absoluteFilePath(file_name);
    QFile file(fullPath);

    if (!file.open(QIODevice::ReadOnly))
        return info;

    QByteArray first_bytes = file.read(8);


    if (first_bytes.size() < 4)
        return info;

    const uchar *d = reinterpret_cast<const uchar*>(first_bytes.constData());

    if (first_bytes.size() >= 8 && d[0] == 0x89 && d[1] == 0x50 && d[2] == 0x4E && d[3] == 0x47)
    {
        info.format = "PNG";
        parsePng(file, info);
    }
    else if (d[0] == 0xFF && d[1] == 0xD8 && d[2] == 0xFF)
    {
        info.format = "JPEG";
        parseJpeg(file, info);
    }
    else if (d[0] == 'B' && d[1] == 'M')
    {
        info.format = "BMP";
        parseBmp(file, info);
    }
    else if (d[0] == 'G' && d[1] == 'I' && d[2] == 'F' && d[3] == '8')
    {
        info.format = "GIF";
        parseGif(file, info);
    }
    else
    {
        info.format = "unknown";
    }

    return info;
}




void Image_parser::parsePng(QFile& f, image_info& info)
{
    f.seek(8);

    if (readBE32(f) != 13) return;

    char type[4];
    if (f.read(type, 4) != 4) return;
    if (type[0]!='I' || type[1]!='H' || type[2]!='D' || type[3]!='R') return;

    info.resolution.first = int(readBE32(f));
    info.resolution.second = int(readBE32(f));

    const quint8 bitDepth = readU8(f);
    const quint8 colorType = readU8(f);

    int channels = 1;
    switch (colorType) {
    case 0: channels = 1; break;
    case 2: channels = 3; break;
    case 3: channels = 1; break;
    case 4: channels = 2; break;
    case 6: channels = 4; break;
    }
    info.pixel_size = int(bitDepth) * channels;

    info.compression = "Deflate";
}


void Image_parser::parseJpeg(QFile& f, image_info& info)
{
    f.seek(2);
    bool huffmanSeen = false;
    bool sofSeen = false;

    while (!f.atEnd()) {
        if (readU8(f) != 0xFF) continue;

        quint8 marker = 0;
        do { marker = readU8(f); } while (marker == 0xFF);

        if (marker == 0xD8 || marker == 0xD9 || (marker >= 0xD0 && marker <= 0xD7)) continue;

        const quint16 segLen = readBE16(f);
        if (segLen < 2) return;

        if (marker == 0xC4) huffmanSeen = true;
        if (marker == 0xCC) info.compression = QStringLiteral("Arithmetic");

        const bool isSOF = (marker >= 0xC0 && marker <= 0xCF) && marker != 0xC4 && marker != 0xC8 && marker != 0xCC;
        if (isSOF && !sofSeen) {
            const quint8 precision = readU8(f);
            info.resolution.second = int(readBE16(f));
            info.resolution.first = int(readBE16(f));
            const quint8 components = readU8(f);
            info.pixel_size = int(precision) * int(components);
            sofSeen = true;
        }

        f.seek(f.pos() + segLen - 2);
    }

    if (info.compression.isEmpty()) {
        info.compression = huffmanSeen ? QString("Huffman (lossy DCT)") : QString("Unknown");
    }
}


void Image_parser::parseBmp(QFile& f, image_info& info)
{
    f.seek(14);
    const quint32 hdrSize = readLE32(f);
    if (hdrSize < 12) return;

    if (hdrSize == 12) {
        info.resolution.first = int(readLE16(f));
        info.resolution.second = int(readLE16(f));
        readLE16(f);
        info.pixel_size = int(readLE16(f));
        info.compression = QStringLiteral("None");
    } else {
        info.resolution.first = int(qint32(readLE32(f)));
        qint32 h = qint32(readLE32(f));
        info.resolution.second = h < 0 ? -h : h;
        readLE16(f);
        info.pixel_size = int(readLE16(f));

        const quint32 comp = readLE32(f);
        switch (comp) {
        case 0:
            info.compression = "None";
            break;
        case 1:
            info.compression = "RLE8";
            break;
        case 2:
            info.compression = "RLE4";
            break;
        case 3:
            info.compression = "Bitfields";
            break;
        case 4:
            info.compression = "JPEG";
            break;
        case 5:
            info.compression = "PNG";
            break;
        default:
            info.compression = QStringLiteral("Unknown (%1)").arg(comp);
        }
    }
}


void Image_parser::parseGif(QFile& f, image_info& info)
{
    f.seek(6);
    info.resolution.first = int(readLE16(f));
    info.resolution.second = int(readLE16(f));
    info.pixel_size = 8;
    info.compression = QStringLiteral("LZW");
}



