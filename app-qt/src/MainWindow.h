#pragma once

#include <QMainWindow>
#include <memory>
#include <vector>

namespace qtss::core { class Game; }
namespace qtss::core { enum class Symbol : std::uint8_t; }

class QLabel;
class QPlainTextEdit;
class QPushButton;
class QSpinBox;
class QCheckBox;
class QTimer;

class MainWindow final : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

private:
    void refreshUi();

    // Spin / animation
    void onSpinClicked();
    void startSpinAnimation();
    void onSpinAnimationTick();
    void finishSpinAnimation();

    // Win blink
    void startWinBlink();
    void onWinBlinkTick();

    void rebuildGame(bool preserve_balance);
    [[nodiscard]] std::vector<qtss::core::Symbol> defaultSymbols() const;

    std::unique_ptr<qtss::core::Game> game_;

    QLabel* balanceValue_ = nullptr;
    QLabel* statsValue_ = nullptr;

    QSpinBox* betSpin_ = nullptr;
    QCheckBox* twoOfKindCheck_ = nullptr;

    QLabel* reel1_ = nullptr;
    QLabel* reel2_ = nullptr;
    QLabel* reel3_ = nullptr;

    QPushButton* spinButton_ = nullptr;
    QPlainTextEdit* log_ = nullptr;

    // --- Animation state ---
    QTimer* spinTimer_ = nullptr;
    bool isAnimating_ = false;
    int spinTicks_ = 0;
    int stopAfter1_ = 18; // ticks
    int stopAfter2_ = 22;
    int stopAfter3_ = 26;

    bool reel1Stopped_ = false;
    bool reel2Stopped_ = false;
    bool reel3Stopped_ = false;

    // Win blink state
    QTimer* winBlinkTimer_ = nullptr;
    int winBlinkTicks_ = 0;
    bool winBlinkOn_ = false;

    // store base style so we can add color without losing borders
    QString reelBaseStyle_;

    // last shown symbols for animation end (purely visual)
    qtss::core::Symbol lastVis1_{};
    qtss::core::Symbol lastVis2_{};
    qtss::core::Symbol lastVis3_{};
};
