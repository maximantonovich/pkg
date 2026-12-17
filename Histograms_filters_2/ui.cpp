#include "ui.h"
#include <QFileDialog>
#include <QPainter>
#include <QPixmap>
#include <QGridLayout>
#include <QDir>
#include <algorithm>

UI::UI(QWidget* parent) : QWidget(parent)
{
    file_getter = new QPushButton("Выбрать файл", this);
    process_btn = new QPushButton("Экв. + контраст", this);
    smooth_btn  = new QPushButton("Сгладить", this);

    filter_combo = new QComboBox(this);
    filter_combo->addItems({"Box", "Gaussian"});

    edge_combo = new QComboBox(this);
    edge_combo->addItems({"Clamp", "Reflect"});

    auto makeImgLabel = []() {
        auto* l = new QLabel;
        l->setMinimumSize(280, 200);
        l->setMaximumSize(280, 200);
        l->setAlignment(Qt::AlignCenter);
        l->setStyleSheet("border: 1px solid #888;");
        return l;
    };
    auto makeHistLabel = []() {
        auto* l = new QLabel;
        l->setMinimumSize(280, 140);
        l->setStyleSheet("border: 1px solid #888;");
        return l;
    };

    img_orig   = makeImgLabel();
    img_eq     = makeImgLabel();
    img_lc     = makeImgLabel();
    img_smooth = makeImgLabel();

    hist_orig   = makeHistLabel();
    hist_eq     = makeHistLabel();
    hist_lc     = makeHistLabel();
    hist_smooth = makeHistLabel();

    auto* grid = new QGridLayout(this);

    grid->addWidget(file_getter, 0, 0, 1, 2);
    grid->addWidget(process_btn, 0, 2, 1, 2);

    grid->addWidget(new QLabel("Фильтр:"), 1, 0);
    grid->addWidget(filter_combo, 1, 1);
    grid->addWidget(new QLabel("Края:"), 1, 2);
    grid->addWidget(edge_combo, 1, 3);
    grid->addWidget(smooth_btn, 1, 4);

    grid->addWidget(new QLabel("Оригинал"),     2, 0);
    grid->addWidget(new QLabel("Эквализация"),  2, 1);
    grid->addWidget(new QLabel("Лин. контраст"),2, 2);
    grid->addWidget(new QLabel("Сглаживание"),  2, 3);

    grid->addWidget(img_orig,   3, 0);
    grid->addWidget(img_eq,     3, 1);
    grid->addWidget(img_lc,     3, 2);
    grid->addWidget(img_smooth, 3, 3);

    grid->addWidget(hist_orig,   4, 0);
    grid->addWidget(hist_eq,     4, 1);
    grid->addWidget(hist_lc,     4, 2);
    grid->addWidget(hist_smooth, 4, 3);

    connect(file_getter, &QPushButton::clicked, this, [this]() {
        QString file = QFileDialog::getOpenFileName(
            this, "Выберите файл", QDir::homePath(),
            "Картинки (*.png *.jpg *.bmp);;Все файлы (*)");
        if (!file.isEmpty()) emit got_file(file);
    });

    connect(process_btn, &QPushButton::clicked, this, [this]() {
        emit request_process_all();
    });

    connect(smooth_btn, &QPushButton::clicked, this, [this]() {
        const int filter = filter_combo->currentIndex();
        const int edge   = edge_combo->currentIndex();
        emit request_smooth(filter, edge);
    });
}

UI::~UI() = default;

void UI::show_image(QLabel* lbl, const QImage& img)
{
    lbl->setPixmap(QPixmap::fromImage(img)
                       .scaled(lbl->size(), Qt::KeepAspectRatio,
                               Qt::SmoothTransformation));
}

void UI::show_hist(QLabel* lbl, QVector<quint32> hR,
                   QVector<quint32> hG, QVector<quint32> hB)
{
    lbl->setPixmap(QPixmap::fromImage(
        draw_histograms(hR, hG, hB, 280, 140)));
}

void UI::on_original(QImage img, QVector<quint32> hR,
                     QVector<quint32> hG, QVector<quint32> hB)
{
    show_image(img_orig, img);
    show_hist(hist_orig, hR, hG, hB);
}

void UI::on_equalized(QImage img, QVector<quint32> hR,
                      QVector<quint32> hG, QVector<quint32> hB)
{
    show_image(img_eq, img);
    show_hist(hist_eq, hR, hG, hB);
}

void UI::on_contrasted(QImage img, QVector<quint32> hR,
                       QVector<quint32> hG, QVector<quint32> hB)
{
    show_image(img_lc, img);
    show_hist(hist_lc, hR, hG, hB);
}

void UI::on_smoothed(QImage img, QVector<quint32> hR,
                     QVector<quint32> hG, QVector<quint32> hB)
{
    show_image(img_smooth, img);
    show_hist(hist_smooth, hR, hG, hB);
}

QImage UI::draw_histograms(const QVector<quint32>& hR,
                           const QVector<quint32>& hG,
                           const QVector<quint32>& hB,
                           int canvasWidth, int canvasHeight) const
{
    QImage canvas(canvasWidth, canvasHeight, QImage::Format_RGB32);
    canvas.fill(Qt::white);


    quint32 maxCount = 1;
    for (int i = 0; i < 256; ++i) {
        maxCount = std::max({maxCount, hR[i], hG[i], hB[i]});
    }

    QPainter p(&canvas);
    p.setRenderHint(QPainter::Antialiasing, false);


    const int leftMargin   = 40;
    const int bottomMargin = 18;
    const int rightMargin  = 6;
    const int topMargin    = 6;

    const int plotLeft   = leftMargin;
    const int plotRight  = canvasWidth - rightMargin;
    const int plotTop    = topMargin;
    const int plotBottom = canvasHeight - bottomMargin;

    const int plotWidth  = plotRight - plotLeft;
    const int plotHeight = plotBottom - plotTop;


    p.setPen(QPen(QColor(200, 200, 200), 1, Qt::DotLine));
    const int levels[] = { 0, 64, 128, 192, 255 };
    for (int level : levels) {
        const int x = plotLeft + level * plotWidth / 255;
        p.drawLine(x, plotTop, x, plotBottom);
    }




    p.setPen(QPen(Qt::black, 1));
    p.drawRect(plotLeft, plotTop, plotWidth, plotHeight);


    p.setPen(Qt::black);
    QFont font = p.font();
    font.setPointSize(7);
    p.setFont(font);

    for (int level : levels) {
        const int x = plotLeft + level * plotWidth / 255;
        const QString label = QString::number(level);
        const int textWidth = p.fontMetrics().horizontalAdvance(label);
        p.drawText(x - textWidth / 2, canvasHeight - 4, label);
    }




    auto drawChannel = [&](const QVector<quint32>& hist, QColor color) {
        p.setPen(color);
        for (int level = 0; level < 256; ++level) {
            const double ratio = double(hist[level]) / maxCount;
            const int barHeight = int(ratio * plotHeight);

            const int x = plotLeft + level * plotWidth / 255;
            const int yBottom = plotBottom;
            const int yTop    = yBottom - barHeight;

            p.drawLine(x, yBottom, x, yTop);
        }
    };

    drawChannel(hR, QColor(255, 0, 0, 180));
    drawChannel(hG, QColor(0, 200, 0, 180));
    drawChannel(hB, QColor(0, 0, 255, 180));

    return canvas;
}