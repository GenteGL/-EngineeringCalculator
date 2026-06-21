#pragma once
#include <QWidget>
#include <QLineEdit>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QKeyEvent>

class FractionWidget : public QWidget {
    Q_OBJECT
public:
    explicit FractionWidget(QWidget* parent = nullptr);

    void focusNumerator();
    void focusDenominator();
    bool isNumeratorActive() const { return m_numActive; }

    QString numeratorText()   const { return m_numerator->text(); }
    QString denominatorText() const { return m_denominator->text(); }

    void appendToActive(const QString& s);
    void backspaceActive();
    void clearActive();
    void clearAll();

    void setNumerator(const QString& s)   { m_numerator->setText(s); }
    void setDenominator(const QString& s) { m_denominator->setText(s); }

signals:
    void evaluateRequested();
    void switchField();

protected:
    bool eventFilter(QObject* obj, QEvent* ev) override;

private:
    void styleActive(QLineEdit* active, QLineEdit* inactive);

    QLineEdit* m_numerator;
    QLineEdit* m_denominator;
    QLabel* m_divLine;
    bool m_numActive = true;
};