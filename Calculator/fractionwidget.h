#pragma once
#include <QWidget>
#include <QLineEdit>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QKeyEvent>

// Виджет визуального ввода дроби: числитель / черта / знаменатель
class FractionWidget : public QWidget {
    Q_OBJECT
public:
    explicit FractionWidget(QWidget* parent = nullptr);

    // Переключение активного поля
    void focusNumerator();
    void focusDenominator();
    bool isNumeratorActive() const { return m_numActive; }

    // Чтение содержимого полей
    QString numeratorText()   const { return m_numerator->text(); }
    QString denominatorText() const { return m_denominator->text(); }

    // Ввод символа в активное поле
    void appendToActive(const QString& s);
    void backspaceActive();
    void clearActive();
    void clearAll();

    // Установить текст в поле (например, вставить текущее число)
    void setNumerator(const QString& s)   { m_numerator->setText(s); }
    void setDenominator(const QString& s) { m_denominator->setText(s); }

signals:
    void evaluateRequested();   // пользователь нажал Enter/= внутри виджета
    void switchField();         // Tab — переключить поле

protected:
    bool eventFilter(QObject* obj, QEvent* ev) override;

private:
    void styleActive(QLineEdit* active, QLineEdit* inactive);

    QLineEdit* m_numerator;
    QLineEdit* m_denominator;
    QLabel*    m_divLine;
    bool       m_numActive = true;
};