#include "gravitysetterdialog.h"
#include "ui_GravitySetterDialog.h"
#include "mainconv.h"

#include <QCloseEvent>
#include <QString>

GravitySetterDialog::GravitySetterDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::GravitySetterDialog)
{
    ui->setupUi(this);
    setWindowFlag(Qt::WindowCloseButtonHint, false); // Disable the close button

    ui->presetComboBox->clear();
    for (const auto &preset : Presets) {
        ui->presetComboBox->addItem(preset.first);
    }
    if (ui->presetComboBox->count() > 0) {
        ui->presetComboBox->setCurrentIndex(0);
    }

    ui->altitudeTextBox->setPlainText("0");
    ui->gravityTextBox->setPlainText(QString::number(StandardGravity));
}

GravitySetterDialog::~GravitySetterDialog()
{
    delete ui;
}

void GravitySetterDialog::closeEvent(QCloseEvent *event)
{
    event->ignore();
}
