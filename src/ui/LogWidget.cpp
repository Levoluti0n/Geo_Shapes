#include "ui/LogWidget.h"

#include <QDateTime>
#include <QLabel>
#include <QPlainTextEdit>
#include <QScrollBar>
#include <QVBoxLayout>

namespace gshapes::ui
{

namespace
{

QString timestamp()
{
    return QDateTime::currentDateTime().toString("hh:mm:ss");
}

}

LogWidget::LogWidget(QWidget* parent)
    : QWidget(parent)
    , label_(new QLabel(tr("Log"), this))
    , textEdit_(new QPlainTextEdit(this))
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    label_->setStyleSheet("QLabel { background-color: black; color: white; padding: 4px; font-weight: bold; }");
    label_->setMinimumHeight(24);

    textEdit_->setReadOnly(true);
    textEdit_->setMaximumBlockCount(500);

    layout->addWidget(label_);
    layout->addWidget(textEdit_, 1);
}

void LogWidget::appendInfo(const QString& message)
{
    textEdit_->appendPlainText(QStringLiteral("[%1] INFO  %2").arg(timestamp(), message));
    textEdit_->verticalScrollBar()->setValue(textEdit_->verticalScrollBar()->maximum());
}

void LogWidget::appendError(const QString& message)
{
    textEdit_->appendPlainText(QStringLiteral("[%1] ERROR %2").arg(timestamp(), message));
    textEdit_->verticalScrollBar()->setValue(textEdit_->verticalScrollBar()->maximum());
}

QtLogSink::QtLogSink(LogWidget& widget)
    : widget_(widget)
{
}

void QtLogSink::info(std::string_view message)
{
    widget_.appendInfo(QString::fromUtf8(message.data(), static_cast<int>(message.size())));
}

void QtLogSink::error(std::string_view message)
{
    widget_.appendError(QString::fromUtf8(message.data(), static_cast<int>(message.size())));
}

}

