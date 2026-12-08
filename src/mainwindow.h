#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "mainconv.h"

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

    void hideMobileToolbars();
    void setProgressControlsVisible(bool visible);
    void setAirFlowControlsVisible(bool visible);
    void setCurrencyControlsVisible(bool visible);
    void setCurrencyControlsEnabled(bool enabled);
    ConversionDicts mainconversiondicts;
    QString previousCategory = "Temperature";

private slots:
    void setupToolbar();

    void updateAuxiliaryControls();
    void updateRoundingControls();

    void on_CheckBox2_stateChanged(int arg1);

    void on_CheckBox1_stateChanged(int arg1);

    void on_UnitCategorySelector_currentIndexChanged(int index);

    void on_ConvertButton_clicked();

    void on_Input_returnPressed();

    bool on_RefreshCurrencyDataButton_clicked();

    void on_sciCheckBox_stateChanged(int arg1);

    void on_actionConfigure_custom_gravity_triggered();

    void on_actionSave_currency_data_triggered();

    void on_actionLoad_currency_data_triggered();

private:
    Ui::MainWindow *ui;
    MainConverter PrimaryConverter;

    QMap<QString, double> CurrencyRatiosBackup;

    void ConvertWrapper();
    void ChangeGravity();
    void SaveCurrencyDataToFile();
    void LoadCurrencyDataFromFile();
};
#endif // MAINWINDOW_H
