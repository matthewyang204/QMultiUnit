#ifndef ROUNDER_H
#define ROUNDER_H

#include <vector>
#include <QString>

class Rounder
{
public:
    Rounder();
    static int GetDecimalPlaces(double number);
    static int GetDecimalPlacesQStr(QString number);
    static double roundtoDecimalPlaces(double number, int decimalPlaces);
    static int RoundToNearestInteger(double number);
    static int GetHighestDecimalPlaces(std::vector<double> numbers);
    static int GetLowestDecimalPlaces(std::vector<double> numbers);
    static int GetLowestDecimalPlacesQStr(std::vector<QString> numbers);
};

class SigFigs
{
public:
    static double RoundToSigFigs(double value, int sigFigs);
    static int GetSigFigs(double value);
    static int GetSigFigsQStr(QString value);
    static int GetSigFigsFromList(const std::vector<double>& values);
    static int GetSigFigsFromListQStr(const std::vector<QString>& values);
};

#endif // ROUNDER_H
