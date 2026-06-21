#include "mainwindow.h"
#include "fractionwidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QTabWidget>
#include <QTabBar>
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QKeyEvent>
#include <QRadioButton>
#include <QButtonGroup>
#include <QGroupBox>
#include <QFont>
#include <QFontDatabase>
#include <QScreen>
#include <QGuiApplication>
#include <QSizePolicy>

// ── утилита: физическая ширина экрана в px ────────────────────────────────
static int screenW() {
    auto* s = QGuiApplication::primaryScreen();
    return s ? s->availableSize().width() : 400;
}
static int screenH() {
    auto* s = QGuiApplication::primaryScreen();
    return s ? s->availableSize().height() : 800;
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), m_exprLabel(nullptr), m_displayLabel(nullptr)
{
    setWindowTitle("Инженерный калькулятор");
    // Убираем фиксированный размер — растягиваемся на весь экран
    setupUi();
    applyStyle();
    updateDisplay();
    showMaximized();   // полноэкранный режим на телефоне
}

void MainWindow::applyStyle() {
    // Масштабируем шрифты относительно ширины экрана
    int w = screenW();
    int baseFontPx  = qMax(11, w / 38);   // ~11–16px
    int dispFontPx  = qMax(28, w / 12);   // ~32–40px
    int exprFontPx  = qMax(11, w / 32);   // ~13–15px
    int tabFontPx   = qMax(11, w / 36);

    setStyleSheet(QString(R"(
        QMainWindow, QWidget#central {
            background-color: #1a1a2e;
        }
        QLabel#exprLabel {
            color: #6b7db3;
            font-size: %1px;
            background: transparent;
            padding: 0 8px;
        }
        QLabel#displayLabel {
            color: #e8eaf6;
            font-size: %2px;
            font-weight: bold;
            background: transparent;
            padding: 0 8px;
        }
        QWidget#displayBox {
            background-color: #16213e;
            border-radius: 16px;
            margin: 4px;
        }
        QTabWidget::pane {
            border: none;
            background: transparent;
        }
        QTabBar::tab {
            background: #16213e;
            color: #6b7db3;
            padding: 6px 10px;
            border-radius: 8px;
            margin: 2px;
            font-size: %3px;
        }
        QTabBar::tab:selected {
            background: #0f3460;
            color: #e8eaf6;
        }
        QTabBar::scroller { width: 0px; }
        QTabBar QToolButton {
            width: 0px; height: 0px;
            border: none; background: transparent;
        }
        QRadioButton {
            color: #6b7db3;
            font-size: %4px;
        }
        QRadioButton:checked { color: #4fc3f7; }
    )")
                      .arg(exprFontPx).arg(dispFontPx).arg(tabFontPx).arg(baseFontPx));
}

