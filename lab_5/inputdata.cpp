#include "inputdata.h"
#include <QFile>
#include <QByteArray>
#include <QList>
#include <charconv>
#include <algorithm>

bool parseInputFile(const QString& path, InputData& out, QString& err) {
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) {
        err = "Не удалось открыть файл: " + path;
        return false;
    }
    QByteArray raw = f.readAll();
    f.close();


    QList<QByteArray> tok;
    tok.reserve(raw.size() / 6);
    int i = 0;
    const int n = raw.size();
    while (i < n) {
        while (i < n && (raw[i] == ' ' || raw[i] == '\n' || raw[i] == '\r' || raw[i] == '\t'))
            ++i;
        if (i >= n) break;
        int start = i;
        while (i < n && raw[i] != ' ' && raw[i] != '\n' && raw[i] != '\r' && raw[i] != '\t')
            ++i;
        if (i > start) tok.push_back(raw.mid(start, i - start));
    }

    int pos = 0;
    auto readInt = [&](int& v) -> bool {
        if (pos >= tok.size()) return false;
        const QByteArray& s = tok[pos++];
        auto res = std::from_chars(s.constData(), s.constData() + s.size(), v);
        return res.ec == std::errc();
    };
    auto readFloat = [&](float& v) -> bool {
        if (pos >= tok.size()) return false;
        const QByteArray& s = tok[pos++];
        char buf[64];
        int len = std::min(int(s.size()), 63);
        std::memcpy(buf, s.constData(), len);
        buf[len] = 0;
        char* end = nullptr;
        v = std::strtof(buf, &end);
        return end != buf;
    };

    int N = 0;
    if (!readInt(N) || N < 0) {
        err = "Неверное число отрезков";
        return false;
    }

    out.segmentCount = N;
    out.segmentCoords.resize(N * 4);
    for (int k = 0; k < N; ++k) {
        float x1, y1, x2, y2;
        if (!readFloat(x1) || !readFloat(y1) || !readFloat(x2) || !readFloat(y2)) {
            err = QString("Не хватает координат для отрезка %1").arg(k + 1);
            return false;
        }
        out.segmentCoords[4*k+0] = x1;
        out.segmentCoords[4*k+1] = y1;
        out.segmentCoords[4*k+2] = x2;
        out.segmentCoords[4*k+3] = y2;
    }

    float xmin, ymin, xmax, ymax;
    if (!readFloat(xmin) || !readFloat(ymin) || !readFloat(xmax) || !readFloat(ymax)) {
        err = "Нет координат окна отсечения";
        return false;
    }
    if (xmin > xmax) std::swap(xmin, xmax);
    if (ymin > ymax) std::swap(ymin, ymax);
    out.clipRect = QRectF(QPointF(xmin, ymin), QPointF(xmax, ymax));

    out.polygon.clear();
    if (pos < tok.size()) {
        int m = 0;
        if (!readInt(m) || m < 0) {
            err = "Неверное число вершин многоугольника";
            return false;
        }
        for (int k = 0; k < m; ++k) {
            float x, y;
            if (!readFloat(x) || !readFloat(y)) {
                err = QString("Не хватает координат вершины %1").arg(k + 1);
                return false;
            }
            out.polygon.push_back(QPointF(x, y));
        }
    }
    return true;
}