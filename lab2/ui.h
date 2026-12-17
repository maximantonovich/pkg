#ifndef UI_H
#define UI_H

#include <QWidget>
#include <QTableWidget>
#include <QLabel>

class UI : public QWidget
{
    Q_OBJECT
public:
    explicit UI(QTableWidget *table, QWidget *parent = nullptr);
public slots:
    void set_preview(const QPixmap&);
    void on_cell_clicked(int row, int column);
signals:
    void directorySelected(const QString &path);
    void fileSelected(const QString &fullPath);
private:
    QTableWidget *table;
    QLabel* preview;
};

#endif