#include "fractionwidget.h"
#include <QEvent>
#include <QKeyEvent>

static const QString STYLE_ACTIVE = R"(
    QLineEdit {
        background: #0d2137;
        color: #4fc3f7;
        font-size: 22px;
        font-weight: bold;
        border: none;
        border-radius: 8px;
        padding: 6px 10px;
        selection-background-color: #1a4a7a;
    }
)";

static const QString STYLE_INACTIVE = R"(
    QLineEdit {
        background: transparent;
        color: #b0bec5;
        font-size: 22px;
        font-weight: bold;
        border: none;
        padding: 6px 10px;
    }
)";

FractionWidget::FractionWidget(QWidget* parent) : QWidget(parent) {
    // Внешний контейнер — по центру
    QHBoxLayout* outer = new QHBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    outer->setAlignment(Qt::AlignCenter);

    // Внутренний вертикальный столбик: числитель / черта / знаменатель
    QWidget* col = new QWidget();
    col->setMinimumWidth(220);
    col->setMaximumWidth(360);
    QVBoxLayout* vbox = new QVBoxLayout(col);
    vbox->setContentsMargins(0, 0, 0, 0);
    vbox->setSpacing(0);

    m_numerator = new QLineEdit("0");
    m_numerator->setAlignment(Qt::AlignCenter);
    m_numerator->setMinimumHeight(34);
    m_numerator->setMaximumHeight(38);
    m_numerator->installEventFilter(this);

    m_divLine = new QLabel();
    m_divLine->setFixedHeight(2);
    m_divLine->setStyleSheet("background: #4fc3f7; border-radius: 1px;");

    m_denominator = new QLineEdit("0");
    m_denominator->setAlignment(Qt::AlignCenter);
    m_denominator->setMinimumHeight(34);
    m_denominator->setMaximumHeight(38);
    m_denominator->installEventFilter(this);

    vbox->addWidget(m_numerator);
    vbox->addSpacing(4);
    vbox->addWidget(m_divLine);
    vbox->addSpacing(4);
    vbox->addWidget(m_denominator);

    outer->addWidget(col);

    focusNumerator();
}

void FractionWidget::styleActive(QLineEdit* active, QLineEdit* inactive) {
    active->setStyleSheet(STYLE_ACTIVE);
    inactive->setStyleSheet(STYLE_INACTIVE);
    active->setFocus();
    active->selectAll();
}

void FractionWidget::focusNumerator() {
    m_numActive = true;
    styleActive(m_numerator, m_denominator);
    m_divLine->setStyleSheet("background: #4fc3f7; border-radius: 1px;");
}

void FractionWidget::focusDenominator() {
    m_numActive = false;
    styleActive(m_denominator, m_numerator);
    m_divLine->setStyleSheet("background: #e94560; border-radius: 1px;");
}

void FractionWidget::appendToActive(const QString& s) {
    QLineEdit* f = m_numActive ? m_numerator : m_denominator;
    if (f->text() == "0") f->setText(s);
    else f->setText(f->text() + s);
}

void FractionWidget::backspaceActive() {
    QLineEdit* f = m_numActive ? m_numerator : m_denominator;
    QString t = f->text();
    if (t.size() <= 1) f->setText("0");
    else f->setText(t.chopped(1));
}

void FractionWidget::clearActive() {
    QLineEdit* f = m_numActive ? m_numerator : m_denominator;
    f->setText("0");
}

void FractionWidget::clearAll() {
    m_numerator->setText("0");
    m_denominator->setText("0");
    focusNumerator();
}

// Перехватываем Tab и Enter внутри полей
bool FractionWidget::eventFilter(QObject* obj, QEvent* ev) {
    if (ev->type() == QEvent::KeyPress) {
        QKeyEvent* ke = static_cast<QKeyEvent*>(ev);
        if (ke->key() == Qt::Key_Tab || ke->key() == Qt::Key_Backtab) {
            emit switchField();
            return true;
        }
        if (ke->key() == Qt::Key_Return || ke->key() == Qt::Key_Enter) {
            emit evaluateRequested();
            return true;
        }
    }
    return QWidget::eventFilter(obj, ev);
}