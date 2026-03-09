#ifndef DATA_PARSER_H
#define DATA_PARSER_H

#include <QObject>
#include <memory>
#include "data_cube.h"

class DataParser : public QObject
{
    Q_OBJECT

public:
    explicit DataParser(QObject *parent = nullptr);

public slots:
    std::unique_ptr<DataCube> processFile(const QString &filePath);
};

#endif // DATA_PARSER_H
