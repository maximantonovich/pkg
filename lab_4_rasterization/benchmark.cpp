#include "Benchmark.h"
#include "RasterEngine.h"
#include <chrono>
#include <random>
#include <cmath>
#include <algorithm>

using Clock = std::chrono::high_resolution_clock;
using Ms    = std::chrono::duration<double, std::milli>;
using Us    = std::chrono::duration<double, std::micro>;


QVector<Segment> Benchmark::generateSun(int count, int w, int h)
{
    QVector<Segment> out;
    out.reserve(count);

    std::mt19937 rng(42);
    std::uniform_real_distribution<double> angle(0.0, 2.0 * M_PI);
    double maxL = std::min(w, h) / 2.0 - 2.0;
    std::uniform_real_distribution<double> len(5.0, maxL);

    int cx = w / 2, cy = h / 2;
    for (int i = 0; i < count; ++i) {
        double t = angle(rng);
        double L = len(rng);
        int x = cx + int(L * std::cos(t));
        int y = cy - int(L * std::sin(t));
        out.push_back({ QPoint(cx, cy), QPoint(x, y) });
    }
    return out;
}

QVector<Circle> Benchmark::generateCircles(int count, int w, int h)
{
    QVector<Circle> out;
    out.reserve(count);

    std::mt19937 rng(123);
    std::uniform_int_distribution<int> xr(0, w - 1);
    std::uniform_int_distribution<int> yr(0, h - 1);
    std::uniform_int_distribution<int> rr(1, std::min(w, h) / 4);

    for (int i = 0; i < count; ++i)
        out.push_back({ QPoint(xr(rng), yr(rng)), rr(rng) });
    return out;
}



static constexpr int REPEATS = 3;

BenchResult Benchmark::timeStepByStep(VirtualGrid& g, const QVector<Segment>& segs)
{
    double best = 1e18;
    for (int r = 0; r < REPEATS; ++r) {
        g.clear();
        auto t0 = Clock::now();
        for (const auto& s : segs)
            RasterEngine::drawStepByStep(g, s.p1, s.p2);
        auto t1 = Clock::now();
        best = std::min(best, Ms(t1 - t0).count());
    }
    return { "Пошаговая", static_cast<int>(segs.size()), best,
            best * 1000.0 / segs.size() };
}

BenchResult Benchmark::timeDDA(VirtualGrid& g, const QVector<Segment>& segs)
{
    double best = 1e18;
    for (int r = 0; r < REPEATS; ++r) {
        g.clear();
        auto t0 = Clock::now();
        for (const auto& s : segs)
            RasterEngine::drawDDA(g, s.p1, s.p2);
        auto t1 = Clock::now();
        best = std::min(best, Ms(t1 - t0).count());
    }
    return { "ЦДА", static_cast<int>(segs.size()), best, best * 1000.0 / segs.size() };
}

BenchResult Benchmark::timeBresenham(VirtualGrid& g, const QVector<Segment>& segs)
{
    double best = 1e18;
    for (int r = 0; r < REPEATS; ++r) {
        g.clear();
        auto t0 = Clock::now();
        for (const auto& s : segs)
            RasterEngine::drawBresenhamLine(g, s.p1, s.p2);
        auto t1 = Clock::now();
        best = std::min(best, Ms(t1 - t0).count());
    }
    return { "Брезенхем (линии)", static_cast<int>(segs.size()), best, best * 1000.0 / segs.size() };
}

BenchResult Benchmark::timeCircle(VirtualGrid& g, const QVector<Circle>& cirs)
{
    double best = 1e18;
    for (int r = 0; r < REPEATS; ++r) {
        g.clear();
        auto t0 = Clock::now();
        for (const auto& c : cirs)
            RasterEngine::drawBresenhamCircle(g, c.center, c.R);
        auto t1 = Clock::now();
        best = std::min(best, Ms(t1 - t0).count());
    }
    return { "Брезенхем (окружности)", static_cast<int>(cirs.size()), best,
            best * 1000.0 / cirs.size() };
}