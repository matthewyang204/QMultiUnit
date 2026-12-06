#ifndef GRAVITYSETTERDIALOG_H
#define GRAVITYSETTERDIALOG_H

#include "mainconv.h"

#include <QDialog>
#include <QMap>
#include <QList>
#include <QPair>
#include <QString>

namespace Ui {
class GravitySetterDialog;
}

class GravitySetterDialog : public QDialog
{
    Q_OBJECT

public:
    explicit GravitySetterDialog(double defaultGravity = StandardGravity, QWidget *parent = nullptr);
    ~GravitySetterDialog();

    QList<QPair<QString, double>> Presets = {
        {"Earth", 9.80665},
        {"Mariana Trench", 9.8541},
        {"Mount Everest", 9.784},
        {"Earth's Moon", 1.625},
        {"Mercury", 3.7},
        {"Venus", 8.87},
        {"Mars", 3.721},
        {"Jupiter", 24.79},
        {"Saturn", 10.44},
        {"Uranus", 9.01},
        {"Neptune", 11.27},
        {"Pluto", 0.616},
        {"Ceres", 0.284},
        {"The Sun", 274.21}
    };

    double getGravity();
    double getAltitude();
    bool getAcceptState();

private:
    Ui::GravitySetterDialog *ui;

    double gravity = StandardGravity;
    double altitude = 0;
    bool accepted = false;

    void SyncValues();
    void SetGravity();
    void SetGravityByAltitude();
    void SetGravityByPreset();

protected:
    void closeEvent(QCloseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void onButtonBoxAccepted();
    void onButtonBoxRejected();
    void onGravityButtonClicked();
    void onAltitudeButtonClicked();
    void onUsePresetButtonClicked();
};

double EarthAltitude2Gravity(double altitude);
double getPresetValue(const QList<QPair<QString, double>> &presets, const QString &name);
void updateGravityOfWeight(const QMap<QString, double> &massdict, QMap<QString, double> &weightdict, const double gravityVal);

#endif // GRAVITYSETTERDIALOG_H
