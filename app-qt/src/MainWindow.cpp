#include "MainWindow.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>
#include <QWidget>

#include "qtss/core/Game.h"
#include "qtss/core/Symbols.h"

using qtss::core::to_string;

static QString sym(qtss::core::Symbol s)
{
    return QString::fromUtf8(to_string(s).data());
}

MainWindow::~MainWindow() = default;

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("qt-slot-simulator");
    setMinimumSize(720, 420);

    game_ = std::make_unique<qtss::core::Game>(
        42u, 1000, 10,
        std::vector<qtss::core::Symbol>{
            qtss::core::Symbol::Cherry,
            qtss::core::Symbol::Lemon,
            qtss::core::Symbol::Bell,
            qtss::core::Symbol::Seven
        }
    );

    auto* root = new QWidget(this);
    setCentralWidget(root);

    auto* mainLayout = new QVBoxLayout(root);

    // Top row: balance + bet + stats + spin
    auto* topRow = new QHBoxLayout();
    mainLayout->addLayout(topRow);

    topRow->addWidget(new QLabel("Balance:", this));
    balanceValue_ = new QLabel(this);
    topRow->addWidget(balanceValue_);

    topRow->addSpacing(16);

    topRow->addWidget(new QLabel("Bet:", this));
    betSpin_ = new QSpinBox(this);
    betSpin_->setRange(1, 1000);
    betSpin_->setValue(static_cast<int>(game_->bet()));
    topRow->addWidget(betSpin_);

    topRow->addSpacing(16);

    topRow->addWidget(new QLabel("Stats:", this));
    statsValue_ = new QLabel(this);
    topRow->addWidget(statsValue_);

    topRow->addStretch();

    spinButton_ = new QPushButton("Spin", this);
    topRow->addWidget(spinButton_);

    // Middle row: reels
    auto* reelsRow = new QHBoxLayout();
    mainLayout->addLayout(reelsRow);

    auto makeReelLabel = [this]() {
        auto* l = new QLabel("-", this);
        l->setMinimumWidth(180);
        l->setAlignment(Qt::AlignCenter);
        l->setStyleSheet(
            "font-size: 22px; font-weight: 600; padding: 12px;"
            "border: 1px solid #444; border-radius: 8px;"
        );
        return l;
    };

    reel1_ = makeReelLabel();
    reel2_ = makeReelLabel();
    reel3_ = makeReelLabel();

    reelsRow->addWidget(reel1_);
    reelsRow->addWidget(reel2_);
    reelsRow->addWidget(reel3_);

    // Log
    log_ = new QPlainTextEdit(this);
    log_->setReadOnly(true);
    log_->setMaximumBlockCount(500);
    mainLayout->addWidget(log_, 1);

    connect(spinButton_, &QPushButton::clicked, this, &MainWindow::onSpinClicked);
    connect(betSpin_, &QSpinBox::valueChanged, this, [this](int v) {
        try {
            game_->set_bet(v);
            refreshUi();
        } catch (...) {
            // MVP: ignore
        }
    });

    refreshUi();
}

void MainWindow::refreshUi()
{
    balanceValue_->setText(QString::number(game_->balance()));
    spinButton_->setEnabled(game_->balance() >= game_->bet());

    // Stats: Spins / Wins / RTP
    if (statsValue_) {
        const auto spins = game_->total_spins();
        const auto wins = game_->total_wins();
        const auto rtp = game_->rtp();

        statsValue_->setText(
            QString("spins=%1  wins=%2  rtp=%3")
                .arg(spins)
                .arg(wins)
                .arg(QString::number(rtp, 'f', 3))
        );
    }
}

void MainWindow::onSpinClicked()
{
    const auto r = game_->spin();

    if (r.status == qtss::core::SpinStatus::InsufficientFunds) {
        log_->appendPlainText("Insufficient funds.");
        refreshUi();
        return;
    }

    reel1_->setText(sym(r.symbols[0]));
    reel2_->setText(sym(r.symbols[1]));
    reel3_->setText(sym(r.symbols[2]));

    const QString line = QString("#%1  %2 | %3 | %4   payout=%5   balance=%6")
        .arg(game_->total_spins())
        .arg(sym(r.symbols[0]))
        .arg(sym(r.symbols[1]))
        .arg(sym(r.symbols[2]))
        .arg(r.payout)
        .arg(game_->balance());

    log_->appendPlainText(line);
    refreshUi();
}
