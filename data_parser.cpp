#include <QFile>
#include <QDataStream>
#include <memory>
#include "data_parser.h"
#include "data_cube.h"

DataParser::DataParser(QObject *parent)
    : QObject(parent)
{

}

std::unique_ptr<DataCube> DataParser::processFile(const QString &filePath)
{
    QFile file(filePath);

    if (!file.open(QIODevice::ReadOnly)) {
        throw std::runtime_error("Couldn't open the file");
    }

    //Общее количество элементов в одной части пакета
    const qint64 elementsPerPart = static_cast<qint64>(TX) * static_cast<qint64>(RX) * static_cast<qint64>(SAMPLES);
    //Ожидаемый размер файла в байтах
    const qint64 totalFileSize = elementsPerPart * sizeof(qint16) * 2;

    if (file.size() != totalFileSize) {
        throw std::runtime_error("The file size does not match the expected size");
    }

    QDataStream stream(&file);
    stream.setByteOrder(QDataStream::LittleEndian);

    auto result = std::unique_ptr<DataCube>(new DataCube());
    qint16 rawValue;

    //Запись в массив первой части пакета из файла
    for (int t = 0; t < TX; t++) {
        for (int r = 0; r < RX; r++) {
            for (int s = 0; s < SAMPLES; s++) {
                stream>> rawValue;
                if (stream.status() != QDataStream::Ok) throw std::runtime_error("Error reading the file");
                result->data[t][r][s] = static_cast<double>(rawValue);
            }
        }
    }

    //Переменные для поиска минимального и максимального значения в пакете
    double minFound = std::numeric_limits<double>::max();
    double maxFound = std::numeric_limits<double>::lowest();

    //Чтение второй части пакета, вычисление и запись итогового сигнала на месте первой части пакета в массиве
    for (int t = 0; t < TX; t++) {
        for (int r = 0; r < RX; r++) {
            for (int s = 0; s < SAMPLES; s++) {
                stream >> rawValue;
                if (stream.status() != QDataStream::Ok) throw std::runtime_error("Error reading the file");

                double a0 = result->data[t][r][s];
                double a1 = static_cast<double>(rawValue);

                double finalValue = std::sqrt((a0 * a0) + (a1 * a1));
                result->data[t][r][s] = finalValue;

                minFound = std::min(minFound, finalValue);
                maxFound = std::max(maxFound, finalValue);
            }
        }
    }

    result->globalMin = minFound;
    result->globalMax = maxFound;

    file.close();

    return result;
}


