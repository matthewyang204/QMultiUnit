#include "gravitysetterdialog.h"
#include "ui_gravitysetterdialog.h"

#include <QCloseEvent>
#include <QString>

GravitySetterDialog::GravitySetterDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::GravitySetterDialog)
{
    ui->setupUi(this);
    connect(ui->buttonBox, &QDialogButtonBox::rejected, this, &GravitySetterDialog::onButtonBoxRejected);
    connect(ui->buttonBox, &QDialogButtonBox::accepted, this, &GravitySetterDialog::onButtonBoxAccepted);
    setWindowFlag(Qt::WindowCloseButtonHint, false); // Disable the close button

    ui->presetComboBox->clear();
    for (const auto &preset : Presets) {
        ui->presetComboBox->addItem(preset.first);
    }
    if (ui->presetComboBox->count() > 0) {
        ui->presetComboBox->setCurrentIndex(0);
    }

    ui->altitudeTextBox->setPlainText(QString::number(altitude));
    ui->gravityTextBox->setPlainText(QString::number(gravity));
}

GravitySetterDialog::~GravitySetterDialog()
{
    delete ui;
}

void GravitySetterDialog::closeEvent(QCloseEvent *event)
{
    event->ignore();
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

