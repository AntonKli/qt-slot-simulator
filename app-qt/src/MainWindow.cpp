#include "MainWindow.h"

#include <QCheckBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>

#include <array>

#include "qtss/core/Game.h"
#include "qtss/core/Symbols.h"

using qtss::core::to_string;

static QString sym(qtss::core::Symbol s)
{
    return QString::fromUtf8(to_string(s).data());
}

static QString winKindToString(qtss::core::WinKind k)
{
    switch (k) {
        case qtss::core::WinKind::None:        return "none";
        case qtss::core::WinKind::TwoOfKind:   return "2-kind";
        case qtss::core::WinKind::ThreeOfKind: return "3-kind";
    }
    return "unknown";
}

MainWindow::~MainWindow() = default;

std::vector<qtss::core::Symbol> MainWindow::defaultSymbols() const
{
    return {
        qtss::core::Symbol::Cherry,
        qtss::core::Symbol::Lemon,
        qtss::core::Symbol::Bell,
        qtss::core::Symbol::Seven
    };
}

void MainWindow::rebuildGame(bool preserve_balance)
{
    if (isAnimating_) {
        return;
    }

    const auto currentBalance = preserve_balance && game_
        ? game_->balance()
        : 1000;

    const auto currentBet = betSpin_->value();

    const auto rule = twoOfKindCheck_->isChecked()
        ? qtss::core::WinRule::TwoOrThreeOfKind
        : qtss::core::WinRule::ThreeOfKindOnly;

    game_ = std::make_unique<qtss::core::Game>(
        42u,
        currentBalance,
        currentBet,
        defaultSymbols(),
        qtss::core::default_paytable(),
        rule
    );

    refreshUi();
}

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("qt-slot-simulator");
    setMinimumSize(720, 420);

    auto* root = new QWidget(this);
    setCentralWidget(root);

    auto* mainLayout = new QVBoxLayout(root);

    // --- Top row ---
    auto* topRow = new QHBoxLayout();
    mainLayout->addLayout(topRow);

    topRow->addWidget(new QLabel("Balance:", this));
    balanceValue_ = new QLabel(this);
    topRow->addWidget(balanceValue_);

    topRow->addSpacing(16);

    topRow->addWidget(new QLabel("Bet:", this));
    betSpin_ = new QSpinBox(this);
    betSpin_->setRange(1, 1000);
    betSpin_->setValue(10);
    topRow->addWidget(betSpin_);

    topRow->addSpacing(16);

    twoOfKindCheck_ = new QCheckBox("Enable 2-of-a-kind", this);
    topRow->addWidget(twoOfKindCheck_);

    topRow->addSpacing(16);

    topRow->addWidget(new QLabel("Stats:", this));
    statsValue_ = new QLabel(this);
    topRow->addWidget(statsValue_);

    topRow->addStretch();

    spinButton_ = new QPushButton("Spin", this);
    topRow->addWidget(spinButton_);

    // --- Reels ---
    auto* reelsRow = new QHBoxLayout();
    mainLayout->addLayout(reelsRow);

    reelBaseStyle_ =
        "font-size: 22px; font-weight: 600; padding: 12px;"
        "border: 1px solid #444; border-radius: 8px;";

    auto makeReelLabel = [this]() {
        auto* l = new QLabel("-", this);
        l->setMinimumWidth(180);
        l->setAlignment(Qt::AlignCenter);
        l->setStyleSheet(reelBaseStyle_);
        return l;
    };

    reel1_ = makeReelLabel();
    reel2_ = makeReelLabel();
    reel3_ = makeReelLabel();

    reelsRow->addWidget(reel1_);
    reelsRow->addWidget(reel2_);
    reelsRow->addWidget(reel3_);

    // --- Log ---
    log_ = new QPlainTextEdit(this);
    log_->setReadOnly(true);
    log_->setMaximumBlockCount(500);
    mainLayout->addWidget(log_, 1);

    // --- Spin timer ---
    spinTimer_ = new QTimer(this);
    spinTimer_->setInterval(45);
    connect(spinTimer_, &QTimer::timeout, this, &MainWindow::onSpinAnimationTick);

    // --- Win blink timer ---
    winBlinkTimer_ = new QTimer(this);
    winBlinkTimer_->setInterval(120);
    connect(winBlinkTimer_, &QTimer::timeout, this, &MainWindow::onWinBlinkTick);

    // --- Initial Game ---
    twoOfKindCheck_->setChecked(false);
    rebuildGame(false);

    // --- Connections ---
    connect(spinButton_, &QPushButton::clicked, this, &MainWindow::onSpinClicked);

    connect(betSpin_, &QSpinBox::valueChanged, this, [this](int) {
        rebuildGame(true);
    });

    connect(twoOfKindCheck_, &QCheckBox::toggled, this, [this](bool) {
        rebuildGame(true);
    });
}

void MainWindow::refreshUi()
{
    balanceValue_->setText(QString::number(game_->balance()));

    const bool canSpin = !isAnimating_ && (game_->balance() >= game_->bet());
    spinButton_->setEnabled(canSpin);
    betSpin_->setEnabled(!isAnimating_);
    twoOfKindCheck_->setEnabled(!isAnimating_);

    const auto spins = game_->total_spins();
    const auto wins  = game_->total_wins();
    const auto rtp   = game_->rtp();

    statsValue_->setText(
        QString("spins=%1  wins=%2  rtp=%3")
            .arg(spins)
            .arg(wins)
            .arg(QString::number(rtp, 'f', 3))
    );
}

void MainWindow::onSpinClicked()
{
    if (isAnimating_) {
        return;
    }

    if (game_->balance() < game_->bet()) {
        log_->appendPlainText("Insufficient funds.");
        refreshUi();
        return;
    }

    startSpinAnimation();
}

