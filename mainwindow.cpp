#include <QFileDialog>
#include <QFutureWatcher>
#include <QFuture>
#include <QtConcurrent>
#include <QMessageBox>
#include <QImage>
#include <QProgressDialog>
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "b_scan_window.h"
#include "data_parser.h"
#include "data_cube.h"
#include "app_types.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setWindowTitle("Cursor control"); //заголовок главного окна

    //Создание объекта второго окна
    bscanWindow = new BScanWindow(this);
    bscanWindow->setWindowTitle("B-scan Viewer");

    //Объект для отслеживания асинхронных вычислений
    futureWatcher = new QFutureWatcher<std::shared_ptr<DataCube>>(this);

    ui->txRadioButton->setChecked(true);

    //Элементы на форме неактивны
    setControlsEnabled(false);
    ui->loadBinaryButton->setEnabled(true);

    connect(futureWatcher, &QFutureWatcher<std::unique_ptr<DataCube>>::finished, this, &MainWindow::handleProcessingFinished);
    connect(ui->indexSlider, &QSlider::valueChanged, this, &MainWindow::updateBScanImage);
    connect(ui->indexSlider, &QSlider::valueChanged, ui->sliderLabel, qOverload<int>(&QLabel::setNum));
    connect(ui->txRadioButton, &QRadioButton::toggled, this, &MainWindow::updateBScanImage);
}

MainWindow::~MainWindow()
{
    if (bscanWindow) {
        bscanWindow->close();
    }
    delete ui;
}

void MainWindow::on_loadBinaryButton_clicked()
{
    QString filePath = QFileDialog::getOpenFileName(this, "Open the binary file", "", "Binary Files (*.binary);;All Files (*)");

    if (filePath.isEmpty()) {
        return;
    }

    setControlsEnabled(false);

    //В отдельном потоке запускается парсинг файла
    QFuture<std::shared_ptr<DataCube>> future = QtConcurrent::run([filePath]() {
        DataParser parser;
        auto parsedData = parser.processFile(filePath);
        if (!parsedData){
            throw std::runtime_error("Failed to parse file: " + filePath.toStdString());
        }
        return std::shared_ptr<DataCube>(std::move(parsedData));
    });

    futureWatcher->setFuture(future);

    ui->loadBinaryButton->setText("Processing...");
}

void MainWindow::handleProcessingFinished()
{
    try {
        //Получаем результат асинхронного вычисления
        dataCube = futureWatcher->result();
        if (!dataCube){
            QMessageBox::information(this, "Uploading data", "The data upload operation was canceled or failed to complete");
            ui->loadBinaryButton->setEnabled(true);
            ui->loadBinaryButton->setText("Load .binary...");
            return;
        }

        //Включаем элементы на форме
        setControlsEnabled(true);
        ui->loadBinaryButton->setText("Load .binary...");

        //Рисуем новое изображение
        updateBScanImage();
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Processing error", e.what());
        ui->loadBinaryButton->setEnabled(true);
        ui->loadBinaryButton->setText("Load .binary...");
    }
}

void MainWindow::updateBScanImage()
{
    if (!dataCube) {
        return;
    }

    int sliceIndex = ui->indexSlider->value();
    BScanMode mode;

    if (ui->txRadioButton->isChecked()) {
        mode = TX_SLICE;
    } else {
        mode = RX_SLICE;
    }

    //Вызов метода для построения изображения
    bscanWindow->drawBScanWithColorMap(*dataCube, mode, sliceIndex);

    bscanWindow->show();
}

void MainWindow::setControlsEnabled(bool enabled)
{
    ui->indexSlider->setEnabled(enabled);
    ui->viewModeGrBox->setEnabled(enabled);
    ui->txRadioButton->setEnabled(enabled);
    ui->rxRadioButton->setEnabled(enabled);
    ui->loadBinaryButton->setEnabled(enabled);
}
