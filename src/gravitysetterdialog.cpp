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

GravitySetterDialog::GravitySetterDialog(double defaultGravity, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::GravitySetterDialog)
{
    ui->setupUi(this);
    connect(ui->buttonBox, &QDialogButtonBox::rejected, this, &GravitySetterDialog::onButtonBoxRejected);
    connect(ui->buttonBox, &QDialogButtonBox::accepted, this, &GravitySetterDialog::onButtonBoxAccepted);
    setWindowFlag(Qt::WindowCloseButtonHint, false); // Disable the close button
    gravity = defaultGravity;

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
    double userInputStr = ui->gravityTextBox->text().toDouble(&ok);
    if (!ok){
        QMessageBox::warning(this, tr("Invalid Input"), tr("Please enter a valid number."));
    }
}
