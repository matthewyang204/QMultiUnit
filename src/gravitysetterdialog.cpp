#include "gravitysetterdialog.h"
#include "ui_GravitySetterDialog.h"

#include <QCloseEvent>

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

}

GravitySetterDialog::~GravitySetterDialog()
{
    delete ui;
}

void GravitySetterDialog::closeEvent(QCloseEvent *event)
{
    event->ignore();
}
