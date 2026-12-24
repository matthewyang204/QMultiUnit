#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "mainconv.h"
#include "rounder.h"
#include "additionalconv.h"
#include "currencyapi.h"
#include "debugSSL.h"
#include "gravitysetterdialog.h"

#include <QMessageBox>
#include <QDebug>
#include <limits>
#include <QSignalBlocker>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , mainconversiondicts()
    , PrimaryConverter(mainconversiondicts)
{
    ui->setupUi(this);
    CurrencyRatiosBackup = mainconversiondicts.CurrencyRatios;

#if defined(Q_OS_IOS) || defined(Q_OS_ANDROID)
    ui->menubar->hide();
    setupToolbar();
#else
    hideMobileToolbars();
#endif

    connect(ui->CheckBox1, &QCheckBox::toggled,
            this, &MainWindow::updateRoundingControls);
    connect(ui->actionAbout, &QAction::triggered, this, [this]() {
        QMessageBox::about(
            this,
            QString(),
            tr(
                "<h3>QMultiUnit v1.1.0</h3>"
                "<p>Copyright © 2024-2026 Matthew Yang (杨佳明)</p>"
                "<p><a href=\"https://github.com/matthewyang204/QMultiUnit\">"
                "QMultiUnit Home Page</a></p>"
                R"(<p>This program is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.</p>
            <p>This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.</p>
            <p>You should have received a copy of the GNU General Public License along with this program. If not, see &lt;<a href=\"https://www.gnu.org/licenses/\">https://www.gnu.org/licenses/</a>&gt;.</p>)"
                )
            );
    });
    connect(ui->actionAbout_Qt, &QAction::triggered,
            qApp, &QApplication::aboutQt);

    updateRoundingControls();

    setProgressControlsVisible(false);
    setAirFlowControlsVisible(false);
    setCurrencyControlsVisible(false);

    MainWindow::on_UnitCategorySelector_currentIndexChanged(0);

    printSSLInfo();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupToolbar(){
    ui->toolBar->setMovable(false);
    ui->toolBar2->setMovable(false);
    ui->toolBar->addAction(ui->actionAbout);
    ui->toolBar->addAction(ui->actionAbout_Qt);
    ui->toolBar2->addAction(ui->actionConfigure_custom_gravity);
    ui->toolBar2->addAction(ui->actionLoad_currency_data);
    ui->toolBar2->addAction(ui->actionSave_currency_data);
}

void MainWindow::hideMobileToolbars(){
    ui->toolBar->hide();
    ui->toolBar2->hide();
}

void MainWindow::setProgressControlsVisible(bool visible)
{
    ui->ProgressBar1->setVisible(visible);
}

void MainWindow::updateAuxiliaryControls()
{
    const QString category = ui->UnitCategorySelector->currentText();

    setAirFlowControlsVisible(category == tr("Air Flow"));
    setCurrencyControlsVisible(category == tr("Currency"));
}

void MainWindow::updateRoundingControls()
{
    const bool scientific = ui->sciCheckBox->isChecked();

    if (scientific) {
        ui->CheckBox1->setChecked(false);
        ui->CheckBox2->setChecked(false);
        ui->CheckBox1->setEnabled(false);
        ui->CheckBox2->setEnabled(false);
        return;
    }

    ui->CheckBox1->setEnabled(true);

    if (ui->CheckBox1->isChecked()) {
        ui->CheckBox2->setChecked(false);
        ui->CheckBox2->setEnabled(false);
    } else {
        ui->CheckBox2->setEnabled(true);
    }
}

void MainWindow::setAirFlowControlsVisible(bool visible)
{
    ui->Label5->setVisible(visible);
    ui->Label6->setVisible(visible);
    ui->Label7->setVisible(visible);
    ui->AreaInputBox->setVisible(visible);
    ui->Area2InputBox->setVisible(visible);
    ui->AreaUnitSelector->setVisible(visible);

    ui->Label5->setEnabled(visible);
    ui->Label6->setEnabled(visible);
    ui->Label7->setEnabled(visible);
    ui->AreaInputBox->setEnabled(visible);
    ui->Area2InputBox->setEnabled(visible);
    ui->AreaUnitSelector->setEnabled(visible);
}

void MainWindow::setCurrencyControlsVisible(bool visible)
{
    ui->RefreshCurrencyDataButton->setVisible(visible);
    ui->RefreshCurrencyDataButton->setEnabled(visible);
}

void MainWindow::setCurrencyControlsEnabled(bool enabled){ui->RefreshCurrencyDataButton->setEnabled(enabled);}

void MainWindow::on_CheckBox2_stateChanged(int arg1)
{
    updateRoundingControls();
}


void MainWindow::on_CheckBox1_stateChanged(int arg1)
{
    updateRoundingControls();
}

void MainWindow::on_UnitCategorySelector_currentIndexChanged(int index)
{
    Q_UNUSED(index);

    ui->UnitSelectionBox->clear();
    ui->Unit2SelectionBox->clear();

    // Make some components invisible
    // CFM/LFM-specific stuff
    setAirFlowControlsVisible(false);
    setCurrencyControlsVisible(false);

    QString category = ui->UnitCategorySelector->currentText();
    QStringList units;

    if (category == tr("Temperature")) {
        AdditionalConv additionalconverter(mainconversiondicts);
        units = additionalconverter.TempUnits;

    } else if (category == tr("Speed")) {
        for (auto it = mainconversiondicts.SpeedRatios.begin(); it != mainconversiondicts.SpeedRatios.end(); ++it){
            units.append(it.key());
        }

    } else if (category == tr("Length")) {
        for (auto it = mainconversiondicts.LengthRatios.begin(); it != mainconversiondicts.LengthRatios.end(); ++it){
            units.append(it.key());
        }

    } else if (category == tr("Area")) {
        for (auto it = mainconversiondicts.AreaRatios.begin(); it != mainconversiondicts.AreaRatios.end(); ++it){
            units.append(it.key());
        }

    } else if (category == tr("Volume")) {
        for (auto it = mainconversiondicts.VolumeRatios.begin(); it != mainconversiondicts.VolumeRatios.end(); ++it){
            units.append(it.key());
        }

    } else if (category == tr("Energy")) {
        for (auto it = mainconversiondicts.EnergyRatios.begin(); it != mainconversiondicts.EnergyRatios.end(); ++it){
            units.append(it.key());
        }

    } else if (category == tr("Weight")) {
        for (auto it = mainconversiondicts.WeightRatios.begin(); it != mainconversiondicts.WeightRatios.end(); ++it){
            units.append(it.key());
        }

    } else if (category == tr("Mass")) {
        for (auto it = mainconversiondicts.MassRatios.begin(); it != mainconversiondicts.MassRatios.end(); ++it){
            units.append(it.key());
        }

    } else if (category == tr("Air Flow")) {
        AdditionalConv additionalconverter(mainconversiondicts);
        units = additionalconverter.AFUnits;

        // Make the area input stuff visible
        setAirFlowControlsVisible(true);

    } else if (category == tr("Angle")) {
        for (auto it = mainconversiondicts.AngleRatios.begin(); it != mainconversiondicts.AngleRatios.end(); ++it){
            units.append(it.key());
        }

    } else if (category == tr("Currency")) {
        setCurrencyControlsVisible(true);

        ui->UnitSelectionBox->clear();
        ui->Unit2SelectionBox->clear();

        bool success = on_RefreshCurrencyDataButton_clicked();
        if (!success){
            setCurrencyControlsEnabled(false);
            int index = ui->UnitCategorySelector->findText(previousCategory);
            ui->UnitCategorySelector->setCurrentIndex(index);
            on_UnitCategorySelector_currentIndexChanged(index);
            return;
        }

    } else {
        QMessageBox::warning(
            this,
            tr("Invalid Category"),
            tr("Please select a valid category.")
            );
    }

    // Populate both unit selectors
    ui->UnitSelectionBox->addItems(units);
    ui->Unit2SelectionBox->addItems(units);

    // Set default selections
    if (ui->UnitSelectionBox->count() > 0) {
        ui->UnitSelectionBox->setCurrentIndex(0);
    }

    if (ui->Unit2SelectionBox->count() > 1) {
        ui->Unit2SelectionBox->setCurrentIndex(1);
    }

    previousCategory = category;
}

void MainWindow::ConvertWrapper() {
    bool ok;
    QString userInputStr = ui->Input->text();
    double userInput = userInputStr.toDouble(&ok);
    if (!ok) {
        QMessageBox::warning(this, tr("Invalid Input"), tr("Please enter a valid number."));
        qWarning() << "E: User attempted to convert bad number: " << userInputStr;
        return;
    }
    QString category = ui->UnitCategorySelector->currentText();
    QString fromUnit = ui->UnitSelectionBox->currentText();
    QString toUnit = ui->Unit2SelectionBox->currentText();
    bool shouldRound;
    bool shouldSF = false;
    if (ui->CheckBox1->isChecked()){
        shouldRound = false;
    } else if (ui->CheckBox2->isChecked()){
        shouldRound = false;
        shouldSF = true;
    } else {
        shouldRound = true;
    }
    double result;
    QString areaUnit;
    QString areaHeightStr;
    QString areaWidthStr;
    double areaHeight;
    double areaWidth;
    if (category == tr("Temperature")) {
        AdditionalConv additionalconverter(mainconversiondicts);
        result = additionalconverter.TempConvert(fromUnit, toUnit, userInput);
    } else if (category == tr("Air Flow")) {
        bool widthOK;
        bool heightOK;
        areaUnit = ui->AreaUnitSelector->currentText();
        areaHeightStr = ui->AreaInputBox->text();
        areaWidthStr = ui->Area2InputBox->text();
        areaHeight = areaHeightStr.toDouble(&widthOK);
        areaWidth = areaWidthStr.toDouble(&heightOK);
        if (!widthOK || !heightOK) {
            QMessageBox::warning(
                this,
                tr("Invalid Input"),
                tr("Please enter valid area dimensions.")
                );
            return;
        } else if ((areaHeight == 0 || areaWidth == 0) && (fromUnit == "CFM" || toUnit == "CFM")) {
            QMessageBox::warning(
                this,
                tr("Infinity Warning"),
                tr("Your area is zero; therefore your result is definitely infinity or some other certainly meaningless value.")
                );
            result = std::numeric_limits<double>::infinity();
        } else {
            AdditionalConv additionalconverter(mainconversiondicts);
            if ((areaHeight < 0 || areaWidth < 0)){
                QMessageBox::warning(
                    this,
                    tr("Infinity Warning"),
                    tr("Your area is negative; therefore your stupid result is meaningless despite having passed our sneaky calculation checks.")
                    );
            }
            result = additionalconverter.AFConvert(fromUnit, toUnit, userInput, areaUnit, areaWidth, areaHeight);
        }
    } else {
        result = PrimaryConverter.Convert(category, fromUnit, toUnit, userInput);
    }

    int decimalPlaces = 0;
    int significantFigures = 0;
    const double calculatedResult = result;
    bool roundedToZero = false;
    if (shouldRound) {
        if (category == tr("Air Flow"))
            decimalPlaces = Rounder::GetLowestDecimalPlacesQStr({areaHeightStr, areaWidthStr, userInputStr});
        else
            decimalPlaces = Rounder::GetDecimalPlacesQStr(userInputStr);
        result = Rounder::roundtoDecimalPlaces(result, decimalPlaces);
        roundedToZero = category == tr("Air Flow") &&
                        calculatedResult != 0 &&
                        result == 0;
    } else if (shouldSF) {
        if (category == tr("Air Flow"))
            significantFigures = SigFigs::GetSigFigsFromListQStr({areaHeightStr, areaWidthStr, userInputStr});
        else
            significantFigures = SigFigs::GetSigFigsQStr(userInputStr);
        result = SigFigs::RoundToSigFigs(result, significantFigures);
    }

    QString resultString;
    char roundingType;
    int roundingSize;
    if (ui->sciCheckBox->isChecked()) {
        roundingType = 'e';
        roundingSize = 17;
    } else if (ui->CheckBox1->isChecked()) {
        roundingType = 'g';
        roundingSize = 17;
    } else if (shouldSF) {
        roundingType = 'g';
        roundingSize = significantFigures;
    } else {
        roundingType = 'f';
        roundingSize = decimalPlaces;
    }
    resultString = roundedToZero
                       ? QString::number(calculatedResult, 'g', 17)
                       : QString::number(result, roundingType, roundingSize);
    ui->ResultBox->setText(resultString);
}

void MainWindow::ChangeGravity() {
    GravitySetterDialog dialog(UsedGravity);
    dialog.exec();

    if (!dialog.getAcceptState()){
        return;
    }

    UsedGravity = dialog.getGravity();
    updateGravityOfWeight(mainconversiondicts.MassRatios, mainconversiondicts.WeightRatios, UsedGravity);
}

void MainWindow::on_ConvertButton_clicked()
{
    ConvertWrapper();
}


void MainWindow::on_Input_returnPressed()
{
    ConvertWrapper();
}

bool MainWindow::on_RefreshCurrencyDataButton_clicked()
{
    CurrencyAPI currencyapi;
    setCurrencyControlsEnabled(false);
    ui->ProgressBar1->setVisible(true);
    QMap<QString, double> bakCRatios = CurrencyRatiosBackup;

    try {mainconversiondicts.CurrencyRatios = currencyapi.RefreshRates();}
    catch (const std::exception& e) {
        if (bakCRatios.size() < 2) {
            QMessageBox::warning(
                this,
                tr("Currency Data Error"),
                tr("Unable to update currency data; no previous data:\n%1")
                    .arg(e.what())
                );
            ui->ProgressBar1->setVisible(false);
            setCurrencyControlsEnabled(true);
            return false;
        } else {
            QMessageBox::warning(
                this,
                tr("Currency Data Error"),
                tr("Unable to update currency data; falling back to previously fetched data:\n%1")
                    .arg(e.what())
                );
            mainconversiondicts.CurrencyRatios = bakCRatios;
        }
    }
    ui->UnitSelectionBox->clear();
    ui->Unit2SelectionBox->clear();
    QStringList units;
    if (mainconversiondicts.CurrencyRatios.contains("CNY")) {
        units.append("CNY");
    }
    if (mainconversiondicts.CurrencyRatios.contains("USD")) {
        units.append("USD");
    }
    if (mainconversiondicts.CurrencyRatios.contains("EUR")) {
        units.append("EUR");
    }
    for (auto it = mainconversiondicts.CurrencyRatios.begin(); it != mainconversiondicts.CurrencyRatios.end(); ++it){
        if (it.key() == "CNY" || it.key() == "USD" || it.key() == "EUR") {
            continue;
        }
        units.append(it.key());
    }
    ui->UnitSelectionBox->addItems(units);
    ui->Unit2SelectionBox->addItems(units);
    CurrencyRatiosBackup = mainconversiondicts.CurrencyRatios;

    // Set default selections
    if (ui->UnitSelectionBox->count() > 0) {
        ui->UnitSelectionBox->setCurrentIndex(0);
    }

    if (ui->Unit2SelectionBox->count() > 1) {
        ui->Unit2SelectionBox->setCurrentIndex(1);
    }
    
    ui->ProgressBar1->setVisible(false);
    setCurrencyControlsEnabled(true);

    return true;
}

void MainWindow::on_sciCheckBox_stateChanged(int arg1)
{
    updateRoundingControls();
}


void MainWindow::on_actionConfigure_custom_gravity_triggered()
{
    ChangeGravity();
}

void MainWindow::SaveCurrencyDataToFile(){
    if (ui->UnitCategorySelector->currentText() != tr("Currency")){
        ui->UnitCategorySelector->setCurrentText(tr("Currency"));
    }
    CurrencyJSONHandler::SaveCurrencyRatios(mainconversiondicts.CurrencyRatios, this);
}

void MainWindow::LoadCurrencyDataFromFile()
{
    QString json = CurrencyJSONHandler::LoadFromJSON();

    if (json.isEmpty())
        return;

    QMap<QString, double> loadedRatios;

    try
    {
        loadedRatios = CurrencyJSONHandler::ParseCurrencyRatios(json);
    }
    catch (const std::exception &ex)
    {
        QMessageBox::warning(
            this,
            tr("Currency Data Error"),
            tr("Failed to load currency data from file. "
               "Please make sure the file exists and is in the correct format.\n\n%1")
                .arg(ex.what())
            );
        return;
    }

    mainconversiondicts.CurrencyRatios = loadedRatios;

    {
        QSignalBlocker blocker(ui->UnitCategorySelector);
        ui->UnitCategorySelector->setCurrentText(tr("Currency"));
        setCurrencyControlsVisible(true);
        setCurrencyControlsEnabled(true);
    }

    ui->UnitSelectionBox->clear();
    ui->Unit2SelectionBox->clear();

    QStringList units;

    if (loadedRatios.contains("CNY")) units.append("CNY");
    if (loadedRatios.contains("USD")) units.append("USD");
    if (loadedRatios.contains("EUR")) units.append("EUR");

    for (auto it = loadedRatios.constBegin();
         it != loadedRatios.constEnd(); ++it)
    {
        if (it.key() == "CNY" ||
            it.key() == "USD" ||
            it.key() == "EUR")
            continue;

        units.append(it.key());
    }

    ui->UnitSelectionBox->addItems(units);
    ui->Unit2SelectionBox->addItems(units);

    int cnyIndex = ui->UnitSelectionBox->findText("CNY");

    if (cnyIndex >= 0)
        ui->UnitSelectionBox->setCurrentIndex(cnyIndex);

    if (ui->Unit2SelectionBox->count() > 1)
        ui->Unit2SelectionBox->setCurrentIndex(1);

    if (loadedRatios.size() < 2)
    {
        QMessageBox::warning(
            this,
            tr("Currency Data Warning"),
            tr("The loaded currency data contains fewer than two entries. "
               "It may be insufficient for conversion.")
            );
    }

    CurrencyRatiosBackup = loadedRatios;
}

void MainWindow::on_actionSave_currency_data_triggered()
{
    SaveCurrencyDataToFile();
}


void MainWindow::on_actionLoad_currency_data_triggered()
{
    LoadCurrencyDataFromFile();
}

