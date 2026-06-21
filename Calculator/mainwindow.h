#pragma once
#include <QMainWindow>
#include <QPushButton>
#include <QLabel>
#include <QTabWidget>
#include "calculator_engine.h"
#include "fractionwidget.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

protected:
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void onDigit(int d);
    void onOperator(char op);
    void onFunction(const QString& fn);
    void onConstant(const QString& c);
    void onEquals();
    void onClear();
    void onBackspace();
    void onDot();
    void onSign();
    void onPercent();
    void onAngleModeToggled(bool deg);

    // Дробь
    void onFracDigit(int d);
    void onFracOperator(const QString& op);
    void onFracFunction(const QString& fn);
    void onFracDot();
    void onFracSign();
    void onFracClear();
    void onFracBackspace();
    void onFracSwitch();
    void onFracEvaluate();

private:
    void setupUi();
    void setupFractionTab(QTabWidget* tabs);
    void applyStyle();
    void updateDisplay();
    QPushButton* makeBtn(const QString& text, const QString& color = "");

    CalculatorEngine m_engine;
    QLabel*          m_exprLabel;
    QLabel*          m_displayLabel;
    FractionWidget*  m_fracWidget;
    QLabel*          m_fracResultLabel;
    QLabel*          m_fracExprLabel;
    QTabWidget*      m_tabs;
    int              m_fracTabIndex = -1;
};