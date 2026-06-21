#pragma once
#include <QString>
#include <cmath>
#include <stdexcept>

enum class AngleMode { Degrees, Radians };

class CalculatorEngine {
public:
    CalculatorEngine();

    void setAngleMode(AngleMode mode);
    AngleMode angleMode() const;

    // Основные операции
    void inputDigit(int digit);
    void inputDot();
    void inputOperator(char op);
    void inputFunction(const QString& fn);
    void inputConstant(const QString& c);
    void inputSign();
    void inputPercent();
    void openParen();
    void closeParen();
    void calculate();
    void clear();
    void backspace();

    QString displayValue() const;
    QString expressionText() const;

private:
    double toRad(double deg) const;
    double fromRad(double rad) const;
    double applyFunction(const QString& fn, double arg);
    double evalExpression(const QString& expr);

    QString m_display;
    QString m_expression;
    double m_result;
    bool m_newNumber;
    bool m_hasResult;
    AngleMode m_angleMode;

    QString m_pendingFn;
    bool m_inFnArg;
};