#ifndef CURRENCYAPI_H
#define CURRENCYAPI_H

#include <QMap>
#include <QString>
#include <QNetworkAccessManager>

class CurrencyAPI
{
public:
    CurrencyAPI();
    QString DownloadCurrencyData();
    QMap<QString, double> ParseRates(const QString& json);
    QMap<QString, double> RefreshRates();

private:
    QNetworkAccessManager networkManager;
};

class CurrencyJSONHandler
{
public:
    static void SaveToJSON(const QString &contents, QWidget *parent = nullptr);
    static QString LoadFromJSON();
    static bool SaveCurrencyRatios(const QMap<QString, double> &ratios, QWidget *parent = nullptr);
    static QMap<QString, double> ParseCurrencyRatios(const QString &json);
};

#endif // CURRENCYAPI_H
