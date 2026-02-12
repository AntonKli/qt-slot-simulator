#pragma once

#include <QMainWindow>
#include <memory>

namespace qtss::core { class Game; }

class QLabel;
class QPlainTextEdit;
class QPushButton;
class QSpinBox;

class MainWindow final : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

private:
    void refreshUi();
    void onSpinClicked();

    std::unique_ptr<qtss::core::Game> game_;

    QLabel* balanceValue_ = nullptr;
    QLabel* statsValue_ = nullptr;

    QSpinBox* betSpin_ = nullptr;

    QLabel* reel1_ = nullptr;
    QLabel* reel2_ = nullptr;
    QLabel* reel3_ = nullptr;

    QPushButton* spinButton_ = nullptr;
    QPlainTextEdit* log_ = nullptr;
};
