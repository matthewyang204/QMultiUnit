#ifndef GRAVITYSETTERDIALOG_H
#define GRAVITYSETTERDIALOG_H

#include <QDialog>

namespace Ui {
class GravitySetterDialog;
}

class GravitySetterDialog : public QDialog
{
    Q_OBJECT

public:
    explicit GravitySetterDialog(QWidget *parent = nullptr);
    ~GravitySetterDialog();

private:
    Ui::GravitySetterDialog *ui;

protected:
    void closeEvent(QCloseEvent *event) override;
};

#endif // GRAVITYSETTERDIALOG_H
