#include <QApplication>
#include "ui.h"
#include "pixel_getter.h"

int main(int argc, char** argv)
{
    QApplication app(argc, argv);

    UI ui;
    pixel_getter pg;

    QObject::connect(&ui, &UI::got_file,
                     &pg, &pixel_getter::got_image);
    QObject::connect(&ui, &UI::request_process_all,
                     &pg, &pixel_getter::process_all);


    QObject::connect(&ui, &UI::request_smooth,
                     [&pg](int filter, int edgeMode) {
                         const int radius = 3;
                         const double sigma = 1.5;
                         if (filter == 0)
                             pg.filter_box(radius, edgeMode);
                         else
                             pg.filter_gaussian(radius, sigma, edgeMode);
                     });


    QObject::connect(&pg, &pixel_getter::original_ready,
                     &ui, &UI::on_original);
    QObject::connect(&pg, &pixel_getter::equalized_ready,
                     &ui, &UI::on_equalized);
    QObject::connect(&pg, &pixel_getter::contrasted_ready,
                     &ui, &UI::on_contrasted);
    QObject::connect(&pg, &pixel_getter::smoothed_ready,
                     &ui, &UI::on_smoothed);

    ui.resize(1400, 900);
    ui.show();
    return app.exec();
}