#include "gravitysetterdialog.h"
#include "ui_GravitySetterDialog.h"

GravitySetterDialog::GravitySetterDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::GravitySetterDialog)
{
    ui->setupUi(this);
    this->setWindowFlags(
        this->windowFlags() & ~Qt::WindowCloseButtonHint
    );
}

GravitySetterDialog::~GravitySetterDialog()
{
    delete ui;
}
