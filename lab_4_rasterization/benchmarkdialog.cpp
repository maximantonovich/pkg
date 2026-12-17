
#include "BenchmarkDialog.h"
#include "Benchmark.h"
#include "VirtualGrid.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTextEdit>
#include <QPushButton>
#include <QApplication>

BenchmarkDialog::BenchmarkDialog(QWidget* parent) : QDialog(parent)
{
    setWindowTitle("Бенчмарк");
    resize(640, 400);

    log_ = new QTextEdit;
    log_->setReadOnly(true);
    log_->setFontFamily("Consolas");

    btnRun_ = new QPushButton("Запустить");
    auto* btnClose = new QPushButton("Закрыть");

    auto* btnRow = new QHBoxLayout;
    btnRow->addWidget(btnRun_);
    btnRow->addStretch();
    btnRow->addWidget(btnClose);

    auto* root = new QVBoxLayout(this);
    root->addWidget(log_, 1);
    root->addLayout(btnRow);

    connect(btnRun_, &QPushButton::clicked, this, &BenchmarkDialog::runBenchmark);
    connect(btnClose, &QPushButton::clicked, this, &QDialog::accept);
}

void BenchmarkDialog::runBenchmark()
{
    btnRun_->setEnabled(false);
    log_->clear();

    VirtualGrid benchGrid(1920, 1080);

    auto segs = Benchmark::generateSun(100000, 1920, 1080);
    auto cirs = Benchmark::generateCircles(50000, 1920, 1080);

    log_->append("=== Benchmark start ===");
    QApplication::processEvents();

    auto r1 = Benchmark::timeStepByStep(benchGrid, segs);
    auto r2 = Benchmark::timeDDA(benchGrid, segs);
    auto r3 = Benchmark::timeBresenham(benchGrid, segs);
    auto r4 = Benchmark::timeCircle(benchGrid, cirs);

    for (const auto& r : {r1, r2, r3, r4}) {
        log_->append(QString("%1: N=%2, total=%3 ms, %4 microsecs/prim")
                         .arg(r.algorithm)
                         .arg(r.count)
                         .arg(r.totalMs, 0, 'f', 2)
                         .arg(r.perPrimitiveUs, 0, 'f', 3));
    }

    log_->append("=== Benchmark done ===");

    btnRun_->setEnabled(true);
}