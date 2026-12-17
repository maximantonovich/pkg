#ifndef MODEL_H
#define MODEL_H

#include <QWidget>
#include <QTableWidget>
#include <QDir>
#include "image_parser.h"
#include "image_info.h"
#include <QPixmap>

class Model : public QWidget
{
    Q_OBJECT
public:
    explicit Model(QWidget *parent = nullptr);
    QTableWidget* getTable() const { return table; }
public slots:
    void loadDirectory(const QString &path);
    void show_preview(const QString& path);
signals:
    void give_preview(const QPixmap& pic);
private:
    Image_parser *parser;
    QTableWidget *table;
};

#endif