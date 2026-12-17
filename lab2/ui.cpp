#include "ui.h"
#include <QGridLayout>
#include <QPushButton>
#include <QFileDialog>

UI::UI(QTableWidget *table, QWidget *parent)
    : QWidget(parent), table(table)
{
    auto *grid = new QGridLayout(this);
    this->setMinimumSize(1000, 600);

    auto *button = new QPushButton("Выбрать папку", this);


    connect(button, &QPushButton::clicked, this, [this]()
            {
                QString dir = QFileDialog::getExistingDirectory(this, "Выберите папку", QDir::homePath(), QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);
                if (!dir.isEmpty())
                    emit directorySelected(dir);
            });


    preview = new QLabel("Выберите файл", this);
    preview->setAlignment(Qt::AlignCenter);
    preview->setMaximumSize(400, 400);
    preview->setFrameShape(QFrame::Box);
    preview->setScaledContents(true);

    grid->addWidget(button,  0, 0, 1, 2);
    grid->addWidget(table,   1, 0);
    grid->addWidget(preview, 1, 1);

    grid->setColumnStretch(0, 2);
    grid->setColumnStretch(1, 1);


    connect(table, &QTableWidget::cellClicked, this,  &UI::on_cell_clicked);
}


void UI::on_cell_clicked(int row, int column)
{
    QTableWidgetItem *item = table->item(row, 0);
    if (!item)
        return;

    QString fullPath = item->data(Qt::UserRole).toString();
    if (fullPath.isEmpty())
        return;

    emit fileSelected(fullPath);
}


void UI::set_preview(const QPixmap &pixmap)
{
    if (pixmap.isNull())
    {
        preview->setPixmap(QPixmap());
        preview->setText("Не удалось загрузить");
        return;
    }
    preview->setPixmap(pixmap);
}