void MainWindow::startSpinAnimation()
{
    if (winBlinkTimer_->isActive()) {
        winBlinkTimer_->stop();
    }
    winBlinkTicks_ = 0;
    winBlinkOn_ = false;

    isAnimating_ = true;
    spinTicks_ = 0;

    reel1Stopped_ = false;
    reel2Stopped_ = false;
    reel3Stopped_ = false;

    // staged stop: total ~ (26 * 45ms) ~ 1.17s
    stopAfter1_ = 18;
    stopAfter2_ = 22;
    stopAfter3_ = 26;

    reel1_->setStyleSheet(reelBaseStyle_);
    reel2_->setStyleSheet(reelBaseStyle_);
    reel3_->setStyleSheet(reelBaseStyle_);

    log_->appendPlainText("Spinning...");
    spinTimer_->start();
    refreshUi();
}

void MainWindow::onSpinAnimationTick()
{
    static const std::array<qtss::core::Symbol, 4> symbols{
        qtss::core::Symbol::Cherry,
        qtss::core::Symbol::Lemon,
        qtss::core::Symbol::Bell,
        qtss::core::Symbol::Seven
    };

    // simple deterministic pattern for visuals
    const auto idxBase = static_cast<std::size_t>(spinTicks_) % symbols.size();

    if (!reel1Stopped_) {
        lastVis1_ = symbols[(idxBase + 0) % symbols.size()];
        reel1_->setText(sym(lastVis1_));
    }
    if (!reel2Stopped_) {
        lastVis2_ = symbols[(idxBase + 1) % symbols.size()];
        reel2_->setText(sym(lastVis2_));
    }
    if (!reel3Stopped_) {
        lastVis3_ = symbols[(idxBase + 2) % symbols.size()];
        reel3_->setText(sym(lastVis3_));
    }

    ++spinTicks_;

    if (!reel1Stopped_ && spinTicks_ >= stopAfter1_) {
        reel1Stopped_ = true;
        reel1_->setStyleSheet(reelBaseStyle_ + " font-weight: 700;");
    }
    if (!reel2Stopped_ && spinTicks_ >= stopAfter2_) {
        reel2Stopped_ = true;
        reel2_->setStyleSheet(reelBaseStyle_ + " font-weight: 700;");
    }
    if (!reel3Stopped_ && spinTicks_ >= stopAfter3_) {
        reel3Stopped_ = true;
        reel3_->setStyleSheet(reelBaseStyle_ + " font-weight: 700;");
    }

    if (reel1Stopped_ && reel2Stopped_ && reel3Stopped_) {
        finishSpinAnimation();
    }
}

void MainWindow::finishSpinAnimation()
{
    spinTimer_->stop();
    isAnimating_ = false;

    const auto r = game_->spin();

    if (r.status == qtss::core::SpinStatus::InsufficientFunds) {
        log_->appendPlainText("Insufficient funds.");
        refreshUi();
        return;
    }

    reel1_->setText(sym(r.symbols[0]));
    reel2_->setText(sym(r.symbols[1]));
    reel3_->setText(sym(r.symbols[2]));

    // Apply win color (keep base style)
    if (r.win_kind == qtss::core::WinKind::ThreeOfKind) {
        reel1_->setStyleSheet(reelBaseStyle_ + " color: green; font-weight: 800;");
        reel2_->setStyleSheet(reelBaseStyle_ + " color: green; font-weight: 800;");
        reel3_->setStyleSheet(reelBaseStyle_ + " color: green; font-weight: 800;");
        startWinBlink();
    }
    else if (r.win_kind == qtss::core::WinKind::TwoOfKind) {
        reel1_->setStyleSheet(reelBaseStyle_ + " color: orange; font-weight: 800;");
        reel2_->setStyleSheet(reelBaseStyle_ + " color: orange; font-weight: 800;");
        reel3_->setStyleSheet(reelBaseStyle_ + " color: orange; font-weight: 800;");
        startWinBlink();
    }
    else {
        reel1_->setStyleSheet(reelBaseStyle_);
        reel2_->setStyleSheet(reelBaseStyle_);
        reel3_->setStyleSheet(reelBaseStyle_);
    }

    const QString line = QString("#%1  %2 | %3 | %4   win=%5   payout=%6   balance=%7")
        .arg(game_->total_spins())
        .arg(sym(r.symbols[0]))
        .arg(sym(r.symbols[1]))
        .arg(sym(r.symbols[2]))
        .arg(winKindToString(r.win_kind))
        .arg(r.payout)
        .arg(game_->balance());

    log_->appendPlainText(line);
    refreshUi();
}

void MainWindow::startWinBlink()
{
    winBlinkTicks_ = 0;
    winBlinkOn_ = true;
    winBlinkTimer_->start();
}

void MainWindow::onWinBlinkTick()
{
    // blink by toggling brightness via font-weight only (keeps color)
    // total duration ~ 6 * 120ms = 720ms
    ++winBlinkTicks_;
    winBlinkOn_ = !winBlinkOn_;

    const QString extra = winBlinkOn_ ? " text-decoration: underline;" : " text-decoration: none;";

    // Preserve current color if set
    const auto current1 = reel1_->styleSheet();
    const auto current2 = reel2_->styleSheet();
    const auto current3 = reel3_->styleSheet();

    // If somehow base style only, do nothing
    if (current1.contains("color:")) {
        reel1_->setStyleSheet(current1 + extra);
        reel2_->setStyleSheet(current2 + extra);
        reel3_->setStyleSheet(current3 + extra);
    }

    if (winBlinkTicks_ >= 6) {
        winBlinkTimer_->stop();
        winBlinkTicks_ = 0;
        winBlinkOn_ = false;

        
    }
}
