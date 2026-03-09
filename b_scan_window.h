#ifndef B_SCAN_WINDOW_H
#define B_SCAN_WINDOW_H

#include <QDialog>
#include "qcustomplot.h"
#include "data_cube.h"
#include "app_types.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class BScanWindow;
}
QT_END_NAMESPACE

class BScanWindow : public QDialog
{
    Q_OBJECT

public:
    explicit BScanWindow(QWidget *parent = nullptr);
    ~BScanWindow();

public slots:
    void drawBScanWithColorMap(const DataCube& dataCube, BScanMode mode, int sliceIndex);

private:
    Ui::BScanWindow *ui;
    QCPColorScale *colorScale;
    QCPAxisRect *axisRect;
    QCPColorMap *colorMap;
    QCPMarginGroup *marginGroup;
    QCPColorGradient gradient;
    int const width = 64;
    int const height = 8192;
};

#endif // B_SCAN_WINDOW_H
