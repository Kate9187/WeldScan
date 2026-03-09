#ifndef DATA_CUBE_H
#define DATA_CUBE_H

#include <memory>
#include <QVector>

const int TX = 64;
const int RX = 64;
const int SAMPLES = 8192;

struct DataCube {
    std::unique_ptr<double[][RX][SAMPLES]> data;

    double globalMin;
    double globalMax;

    DataCube() : globalMin(0.0), globalMax(0.0) {
        data = std::unique_ptr<double[][RX][SAMPLES]>(new double[TX][RX][SAMPLES]{});
    }
};

#endif // DATA_CUBE_H
