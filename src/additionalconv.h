#ifndef ADDITIONALCONV_H
#define ADDITIONALCONV_H

#include "mainconv.h"

#include <QString>

class AdditionalConv
{
public:
    AdditionalConv(ConversionDicts& mainconversiondicts);
    double TempConvert(QString fromUnit, QString toUnit, double userInput);
    double AFConvert(QString fromUnit, QString toUnit, double userInput, QString areaUnit, double areaWidth, double areaHeight);

    const QStringList TempUnits = QStringList({
        "C",
        "F",
        "K"
    });

    const QStringList AFUnits = QStringList({
        "CFM",
        "LFM",
        "MPH",
        "km/h",
        "ft/s",
        "m/s"
    });
private:
    ConversionDicts& primaryconversiondicts;
};

#endif // ADDITIONALCONV_H
