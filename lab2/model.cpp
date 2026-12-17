#include "model.h"
#include <QStringList>
#include <QString>

Model::Model(QWidget *parent)
    : QWidget(parent)
{
    parser = new Image_parser();
    table  = new QTableWidget(this);

    table->setColumnCount(6);
    table->setHorizontalHeaderLabels({"Файл", "Формат", "Ширина", "Высота","Глубина цвета", "Сжатие"});
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
}

void Model::loadDirectory(const QString &path)
{
    table->clearContents();
    table->setRowCount(0);

    if (path.isEmpty())
        return;

    QDir dir(path);
    QStringList list = dir.entryList(QDir::Files);

    table->setRowCount(list.size());

    int row = 0;
    for (const QString &file_name : list)
    {
        image_info info = parser->get_info(dir,file_name);

        auto *nameItem = new QTableWidgetItem(info.name);
        nameItem->setData(Qt::UserRole, dir.absoluteFilePath(file_name));
        table->setItem(row, 0, nameItem);
        table->setItem(row, 1, new QTableWidgetItem(info.format));
        table->setItem(row, 2, new QTableWidgetItem(QString::number(info.resolution.first)));
        table->setItem(row, 3, new QTableWidgetItem(QString::number(info.resolution.second)));
        table->setItem(row, 4, new QTableWidgetItem(QString::number(info.pixel_size)));
        table->setItem(row, 5, new QTableWidgetItem(info.compression));

        row++;
    }
}



void Model::show_preview(const QString &fullPath)
{
    QPixmap pix(fullPath);
    if (pix.isNull())
    {
        emit give_preview(QPixmap());
        return;
    }


    const int maxSide = 400;
    if (pix.width() > maxSide || pix.height() > maxSide)
        pix = pix.scaled(maxSide, maxSide, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    emit give_preview(pix);
}


