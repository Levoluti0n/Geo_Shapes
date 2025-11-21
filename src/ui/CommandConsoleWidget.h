#pragma once

#include <QWidget>

class QHBoxLayout;
class QLabel;
class QLineEdit;
class QPushButton;

namespace gshapes::ui
{

class CommandConsoleWidget : public QWidget
{
    Q_OBJECT
public:
    explicit CommandConsoleWidget(QWidget* parent = nullptr);

signals:
    void commandSubmitted(const QString& command);

private slots:
    void handleSubmit();

private:
    QLabel* label_;
    QLineEdit* input_;
    QPushButton* submitButton_;
};

}

