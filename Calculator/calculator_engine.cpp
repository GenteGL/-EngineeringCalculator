#include "calculator_engine.h"
#include <QStack>
#include <QStringList>
#include <QDebug>
#include <cmath>
#include <stdexcept>

CalculatorEngine::CalculatorEngine()
    : m_display("0"), m_expression(""), m_result(0.0),
    m_newNumber(true), m_hasResult(false),
    m_angleMode(AngleMode::Degrees),
    m_pendingFn(""), m_inFnArg(false)
{}

void CalculatorEngine::setAngleMode(AngleMode mode) { m_angleMode = mode; }
AngleMode CalculatorEngine::angleMode() const { return m_angleMode; }

double CalculatorEngine::toRad(double deg) const {
    return (m_angleMode == AngleMode::Degrees) ? deg * M_PI / 180.0 : deg;
}
double CalculatorEngine::fromRad(double rad) const {
    return (m_angleMode == AngleMode::Degrees) ? rad * 180.0 / M_PI : rad;
}

QString CalculatorEngine::displayValue() const { return m_display; }

QString CalculatorEngine::expressionText() const {
    // Пока вводим аргумент — показываем "sin(42" в строке выражения
    if (m_inFnArg && !m_pendingFn.isEmpty()) {
        return m_pendingFn + "(" + (m_display == "0" ? "" : m_display);
    }
    return m_expression;
}

void CalculatorEngine::inputDigit(int digit) {
    if (m_hasResult && !m_inFnArg) { m_expression = ""; m_hasResult = false; }
    if (m_newNumber) {
        m_display = QString::number(digit);
        m_newNumber = false;
    } else {
        if (m_display == "0") m_display = QString::number(digit);
        else m_display += QString::number(digit);
    }
}

void CalculatorEngine::inputDot() {
    if (m_hasResult) { m_display = "0"; m_hasResult = false; m_expression = ""; }
    if (m_newNumber) { m_display = "0"; m_newNumber = false; }
    if (!m_display.contains('.')) m_display += '.';
}

void CalculatorEngine::inputOperator(char op) {
    m_hasResult = false;
    if (!m_newNumber) {
        m_expression += m_display;
        m_newNumber = true;
    }
    // заменяем последний оператор если нажали два подряд
    if (!m_expression.isEmpty()) {
        QChar last = m_expression.back();
        if (last == '+' || last == '-' || last == '*' || last == '/') {
            m_expression.chop(1);
        }
    }
    m_expression += op;
}

void CalculatorEngine::inputFunction(const QString& fn) {
    // Функции pow2, pow3, inv применяются мгновенно к текущему числу
    if (fn == "pow2" || fn == "pow3" || fn == "inv") {
        double val = m_display.toDouble();
        double res = applyFunction(fn, val);
        m_expression = fn == "pow2" ? m_display + "²"
                       : fn == "pow3" ? m_display + "³"
                                      : "1/(" + m_display + ")";
        m_expression += " =";
        m_display = QString::number(res, 'g', 10);
        m_newNumber = true;
        m_hasResult = true;
        m_inFnArg = false;
        m_pendingFn = "";
        return;
    }

    // Все остальные функции — переходим в режим ввода аргумента
    m_hasResult = false;
    m_pendingFn = fn;
    m_inFnArg = true;

    // Показываем "sin(" в строке выражения, дисплей сбрасываем для ввода аргумента
    m_expression = fn + "(";
    m_display = "0";
    m_newNumber = true;
}

void CalculatorEngine::inputConstant(const QString& c) {
    m_hasResult = false;
    if (c == "pi") {
        m_display = QString::number(M_PI, 'g', 10);
        m_expression += "π";
    } else if (c == "e") {
        m_display = QString::number(M_E, 'g', 10);
        m_expression += "e";
    }
    m_newNumber = true;
}

void CalculatorEngine::inputSign() {
    if (m_display != "0") {
        if (m_display.startsWith('-')) m_display.remove(0, 1);
        else m_display.prepend('-');
    }
}

void CalculatorEngine::inputPercent() {
    double val = m_display.toDouble() / 100.0;
    m_display = QString::number(val, 'g', 10);
}

void CalculatorEngine::openParen() {
    m_expression += "(";
    m_newNumber = true;
    m_hasResult = false;
}

