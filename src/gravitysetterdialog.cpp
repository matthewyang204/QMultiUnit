#include "gravitysetterdialog.h"
#include "ui_gravitysetterdialog.h"

#include <QCloseEvent>
#include <QString>
#include <QDebug>
#include <QDate>
#include <QMessageBox>
#include <QKeyEvent>

double EarthAltitude2Gravity(double altitude){
    const double G = 0.000000000066743;
    const double M = 5.9722E+24;
    const double R = 6371000.0;

    double distance = R + altitude;
    double gravity = (G * M) / (distance * distance);

    QDate today = QDate::currentDate();

    if ((today.month() == 1 && today.day() == 4) || (today.month() == 12 && today.day() == 25)){
        qDebug() << "EASTEREGG: Newton's Law was here!";
    }

    return gravity;
}

double getPresetValue(const QList<QPair<QString, double>> &presets, const QString &name)
{
    for (const auto &preset : presets) {
        if (preset.first == name) {
            return preset.second;
        }
    }

    return NAN;
}

void updateGravityOfWeight(const QMap<QString, double> &massdict, QMap<QString, double> &weightdict, const double gravityVal){
    for (auto it = massdict.begin(); it != massdict.end(); ++it){
        weightdict["Earth " + it.key()] = it.value() * gravityVal;
    }
}

GravitySetterDialog::GravitySetterDialog(double defaultGravity, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::GravitySetterDialog)
{
    ui->setupUi(this);
    connect(ui->usePresetButton, &QPushButton::clicked, this, &GravitySetterDialog::onUsePresetButtonClicked);
    connect(ui->altitudeButton, &QPushButton::clicked, this, &GravitySetterDialog::onAltitudeButtonClicked);
    connect(ui->gravityButton, &QPushButton::clicked, this, &GravitySetterDialog::onGravityButtonClicked);
    connect(ui->buttonBox, &QDialogButtonBox::rejected, this, &GravitySetterDialog::onButtonBoxRejected);
    connect(ui->buttonBox, &QDialogButtonBox::accepted, this, &GravitySetterDialog::onButtonBoxAccepted);
    setWindowFlag(Qt::WindowCloseButtonHint, false); // Disable the close button
    gravity = defaultGravity;

    QDate today = QDate::currentDate();
    if (
        (today.month() == 1 && today.day() == 21) ||  // Squirrels are just bad
        (today.month() == 2 && today.day() == 2)  ||  // Groundhog are just as bad
        (today.month() == 3 && today.day() == 3)  ||  // World Wildlife Day
        (today.month() == 3 && today.day() == 14) ||  // Pi Day
        (today.month() == 4 && today.day() == 1)  ||  // April Fools' Day
        (today.month() == 4 && today.day() == 22) ||  // Earth Day
        (today.month() == 4 && today.day() == 23) ||  // St. George's Day
        (today.month() == 6 && today.day() == 6)  ||  // 6/6
        (today.month() == 6 && today.day() == 21) ||  // Summer Solstice
        (today.month() == 9 && today.day() == 4)  ||  // National Wildlife
        (today.month() == 10 && today.day() == 31)||  // A day of evil for sure
        (today.month() == 12 && today.day() == 25)    // Christmas
        ) {
        Presets.append({"Squirrel", INFINITY});
        qDebug() << "EASTEREGG: Squirrel!";
    }

    ui->presetComboBox->clear();
    for (const auto &preset : Presets) {
        ui->presetComboBox->addItem(preset.first);
    }
    if (ui->presetComboBox->count() > 0) {
        ui->presetComboBox->setCurrentIndex(0);
    }
    SyncValues();
}

GravitySetterDialog::~GravitySetterDialog()
{
    delete ui;
}

void GravitySetterDialog::closeEvent(QCloseEvent *event)
{
    event->ignore();
}

void GravitySetterDialog::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Return ||
        event->key() == Qt::Key_Enter) {
        event->ignore();
        return;
    }

    QDialog::keyPressEvent(event);
}

double GravitySetterDialog::getGravity(){
    return gravity;
}

double GravitySetterDialog::getAltitude(){
    return altitude;
}

bool GravitySetterDialog::getAcceptState(){
    return accepted;
}

void GravitySetterDialog::onButtonBoxAccepted()
{
    delete ui;
    accepted = true;
    reject();
}

void GravitySetterDialog::onButtonBoxRejected()
{
    delete ui;
    accepted = false;
    accept();
}

void GravitySetterDialog::SyncValues(){
    ui->altitudeTextBox->setText(QString::number(altitude));
    ui->gravityTextBox->setText(QString::number(gravity));
}

void GravitySetterDialog::SetGravity(){
    bool ok;
    double userInput = ui->gravityTextBox->text().toDouble(&ok);
    if (!ok){
        QMessageBox::warning(this, tr("Invalid Input"), tr("Please enter a valid number."));
        return;
    }

    gravity = userInput;
    SyncValues();
}

void GravitySetterDialog::SetGravityByAltitude(){
    bool ok;
    double userInput = ui->altitudeTextBox->text().toDouble(&ok);
    if (!ok){
        QMessageBox::warning(this, tr("Invalid Input"), tr("Please enter a valid number."));
        return;
    }

    altitude = userInput;
    gravity = EarthAltitude2Gravity(altitude);
    SyncValues();
}

void GravitySetterDialog::SetGravityByPreset(){
    QString userInput = ui->presetComboBox->currentText();
    gravity = getPresetValue(Presets, userInput);
    SyncValues();
}

void GravitySetterDialog::onGravityButtonClicked()
{
    SetGravity();
}


void GravitySetterDialog::onAltitudeButtonClicked()
{
    SetGravityByAltitude();
}


void GravitySetterDialog::onUsePresetButtonClicked()
{
    SetGravityByPreset();
}

