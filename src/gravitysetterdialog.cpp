#include "gravitysetterdialog.h"
#include "ui_GravitySetterDialog.h"

#include <QCloseEvent>

GravitySetterDialog::GravitySetterDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::GravitySetterDialog)
{
    ui->setupUi(this);
    setWindowFlag(Qt::WindowCloseButtonHint, false); // Disable the close button


}

GravitySetterDialog::~GravitySetterDialog()
{
    delete ui;
}

void GravitySetterDialog::closeEvent(QCloseEvent *event)
{
    event->ignore();
}