void CalculatorEngine::closeParen() {
    if (!m_newNumber) {
        m_expression += m_display;
        m_newNumber = true;
    }
    m_expression += ")";
}

void CalculatorEngine::calculate() {
    // Если ждём аргумент функции — вычисляем fn(display)
    if (m_inFnArg && !m_pendingFn.isEmpty()) {
        double arg = m_display.toDouble();
        double res = applyFunction(m_pendingFn, arg);
        m_expression = m_pendingFn + "(" + m_display + ") =";
        if (std::isnan(res)) {
            m_display = "Ошибка";
        } else {
            m_display = QString::number(res, 'g', 10);
        }
        m_result = res;
        m_pendingFn = "";
        m_inFnArg = false;
        m_newNumber = true;
        m_hasResult = true;
        return;
    }

    if (!m_newNumber) m_expression += m_display;

    // Найти оператор на верхнем уровне справа
    QString expr = m_expression;
    int depth = 0;
    int opPos = -1;
    char opChar = 0;
    for (int i = expr.size() - 1; i >= 0; --i) {
        QChar c = expr[i];
        if (c == ')') depth++;
        else if (c == '(') depth--;
        else if (depth == 0 && (c == '+' || c == '-' || c == '*' || c == '/')) {
            if (i > 0) { opPos = i; opChar = c.toLatin1(); break; }
        }
    }

    double result = 0.0;
    if (opPos > 0) {
        double lhs = expr.left(opPos).toDouble();
        double rhs = expr.mid(opPos + 1).toDouble();
        switch (opChar) {
        case '+': result = lhs + rhs; break;
        case '-': result = lhs - rhs; break;
        case '*': result = lhs * rhs; break;
        case '/':
            if (std::abs(rhs) < 1e-15) {
                m_display = "Ошибка: деление на 0";
                m_expression = "";
                m_newNumber = true;
                return;
            }
            result = lhs / rhs; break;
        }
    } else {
        result = expr.toDouble();
    }

    m_expression += " =";
    m_display = QString::number(result, 'g', 10);
    m_result = result;
    m_newNumber = true;
    m_hasResult = true;
}

void CalculatorEngine::clear() {
    m_display = "0";
    m_expression = "";
    m_result = 0.0;
    m_newNumber = true;
    m_hasResult = false;
    m_pendingFn = "";
    m_inFnArg = false;
}

void CalculatorEngine::backspace() {
    if (m_hasResult) { clear(); return; }
    if (m_inFnArg && m_display == "0") {
        // Отмена функции — выходим из режима
        clear();
        return;
    }
    if (m_display.size() <= 1 || (m_display.size() == 2 && m_display.startsWith('-')))
        m_display = "0";
    else
        m_display.chop(1);
}

double CalculatorEngine::applyFunction(const QString& fn, double arg) {
    if (fn == "sin")  return sin(toRad(arg));
    if (fn == "cos")  return cos(toRad(arg));
    if (fn == "tan")  return tan(toRad(arg));
    if (fn == "cot")  return 1.0 / tan(toRad(arg));
    if (fn == "asin") return fromRad(asin(arg));
    if (fn == "acos") return fromRad(acos(arg));
    if (fn == "atan") return fromRad(atan(arg));
    if (fn == "sinh") return sinh(arg);
    if (fn == "cosh") return cosh(arg);
    if (fn == "tanh") return tanh(arg);
    if (fn == "log")  return (arg > 0) ? log10(arg) : std::numeric_limits<double>::quiet_NaN();
    if (fn == "ln")   return (arg > 0) ? log(arg)   : std::numeric_limits<double>::quiet_NaN();
    if (fn == "log2") return (arg > 0) ? log2(arg)  : std::numeric_limits<double>::quiet_NaN();
    if (fn == "sqrt") return (arg >= 0) ? sqrt(arg) : std::numeric_limits<double>::quiet_NaN();
    if (fn == "cbrt") return cbrt(arg);
    if (fn == "pow2") return arg * arg;
    if (fn == "pow3") return arg * arg * arg;
    if (fn == "inv")  return (std::abs(arg) > 1e-15) ? 1.0 / arg : std::numeric_limits<double>::quiet_NaN();
    if (fn == "abs")  return std::abs(arg);
    if (fn == "exp")  return exp(arg);
    if (fn == "floor") return floor(arg);
    if (fn == "ceil") return ceil(arg);
    return arg;
}