#ifndef BENCHMARKDIALOG_H
#define BENCHMARKDIALOG_H

#include <QDialog>

class QTextEdit;
class QPushButton;

class BenchmarkDialog : public QDialog
{
    Q_OBJECT
public:
    explicit BenchmarkDialog(QWidget* parent = nullptr);

private slots:
    void runBenchmark();

private:
    QTextEdit*   log_    = nullptr;
    QPushButton* btnRun_ = nullptr;
};
#endif // BENCHMARKDIALOG_H
