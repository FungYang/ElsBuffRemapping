#pragma once

#include <QWidget>

class DebugScannerOverlay : public QWidget
{
public:
    explicit DebugScannerOverlay(QWidget* parent = nullptr);

protected:
    void paintEvent(QPaintEvent* event) override;
};