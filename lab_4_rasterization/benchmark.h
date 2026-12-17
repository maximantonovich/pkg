// Benchmark.h
#ifndef BENCHMARK_H
#define BENCHMARK_H

#include <QString>
#include <QVector>
#include <QPoint>
#include "VirtualGrid.h"

struct Segment  { QPoint p1, p2; };
struct Circle   { QPoint center; int R; };

struct BenchResult {
    QString algorithm;
    int     count;
    double  totalMs;
    double  perPrimitiveUs;
};

class Benchmark
{
public:

    static QVector<Segment> generateSun(int count, int w, int h);
    static QVector<Circle>  generateCircles(int count, int w, int h);


    static BenchResult timeStepByStep(VirtualGrid& g, const QVector<Segment>& segs);
    static BenchResult timeDDA       (VirtualGrid& g, const QVector<Segment>& segs);
    static BenchResult timeBresenham (VirtualGrid& g, const QVector<Segment>& segs);
    static BenchResult timeCircle    (VirtualGrid& g, const QVector<Circle>&  cirs);
};

#endif // BENCHMARK_H