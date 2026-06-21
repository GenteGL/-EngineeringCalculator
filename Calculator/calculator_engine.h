#pragma once
#include <QString>
#include <cmath>
#include <stdexcept>

// Режим угла
enum class AngleMode { Degrees, Radians };

class CalculatorEngine {
public:
    CalculatorEngine();

    void setAngleMode(AngleMode mode);
    AngleMode angleMode() const;

    // Основные операции
    void inputDigit(int digit);
    void inputDot();
    void inputOperator(char op);  // '+', '-', '*', '/'
    void inputFunction(const QString& fn); // "sin","cos","tan","log","ln","sqrt","pow2" ...
    void inputConstant(const QString& c);  // "pi", "e"
    void inputSign();       // +/-
    void inputPercent();
    void openParen();
    void closeParen();
    void calculate();       // =
    void clear();           // AC
    void backspace();

    QString displayValue() const;   // то что показывать в большом дисплее
    QString expressionText() const; // то что показывать в строке выражения

private:
    double toRad(double deg) const;
    double fromRad(double rad) const;
    double applyFunction(const QString& fn, double arg);
    double evalExpression(const QString& expr);

    QString m_display;        // текущее введённое число
    QString m_expression;     // вся строка выражения
    double  m_result;
    bool    m_newNumber;      // следующий ввод — новое число
    bool    m_hasResult;      // только что нажали =
    AngleMode m_angleMode;

    QString m_pendingFn;      // функция ожидает аргумент: "sin", "cos" и т.д.
    bool    m_inFnArg;        // сейчас вводим аргумент функции
};