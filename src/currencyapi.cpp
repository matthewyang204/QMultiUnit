#include "currencyapi.h"

#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QDebug>
#include <QEventLoop>
#include <stdexcept>
#include <QFileDialog>
#include <QFile>
#include <QMessageBox>

CurrencyAPI::CurrencyAPI() {}

QString CurrencyAPI::DownloadCurrencyData(){
    QUrl url("https://api.frankfurter.dev/v2/rates?base=CNY");

    QNetworkRequest request(url);
    QNetworkReply* reply = networkManager.get(request);

    QEventLoop loop;

    QObject::connect(
        reply,
        &QNetworkReply::finished,
        &loop,
        &QEventLoop::quit
        );

    loop.exec();

    if (reply->error() != QNetworkReply::NoError) {
        QString error = reply->errorString();
        reply->deleteLater();

        throw std::runtime_error(
            (QObject::tr("Currency API request failed: ") + error).toStdString()
            );
    }

    QByteArray data = reply->readAll();

    reply->deleteLater();

    QString json = QString::fromUtf8(data);

    qInfo() << "I: Downloaded new currency data:" << json;

    return json;
}

QMap<QString, double> CurrencyAPI::ParseRates(const QString& json){
    QMap<QString, double> dict;

    QJsonParseError parseError;
    QJsonDocument document =
        QJsonDocument::fromJson(json.toUtf8(), &parseError);

    if (parseError.error != QJsonParseError::NoError) {
        throw std::invalid_argument(
            (QObject::tr("Invalid currency JSON: ") +
             parseError.errorString()).toStdString()
            );
    }

    if (!document.isArray()) {
        throw std::invalid_argument(
            QObject::tr("Currency API returned an unexpected JSON format.").toStdString()
            );
    }

    QJsonArray items = document.array();

    // Base currency
    dict["CNY"] = 1.0;

    for (const QJsonValue& value : items) {
        if (!value.isObject()) {
            continue;
        }

        QJsonObject item = value.toObject();

        QString quote = item["quote"].toString();
        double rate = item["rate"].toDouble();

        if (quote.isEmpty() || rate == 0.0) {
            continue;
        }

        dict[quote] = 1.0 / rate;
    }

    return dict;
}

QMap<QString, double> CurrencyAPI::RefreshRates(){
    QString json = DownloadCurrencyData();
    return ParseRates(json);
}

void CurrencyJSONHandler::SaveToJSON(const QString &contents, QWidget *parent)
{
    QString fileName = QFileDialog::getSaveFileName(
        parent,
        QObject::tr("Save Currency Rates"),
        QObject::tr("rates.json"),
        QObject::tr("JSON Files (*.json);;All Files (*.*)")
        );

    if (!fileName.isEmpty())
    {
        QFile file(fileName);

        if (file.open(QIODevice::WriteOnly | QIODevice::Text))
        {
            file.write(contents.toUtf8());
            file.close();
        }
        else
        {
            QMessageBox::warning(
                nullptr,
                QObject::tr("Save Error"),
                QObject::tr("Could not save the JSON file:") + "\n" + file.errorString()
                );
        }
    }
}

QString CurrencyJSONHandler::LoadFromJSON()
{
    QString fileName = QFileDialog::getOpenFileName(
        nullptr,
        QObject::tr("Load Currency Rates"),
        QString(),
        QObject::tr("JSON Files (*.json);;All Files (*.*)")
        );

    if (!fileName.isEmpty())
    {
        QFile file(fileName);

        if (file.open(QIODevice::ReadOnly | QIODevice::Text))
        {
            QString json = QString::fromUtf8(file.readAll());
            file.close();

            return json;
        }
        else
        {
            QMessageBox::warning(
                nullptr,
                QObject::tr("Load Error"),
                QObject::tr("Could not load the JSON file:") + "\n" + file.errorString()
                );
        }
    }

    return QString();
}

bool CurrencyJSONHandler::SaveCurrencyRatios(const QMap<QString, double> &ratios, QWidget *parent)
{
    try
    {
        QJsonObject jsonObject;

        for (auto it = ratios.constBegin(); it != ratios.constEnd(); ++it)
        {
            jsonObject.insert(it.key(), it.value());
        }

        QJsonDocument document(jsonObject);
        QString json = document.toJson(QJsonDocument::Indented);

        SaveToJSON(json, parent);

        return true;
    }
    catch (const std::exception &ex)
    {
        qDebug() << "Error saving currency ratios:" << ex.what();
        return false;
    }
}

QMap<QString, double> CurrencyJSONHandler::ParseCurrencyRatios(const QString &json)
{
    QJsonParseError parseError;
    QJsonDocument document = QJsonDocument::fromJson(
        json.toUtf8(), &parseError
        );

    if (parseError.error != QJsonParseError::NoError)
    {
        throw std::invalid_argument(
            (QObject::tr("Invalid currency JSON: ") + parseError.errorString()).toStdString()
            );
    }

    if (!document.isObject())
    {
        throw std::invalid_argument(
            QObject::tr("Currency JSON must contain an object.").toStdString()
            );
    }

    QJsonObject object = document.object();
    QMap<QString, double> ratios;

    for (auto it = object.constBegin(); it != object.constEnd(); ++it)
    {
        if (!it.value().isDouble() ||
            it.value().toDouble() <= 0.0)
        {
            throw std::invalid_argument(
                (QObject::tr("Invalid ratio for currency: ") + it.key()).toStdString()
                );
        }

        ratios.insert(it.key(), it.value().toDouble());
    }

    if (ratios.isEmpty())
    {
        throw std::invalid_argument(QObject::tr("Currency data is empty.").toStdString());
    }

    return ratios;
}
