#include "ui/CommandConsoleWidget.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

namespace gshapes::ui
{

CommandConsoleWidget::CommandConsoleWidget(QWidget* parent)
    : QWidget(parent)
    , label_(new QLabel(tr("Command console"), this))
    , input_(new QLineEdit(this))
    , submitButton_(new QPushButton(tr("Execute"), this))
{
    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    label_->setStyleSheet("QLabel { background-color: black; color: white; padding: 4px; font-weight: bold; }");
    label_->setMinimumHeight(24);

    auto* inputLayout = new QHBoxLayout();
    inputLayout->setContentsMargins(4, 4, 4, 4);
    inputLayout->addWidget(input_);
    inputLayout->addWidget(submitButton_);

    mainLayout->addWidget(label_);
    mainLayout->addLayout(inputLayout);

    input_->setPlaceholderText(tr("Type commands, e.g., create_line -name L1 ..."));

    connect(submitButton_, &QPushButton::clicked, this, &CommandConsoleWidget::handleSubmit);
    connect(input_, &QLineEdit::returnPressed, this, &CommandConsoleWidget::handleSubmit);
}

void CommandConsoleWidget::handleSubmit()
{
    const auto text = input_->text().trimmed();
    if (text.isEmpty())
    {
        return;
    }
    emit commandSubmitted(text);
    input_->clear();
}

}

