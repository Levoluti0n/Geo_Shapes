#pragma once

#include "common/LogSink.h"

#include <QPlainTextEdit>
#include <QVBoxLayout>
#include <QWidget>

class QLabel;

namespace gshapes::ui
{

class LogWidget : public QWidget
{
    Q_OBJECT
public:
    explicit LogWidget(QWidget* parent = nullptr);

public slots:
    void appendInfo(const QString& message);
    void appendError(const QString& message);

private:
    QLabel* label_;
    QPlainTextEdit* textEdit_;
};

class QtLogSink : public gshapes::common::ILogSink
{
public:
    explicit QtLogSink(LogWidget& widget);

    void info(std::string_view message) override;
    void error(std::string_view message) override;

private:
    LogWidget& widget_;
};

}

