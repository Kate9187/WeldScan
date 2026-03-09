#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QFutureWatcher>
#include <memory>

class BScanWindow;
struct DataCube;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_loadBinaryButton_clicked();
    void handleProcessingFinished();
    void updateBScanImage();


private:
    Ui::MainWindow *ui;

    BScanWindow* bscanWindow;
    std::shared_ptr<DataCube> dataCube;
    QFutureWatcher<std::shared_ptr<DataCube>>* futureWatcher;

    void setControlsEnabled(bool enabled);
};
#endif // MAINWINDOW_H
