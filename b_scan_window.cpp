#include "b_scan_window.h"
#include "ui_b_scan_window.h"
#include "app_types.h"
#include "data_cube.h"
#include "qcustomplot.h"
#include <QDebug>
#include <limits>

BScanWindow::BScanWindow(QWidget *parent)
    : QDialog(parent),
    ui(new Ui::BScanWindow),
    colorMap(nullptr),
    colorScale(nullptr),
    axisRect(nullptr),
    marginGroup(nullptr)
{
    ui->setupUi(this);

    ui->plotWidget->clearPlottables();
    ui->plotWidget->plotLayout()->clear();

    //Область для изображения, расположение в сетке компоновки (0, 0)
    axisRect = new QCPAxisRect(ui->plotWidget);
    ui->plotWidget->plotLayout()->addElement(0, 0, axisRect);

    //Объект изображения
    colorMap = new QCPColorMap(axisRect->axis(QCPAxis::atBottom), axisRect->axis(QCPAxis::atLeft));

    //Объект цветовой шкалы
    colorScale = new QCPColorScale(ui->plotWidget);
    ui->plotWidget->plotLayout()->addElement(0, 1, colorScale);

    //Коэффициенты растяжения для колонок в сетке компоновки
    //Изображение - колонка 0, коэф. 10, цветовая шкала - колонка 1, коэф. 1
    ui->plotWidget->plotLayout()->setColumnStretchFactor(0, 10);
    ui->plotWidget->plotLayout()->setColumnStretchFactor(1, 1);

    //Отступ между колонками
    ui->plotWidget->plotLayout()->setColumnSpacing(15);

    //Выравнивание краев элементов
    marginGroup = new QCPMarginGroup(ui->plotWidget);
    axisRect->setMarginGroup(QCP::msTop | QCP::msBottom, marginGroup);
    colorScale->setMarginGroup(QCP::msTop | QCP::msBottom, marginGroup);

    //Связываем изображение с цветовой шкалой и задаем настройки изображения
    colorMap->setColorScale(colorScale);
    colorMap->data()->setSize(width, height);
    colorMap->data()->setKeyRange(QCPRange(0, width));
    colorMap->data()->setValueRange(QCPRange(0, height));

    //Цветовой градиент
    gradient.setColorStopAt(0.0, QColor(0x0000AA)); // Темно-синий
    gradient.setColorStopAt(0.25, QColor(0x00FFFF)); // Голубой
    gradient.setColorStopAt(0.75, QColor(0xFFFF00)); // Желтый
    gradient.setColorStopAt(0.95, QColor(0xFF0000));  // Красный
    gradient.setColorStopAt(1.0, QColor(0xB03060));  // Бордовый
    colorMap->setGradient(gradient);

    //Диапазон значений для цветового градиента
    colorMap->setDataRange(QCPRange(0, 7000));

    //Настройка делений для оси цветовой шкалы
    QSharedPointer<QCPAxisTickerFixed> colorScaleTicker(new QCPAxisTickerFixed);
    colorScaleTicker->setTickStep(1000);
    colorScale->axis()->setTicker(colorScaleTicker);

    //Настройка делений для вертикальной оси изображения
    axisRect->axis(QCPAxis::atLeft)->setRange(0, height);
    QSharedPointer<QCPAxisTickerFixed> leftAxisTicker(new QCPAxisTickerFixed);
    leftAxisTicker->setTickStep(1000);
    axisRect->axis(QCPAxis::atLeft)->setTicker(leftAxisTicker);
    axisRect->axis(QCPAxis::atLeft)->setRangeReversed(true);

    //Для горизонтальной оси
    axisRect->axis(QCPAxis::atBottom)->setRange(0, width);
    QSharedPointer<QCPAxisTickerFixed> bottomAxisTicker(new QCPAxisTickerFixed);
    bottomAxisTicker->setTickStep(10);
    axisRect->axis(QCPAxis::atBottom)->setTicker(bottomAxisTicker);
}

BScanWindow::~BScanWindow()
{
    delete ui;
}

void BScanWindow::drawBScanWithColorMap(const DataCube& dataCube, BScanMode mode, int sliceIndex)
{
    //Формирование B-scan
    for (int x = 0; x < width; x++) {
        for (int y = 0; y < height; y++) {
            double value = 0.0;
            switch (mode) {
            case BScanMode::TX_SLICE:
                value = dataCube.data[sliceIndex][x][y];
                break;
            case BScanMode::RX_SLICE:
                value = dataCube.data[x][sliceIndex][y];
                break;
            }
            colorMap->data()->setCell(x, y, value);
        }
    }

    ui->plotWidget->replot();
}