QPushButton* MainWindow::makeBtn(const QString& text, const QString& cls) {
    QPushButton* btn = new QPushButton(text);
    // Минимальная высота — пропорция экрана (удобно тыкать пальцем)
    int minH = qMax(40, screenH() / 16);
    btn->setMinimumHeight(minH);
    btn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    btn->setCursor(Qt::PointingHandCursor);

    int fs = qMax(12, screenW() / 34);   // масштабируемый шрифт

    if (cls == "digit") {
        btn->setStyleSheet(QString(R"(
            QPushButton {
                background-color: #16213e; color: #e8eaf6;
                border: none; border-radius: 10px;
                font-size: %1px; font-weight: 500;
            }
            QPushButton:pressed { background-color: #0f3460; }
        )").arg(fs));
    } else if (cls == "op") {
        btn->setStyleSheet(QString(R"(
            QPushButton {
                background-color: #0f3460; color: #4fc3f7;
                border: none; border-radius: 10px;
                font-size: %1px; font-weight: bold;
            }
            QPushButton:pressed { background-color: #0a2540; }
        )").arg(fs));
    } else if (cls == "eq") {
        btn->setStyleSheet(QString(R"(
            QPushButton {
                background-color: #e94560; color: #ffffff;
                border: none; border-radius: 10px;
                font-size: %1px; font-weight: bold;
            }
            QPushButton:pressed { background-color: #c0303e; }
        )").arg(int(fs * 1.1)));
    } else if (cls == "fn") {
        int ffs = qMax(10, screenW() / 42);
        btn->setStyleSheet(QString(R"(
            QPushButton {
                background-color: #0d2137; color: #80cbc4;
                border: none; border-radius: 8px;
                font-size: %1px;
            }
            QPushButton:pressed { background-color: #091929; }
        )").arg(ffs));
    } else if (cls == "util") {
        btn->setStyleSheet(QString(R"(
            QPushButton {
                background-color: #0d2137; color: #ef9a9a;
                border: none; border-radius: 10px;
                font-size: %1px;
            }
            QPushButton:pressed { background-color: #091929; }
        )").arg(fs));
    }

    return btn;
}

void MainWindow::setupUi() {
    QWidget* central = new QWidget(this);
    central->setObjectName("central");
    setCentralWidget(central);

    QVBoxLayout* root = new QVBoxLayout(central);
    root->setContentsMargins(6, 6, 6, 6);
    root->setSpacing(4);

    // --- Дисплей ---
    QWidget* displayBox = new QWidget();
    displayBox->setObjectName("displayBox");
    displayBox->setMinimumHeight(qMax(70, screenH() / 11));
    displayBox->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    QVBoxLayout* dispLayout = new QVBoxLayout(displayBox);
    dispLayout->setContentsMargins(12, 8, 12, 8);
    dispLayout->setSpacing(2);

    m_exprLabel = new QLabel("");
    m_exprLabel->setObjectName("exprLabel");
    m_exprLabel->setAlignment(Qt::AlignRight);

    m_displayLabel = new QLabel("0");
    m_displayLabel->setObjectName("displayLabel");
    m_displayLabel->setAlignment(Qt::AlignRight);

    dispLayout->addWidget(m_exprLabel);
    dispLayout->addWidget(m_displayLabel);
    root->addWidget(displayBox);

    // --- Режим углов (компактная строка) ---
    QHBoxLayout* angleRow = new QHBoxLayout();
    angleRow->setContentsMargins(4, 0, 4, 0);
    QLabel* angleLabel = new QLabel("Углы:");
    int afs = qMax(11, screenW() / 36);
    angleLabel->setStyleSheet(QString("color:#6b7db3; font-size:%1px;").arg(afs));
    QRadioButton* radDeg = new QRadioButton("Градусы °");
    QRadioButton* radRad = new QRadioButton("Радианы");
    radDeg->setChecked(true);
    angleRow->addWidget(angleLabel);
    angleRow->addWidget(radDeg);
    angleRow->addWidget(radRad);
    angleRow->addStretch();
    root->addLayout(angleRow);

    connect(radDeg, &QRadioButton::toggled, this, &MainWindow::onAngleModeToggled);

    // --- Вкладки ---
    m_tabs = new QTabWidget();
    m_tabs->setUsesScrollButtons(true);
    QTabWidget* tabs = m_tabs;
    // Вкладки занимают всё оставшееся пространство
    tabs->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    root->addWidget(tabs, 1);   // stretch=1 — тянется

    // ── вспомогалки для повторяющихся рядов ──────────────────────────────
    auto addDigitBlock = [&](QGridLayout* g, int startRow,
                             std::function<void(int)> onDigit,
                             std::function<void(char)> onOp,
                             std::function<void()> onDot,
                             std::function<void()> onEq)
    {
        int digs[3][3] = {{7,8,9},{4,5,6},{1,2,3}};
        char ops[3]    = {'*','-','+'};
        QString opLbls[3] = {"×","−","+"};
        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 3; c++) {
                int d = digs[r][c];
                QPushButton* b = makeBtn(QString::number(d), "digit");
                connect(b, &QPushButton::clicked, this, [=]{ onDigit(d); });
                g->addWidget(b, startRow+r, c);
            }
            char op = ops[r];
            QPushButton* bOp = makeBtn(opLbls[r], "op");
            connect(bOp, &QPushButton::clicked, this, [=]{ onOp(op); });
            g->addWidget(bOp, startRow+r, 3);
        }
        QPushButton* b0 = makeBtn("0","digit");
        connect(b0, &QPushButton::clicked, this, [=]{ onDigit(0); });
        g->addWidget(b0, startRow+3, 0, 1, 2);
        QPushButton* bDt = makeBtn(".","digit");
        connect(bDt, &QPushButton::clicked, this, [=]{ onDot(); });
        g->addWidget(bDt, startRow+3, 2);
        QPushButton* bEq = makeBtn("=","eq");
        connect(bEq, &QPushButton::clicked, this, [=]{ onEq(); });
        g->addWidget(bEq, startRow+3, 3);
    };

    // ═══════════════════════════════════════════════════════════════════════
    // Вкладка 1: Основной
    // ═══════════════════════════════════════════════════════════════════════
    {
        QWidget* tab = new QWidget();
        QGridLayout* g = new QGridLayout(tab);
        g->setSpacing(5);
        g->setContentsMargins(4,4,4,4);

        // Ряд 0: sin cos tan log ln
        struct FnBtn { QString label; QString fn; };
        FnBtn r0[] = {{"sin","sin"},{"cos","cos"},{"tan","tan"},{"log","log"},{"ln","ln"}};
        for (int i = 0; i < 5; i++) {
            QPushButton* b = makeBtn(r0[i].label,"fn");
            QString fn = r0[i].fn;
            connect(b,&QPushButton::clicked,this,[this,fn]{ onFunction(fn); });
            g->addWidget(b, 0, i);
        }

        // Ряд 1: √ x² xʸ π e
        struct FnBtn2 { QString lbl; std::function<void()> cb; };
        FnBtn2 r1[] = {
                       {"√",  [this]{ onFunction("sqrt"); }},
                       {"x²", [this]{ onFunction("pow2"); }},
                       {"xʸ", [this]{ onOperator('^');    }},
                       {"π",  [this]{ onConstant("pi");   }},
                       {"e",  [this]{ onConstant("e");    }},
                       };
        for (int i = 0; i < 5; i++) {
            QPushButton* b = makeBtn(r1[i].lbl,"fn");
            auto cb = r1[i].cb;
            connect(b,&QPushButton::clicked,this,[cb]{ cb(); });
            g->addWidget(b, 1, i);
        }

        // Ряд 2: AC ⌫ % +/-  ÷  (5 колонок)
        auto mkU = [&](const QString& lbl, auto slot) {
            QPushButton* b = makeBtn(lbl,"util");
            connect(b,&QPushButton::clicked,this,slot);
            return b;
        };
        g->addWidget(mkU("AC",  [this]{ onClear();     }), 2, 0);
        g->addWidget(mkU("⌫",   [this]{ onBackspace(); }), 2, 1);
        g->addWidget(mkU("%",   [this]{ onPercent();   }), 2, 2);
        g->addWidget(mkU("+/-", [this]{ onSign();      }), 2, 3);
        QPushButton* bDiv = makeBtn("÷","op");
        connect(bDiv,&QPushButton::clicked,this,[this]{ onOperator('/'); });
        g->addWidget(bDiv, 2, 4);

        // Скобки в 5-й колонке
        QPushButton* bOP = makeBtn("(","util");
        connect(bOP,&QPushButton::clicked,this,[this]{ onOperator('('); });
        g->addWidget(bOP, 3, 4);
        QPushButton* bCP = makeBtn(")","util");
        connect(bCP,&QPushButton::clicked,this,[this]{ onOperator(')'); });
        g->addWidget(bCP, 4, 4);

        // Цифры 7–0, операторы × − +, точка, = (колонки 0–3)
        int digs[3][3]={{7,8,9},{4,5,6},{1,2,3}};
        char ops2[3]={'*','-','+'};
        QString opL[3]={"×","−","+"};
        for (int r=0; r<3; r++){
            for (int c=0; c<3; c++){
                int d=digs[r][c];
                QPushButton* b=makeBtn(QString::number(d),"digit");
                connect(b,&QPushButton::clicked,this,[this,d]{ onDigit(d); });
                g->addWidget(b, 3+r, c);
            }
            char op=ops2[r];
            QPushButton* bOp=makeBtn(opL[r],"op");
            connect(bOp,&QPushButton::clicked,this,[this,op]{ onOperator(op); });
            g->addWidget(bOp, 3+r, 3);
        }
        QPushButton* b0=makeBtn("0","digit");
        connect(b0,&QPushButton::clicked,this,[this]{ onDigit(0); });
        g->addWidget(b0, 6, 0, 1, 2);
        QPushButton* bDt=makeBtn(".","digit");
        connect(bDt,&QPushButton::clicked,this,&MainWindow::onDot);
        g->addWidget(bDt, 6, 2);
        QPushButton* bEq=makeBtn("=","eq");
        connect(bEq,&QPushButton::clicked,this,&MainWindow::onEquals);
        g->addWidget(bEq, 6, 3, 1, 2);

        // Все строки растягиваются равномерно
        for (int r=0; r<=6; r++) g->setRowStretch(r, 1);
        for (int c=0; c<=4; c++) g->setColumnStretch(c, 1);

        tabs->addTab(tab, "Основной");
    }

    // ═══════════════════════════════════════════════════════════════════════
    // Вкладка 2: Тригонометрия
    // ═══════════════════════════════════════════════════════════════════════
    {
        QWidget* tab = new QWidget();
        QGridLayout* g = new QGridLayout(tab);
        g->setSpacing(5); g->setContentsMargins(4,4,4,4);

        struct TFn { QString label; QString fn; };
        TFn trigFns[] = {
            {"sin","sin"},{"cos","cos"},{"tan","tan"},{"cot","cot"},
            {"arcsin","asin"},{"arccos","acos"},{"arctan","atan"},{"sinh","sinh"},
            {"cosh","cosh"},{"tanh","tanh"},{"π","pi"},{"e","e"}
        };
        for (int i = 0; i < 12; i++) {
            QPushButton* b = makeBtn(trigFns[i].label,"fn");
            QString fn = trigFns[i].fn;
            if (fn=="pi"||fn=="e")
                connect(b,&QPushButton::clicked,this,[this,fn]{ onConstant(fn); });
            else
                connect(b,&QPushButton::clicked,this,[this,fn]{ onFunction(fn); });
            g->addWidget(b, i/4, i%4);
        }

        auto mkU=[&](const QString& lbl, auto slot){
            QPushButton* b=makeBtn(lbl,"util");
            connect(b,&QPushButton::clicked,this,slot);
            return b;
        };
        g->addWidget(mkU("AC", [this]{onClear();}),    3,0);
        g->addWidget(mkU("⌫",  [this]{onBackspace();}),3,1);
        g->addWidget(mkU("%",  [this]{onPercent();}),  3,2);
        QPushButton* dv=makeBtn("÷","op");
        connect(dv,&QPushButton::clicked,this,[this]{onOperator('/');});
        g->addWidget(dv,3,3);

        addDigitBlock(g, 4,
                      [this](int d){onDigit(d);},
                      [this](char op){onOperator(op);},
                      [this](){onDot();},
                      [this](){onEquals();}
                      );
        for (int r=0;r<=7;r++) g->setRowStretch(r,1);
        for (int c=0;c<=3;c++) g->setColumnStretch(c,1);

        tabs->addTab(tab,"Тригонометрия");
    }

    // ═══════════════════════════════════════════════════════════════════════
    // Вкладка 3: Дополнительно
    // ═══════════════════════════════════════════════════════════════════════
    {
        QWidget* tab = new QWidget();
        QGridLayout* g = new QGridLayout(tab);
        g->setSpacing(5); g->setContentsMargins(4,4,4,4);

        struct EFn { QString label; QString fn; };
        EFn extraFns[] = {
            {"log₁₀","log"},{"ln","ln"},{"log₂","log2"},{"eˣ","exp"},
            {"√x","sqrt"},{"∛x","cbrt"},{"x²","pow2"},{"x³","pow3"},
            {"1/x","inv"},{"|x|","abs"},{"⌊x⌋","floor"},{"⌈x⌉","ceil"}
        };
        for (int i=0; i<12; i++){
            QPushButton* b=makeBtn(extraFns[i].label,"fn");
            QString fn=extraFns[i].fn;
            connect(b,&QPushButton::clicked,this,[this,fn]{onFunction(fn);});
            g->addWidget(b,i/4,i%4);
        }

        auto mkU=[&](const QString& lbl, auto slot){
            QPushButton* b=makeBtn(lbl,"util");
            connect(b,&QPushButton::clicked,this,slot);
            return b;
        };
        g->addWidget(mkU("AC",[this]{onClear();}),    3,0);
        g->addWidget(mkU("⌫", [this]{onBackspace();}),3,1);
        g->addWidget(mkU("%", [this]{onPercent();}),  3,2);
        QPushButton* dv=makeBtn("÷","op");
        connect(dv,&QPushButton::clicked,this,[this]{onOperator('/');});
        g->addWidget(dv,3,3);

        addDigitBlock(g,4,
                      [this](int d){onDigit(d);},
                      [this](char op){onOperator(op);},
                      [this](){onDot();},
                      [this](){onEquals();}
                      );
        for (int r=0;r<=7;r++) g->setRowStretch(r,1);
        for (int c=0;c<=3;c++) g->setColumnStretch(c,1);

        tabs->addTab(tab,"Дополнительно");
    }

    // ═══════════════════════════════════════════════════════════════════════
    // Вкладка 4: Дробь
    // ═══════════════════════════════════════════════════════════════════════
    setupFractionTab(tabs);
}

// ---------------------------------------------------------------------------
void MainWindow::setupFractionTab(QTabWidget* tabs) {
    QWidget* tabFrac = new QWidget();
    QVBoxLayout* vFrac = new QVBoxLayout(tabFrac);
    vFrac->setContentsMargins(5, 3, 5, 3);
    vFrac->setSpacing(3);

    // Блок результата
    QWidget* resBox = new QWidget();
    resBox->setObjectName("fracResBox");
    resBox->setStyleSheet("QWidget#fracResBox{background:#16213e;border-radius:10px;}");
    resBox->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    resBox->setFixedHeight(qMax(44, screenH()/17));
    QVBoxLayout* rL = new QVBoxLayout(resBox);
    rL->setContentsMargins(8,2,8,2); rL->setSpacing(0);

    m_fracExprLabel = new QLabel("");
    m_fracExprLabel->setAlignment(Qt::AlignRight);
    m_fracExprLabel->setStyleSheet("color:#6b7db3;font-size:11px;background:transparent;");

    m_fracResultLabel = new QLabel("—");
    m_fracResultLabel->setAlignment(Qt::AlignRight);
    m_fracResultLabel->setStyleSheet("color:#e8eaf6;font-size:20px;font-weight:bold;background:transparent;");

    rL->addWidget(m_fracExprLabel);
    rL->addWidget(m_fracResultLabel);
    vFrac->addWidget(resBox);

    // Виджет дроби
    m_fracWidget = new FractionWidget();
    m_fracWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    m_fracWidget->setFixedHeight(qMax(90, screenH()/9));
    vFrac->addWidget(m_fracWidget);

    connect(m_fracWidget,&FractionWidget::switchField,   this,&MainWindow::onFracSwitch);
    connect(m_fracWidget,&FractionWidget::evaluateRequested,this,&MainWindow::onFracEvaluate);

    // Кнопки функций
    QGridLayout* gFn = new QGridLayout();
    gFn->setSpacing(4); gFn->setContentsMargins(0,0,0,0);

    struct FFn{QString label,fn;};
    FFn fracFns[]={
        {"sin","sin"},{"cos","cos"},{"tan","tan"},{"ln","ln"},
        {"√x","sqrt"},{"x²","pow2"},{"1/x","inv"},{"log","log"},
        {"π","pi"},{"e","e"},{"(","("},{")",")"}
    };
    for (int i=0;i<12;i++){
        QPushButton* b=makeBtn(fracFns[i].label,"fn");
        b->setMinimumHeight(qMax(30,screenH()/25));
        QString fn=fracFns[i].fn;
        if (fn=="pi"||fn=="e")
            connect(b,&QPushButton::clicked,this,[this,fn]{
                m_fracWidget->appendToActive(fn=="pi"?"π":"e");});
        else if (fn=="("||fn==")")
            connect(b,&QPushButton::clicked,this,[this,fn]{
                m_fracWidget->appendToActive(fn);});
        else
            connect(b,&QPushButton::clicked,this,[this,fn]{onFracFunction(fn);});
        gFn->addWidget(b, i/4, i%4);
        gFn->setColumnStretch(i%4,1);
    }
    for (int r=0;r<3;r++) gFn->setRowStretch(r,1);
    vFrac->addLayout(gFn);

    // Цифровая клавиатура
    QGridLayout* gNum = new QGridLayout();
    gNum->setSpacing(4); gNum->setContentsMargins(0,0,0,0);

    int btnH = qMax(36, screenH()/20);
    auto mkU=[&](const QString& lbl, auto slot){
        QPushButton* b=makeBtn(lbl,"util");
        b->setMinimumHeight(btnH);
        connect(b,&QPushButton::clicked,this,slot);
        return b;
    };
    gNum->addWidget(mkU("AC",  [this]{onFracClear();}),    0,0);
    gNum->addWidget(mkU("⌫",   [this]{onFracBackspace();}),0,1);
    gNum->addWidget(mkU("+/-", [this]{onFracSign();}),     0,2);
    QPushButton* bSw=makeBtn("↕ знам.","op");
    bSw->setMinimumHeight(btnH);
    connect(bSw,&QPushButton::clicked,this,&MainWindow::onFracSwitch);
    gNum->addWidget(bSw,0,3);

    int digs[3][3]={{7,8,9},{4,5,6},{1,2,3}};
    struct OpR{char c;QString l;};
    OpR ops[3]={{'*',"×"},{'-',"−"},{'+',"+"}} ;
    for (int r=0;r<3;r++){
        for (int c=0;c<3;c++){
            int d=digs[r][c];
            QPushButton* b=makeBtn(QString::number(d),"digit");
            b->setMinimumHeight(btnH);
            connect(b,&QPushButton::clicked,this,[this,d]{onFracDigit(d);});
            gNum->addWidget(b,1+r,c);
        }
        char op=ops[r].c;
        QPushButton* bOp=makeBtn(ops[r].l,"op");
        bOp->setMinimumHeight(btnH);
        connect(bOp,&QPushButton::clicked,this,[this,op]{onFracOperator(QString(op));});
        gNum->addWidget(bOp,1+r,3);
    }
    QPushButton* b0=makeBtn("0","digit"); b0->setMinimumHeight(btnH);
    connect(b0,&QPushButton::clicked,this,[this]{onFracDigit(0);});
    gNum->addWidget(b0,4,0,1,2);
    QPushButton* bDt=makeBtn(".","digit"); bDt->setMinimumHeight(btnH);
    connect(bDt,&QPushButton::clicked,this,&MainWindow::onFracDot);
    gNum->addWidget(bDt,4,2);
    QPushButton* bEq=makeBtn("=","eq"); bEq->setMinimumHeight(btnH);
    connect(bEq,&QPushButton::clicked,this,&MainWindow::onFracEvaluate);
    gNum->addWidget(bEq,4,3);

    for (int r=0;r<=4;r++) gNum->setRowStretch(r,1);
    for (int c=0;c<=3;c++) gNum->setColumnStretch(c,1);

    vFrac->addLayout(gNum, 1);

    m_fracTabIndex = tabs->addTab(tabFrac,"Дробь");
}

// ---------------------------------------------------------------------------
void MainWindow::updateDisplay() {
    m_displayLabel->setText(m_engine.displayValue());
    m_exprLabel->setText(m_engine.expressionText());
}

void MainWindow::onDigit(int d)          { m_engine.inputDigit(d);     updateDisplay(); }
void MainWindow::onDot()                 { m_engine.inputDot();        updateDisplay(); }
void MainWindow::onOperator(char op)     { m_engine.inputOperator(op); updateDisplay(); }
void MainWindow::onFunction(const QString& fn) { m_engine.inputFunction(fn); updateDisplay(); }
void MainWindow::onConstant(const QString& c)  { m_engine.inputConstant(c);  updateDisplay(); }
void MainWindow::onEquals()              { m_engine.calculate();       updateDisplay(); }
void MainWindow::onClear()               { m_engine.clear();           updateDisplay(); }
void MainWindow::onBackspace()           { m_engine.backspace();       updateDisplay(); }
void MainWindow::onSign()                { m_engine.inputSign();       updateDisplay(); }
void MainWindow::onPercent()             { m_engine.inputPercent();    updateDisplay(); }

void MainWindow::onAngleModeToggled(bool deg) {
    m_engine.setAngleMode(deg ? AngleMode::Degrees : AngleMode::Radians);
}

void MainWindow::keyPressEvent(QKeyEvent *event) {
    switch (event->key()) {
    case Qt::Key_0: onDigit(0); break;
    case Qt::Key_1: onDigit(1); break;
    case Qt::Key_2: onDigit(2); break;
    case Qt::Key_3: onDigit(3); break;
    case Qt::Key_4: onDigit(4); break;
    case Qt::Key_5: onDigit(5); break;
    case Qt::Key_6: onDigit(6); break;
    case Qt::Key_7: onDigit(7); break;
    case Qt::Key_8: onDigit(8); break;
    case Qt::Key_9: onDigit(9); break;
    case Qt::Key_Plus:     onOperator('+'); break;
    case Qt::Key_Minus:    onOperator('-'); break;
    case Qt::Key_Asterisk: onOperator('*'); break;
    case Qt::Key_Slash:    onOperator('/'); break;
    case Qt::Key_Period:
    case Qt::Key_Comma:    onDot(); break;
    case Qt::Key_Return:
    case Qt::Key_Enter:    onEquals(); break;
    case Qt::Key_Backspace: onBackspace(); break;
    case Qt::Key_Escape:   onClear(); break;
    default: QMainWindow::keyPressEvent(event);
    }
}

// ── Слоты вкладки «Дробь» ───────────────────────────────────────────────
void MainWindow::onFracDigit(int d)   { m_fracWidget->appendToActive(QString::number(d)); }
void MainWindow::onFracDot()          { m_fracWidget->appendToActive("."); }
void MainWindow::onFracSign()         { m_fracWidget->appendToActive("-"); }
void MainWindow::onFracOperator(const QString& op) { m_fracWidget->appendToActive(op); }
void MainWindow::onFracFunction(const QString& fn) { m_fracWidget->appendToActive(fn+"("); }
void MainWindow::onFracClear()        { m_fracWidget->clearAll(); m_fracResultLabel->setText("—"); m_fracExprLabel->setText(""); }
void MainWindow::onFracBackspace()    { m_fracWidget->backspaceActive(); }
void MainWindow::onFracSwitch()       {
    if (m_fracWidget->isNumeratorActive()) m_fracWidget->focusDenominator();
    else m_fracWidget->focusNumerator();
}

static double evalSimple(const QString& raw, AngleMode mode);  // объявление

void MainWindow::onFracEvaluate() {
    QString numStr = m_fracWidget->numeratorText();
    QString denStr = m_fracWidget->denominatorText();
    AngleMode mode = m_engine.angleMode();
    double num = evalSimple(numStr, mode);
    double den = evalSimple(denStr, mode);
    m_fracExprLabel->setText("("+numStr+") / ("+denStr+") =");
    if (std::isnan(num)||std::isnan(den)) { m_fracResultLabel->setText("Ошибка"); return; }
    if (std::abs(den)<1e-15)              { m_fracResultLabel->setText("Деление на 0"); return; }
    double result = num/den;
    m_fracResultLabel->setText(QString::number(result,'g',10));
    m_engine.clear();
    QString res=QString::number(result,'g',15);
    bool first=true;
    for (QChar ch:res){
        if (ch.isDigit())      m_engine.inputDigit(ch.digitValue());
        else if (ch=='.')      m_engine.inputDot();
        else if (ch=='-'&&first) m_engine.inputSign();
        first=false;
    }
    updateDisplay();
}

// ── evalSimple (парсер выражений для дроби) ─────────────────────────────
static double evalSimple(const QString& raw, AngleMode mode) {
    QString expr = raw;
    expr.replace("π", QString::number(M_PI,'g',15));
    expr.replace("e",  QString::number(M_E, 'g',15));

    QStringList fns={"sin","cos","tan","cot","asin","acos","atan",
                       "sinh","cosh","tanh","log","ln","log2","sqrt",
                       "cbrt","pow2","pow3","inv","abs","exp","floor","ceil"};
    bool changed=true; int guard=0;
    while (changed&&guard++<20){
        changed=false;
        for (const QString& fn:fns){
            int pos=expr.indexOf(fn+"(");
            if (pos<0) continue;
            int open=pos+fn.size(), depth=1, i=open+1;
            while (i<expr.size()&&depth>0){
                if (expr[i]=='(') depth++;
                else if (expr[i]==')') depth--;
                i++;
            }
            QString inner=expr.mid(open+1,i-open-2);
            double arg=inner.toDouble();
            CalculatorEngine tmp; tmp.setAngleMode(mode);
            tmp.inputFunction(fn);
            QString aStr=QString::number(arg,'g',15);
            bool isFirst=true;
            for (QChar ch:aStr){
                if (ch.isDigit()) tmp.inputDigit(ch.digitValue());
                else if (ch=='.') tmp.inputDot();
                else if (ch=='-'&&isFirst) tmp.inputSign();
                isFirst=false;
            }
            tmp.calculate();
            expr.replace(pos,i-pos,tmp.displayValue());
            changed=true; break;
        }
    }
    bool ok=false;
    double direct=expr.toDouble(&ok);
    if (ok) return direct;

    int depth=0;
    for (int i=expr.size()-1;i>=0;--i){
        QChar c=expr[i];
        if (c==')') depth++;
        else if (c=='(') depth--;
        else if (depth==0&&i>0){
            if (c=='+'||(c=='-'&&expr[i-1]!='e')){
                double l=evalSimple(expr.left(i),mode);
                double r=evalSimple(expr.mid(i+1),mode);
                return c=='+'?l+r:l-r;
            }
        }
    }
    depth=0;
    for (int i=expr.size()-1;i>=0;--i){
        QChar c=expr[i];
        if (c==')') depth++;
        else if (c=='(') depth--;
        else if (depth==0&&i>0&&(c=='*'||c=='/')){
            double l=evalSimple(expr.left(i),mode);
            double r=evalSimple(expr.mid(i+1),mode);
            if (c=='/') return std::abs(r)<1e-15
                           ?std::numeric_limits<double>::quiet_NaN():l/r;
            return l*r;
        }
    }
    if (expr.startsWith('(')&&expr.endsWith(')'))
        return evalSimple(expr.mid(1,expr.size()-2),mode);
    return expr.toDouble();
}