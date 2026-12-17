#include <QApplication>
#include "model.h"
#include "ui.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    Model *model = new Model();
    UI *ui = new UI(model->getTable());


    QObject::connect(ui, &UI::directorySelected, model, &Model::loadDirectory);
    QObject::connect(ui, &UI::fileSelected, model, &Model::show_preview);
    QObject::connect(model, &Model::give_preview, ui, &UI::set_preview);


    ui->show();
    return app.exec();
}
