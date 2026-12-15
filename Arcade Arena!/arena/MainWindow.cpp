
#include "MainWindow.h"
#include "NeonCard.h"
#include "BoardWidget.h"

#include <QStackedWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QScrollArea>
#include <QFrame>
#include <QPushButton>
#include <QComboBox>
#include <QLabel>
#include <QMessageBox>
#include <QTimer>
#include <QApplication>
#include <QGraphicsDropShadowEffect>
#include <QFont>
#include <QVariant>
#include <QStringList>
#include <QWidget>
#include <QSoundEffect>
#include <QUrl>

namespace
{
    void playArcadeSound(const QString& name)
    {
        // One reusable sound player per effect. WAV files are embedded in the
        // executable, so the game does not depend on a working-directory path.
        static QSoundEffect selectSound;
        static QSoundEffect moveSound;
        static QSoundEffect winSound;
        static QSoundEffect loseSound;
        static QSoundEffect drawSound;
        static bool initialized = false;

        if (!initialized)
        {
            selectSound.setSource(QUrl(QStringLiteral("qrc:/sounds/select.wav")));
            moveSound.setSource(QUrl(QStringLiteral("qrc:/sounds/move.wav")));
            winSound.setSource(QUrl(QStringLiteral("qrc:/sounds/win.wav")));
            loseSound.setSource(QUrl(QStringLiteral("qrc:/sounds/lose.wav")));
            drawSound.setSource(QUrl(QStringLiteral("qrc:/sounds/draw.wav")));
            selectSound.setVolume(0.55);
            moveSound.setVolume(0.48);
            winSound.setVolume(0.65);
            loseSound.setVolume(0.60);
            drawSound.setVolume(0.55);
            initialized = true;
        }

        QSoundEffect* effect = nullptr;
        if (name == QStringLiteral("select")) effect = &selectSound;
        else if (name == QStringLiteral("move")) effect = &moveSound;
        else if (name == QStringLiteral("win")) effect = &winSound;
        else if (name == QStringLiteral("lose")) effect = &loseSound;
        else if (name == QStringLiteral("draw")) effect = &drawSound;

        if (effect)
        {
            // QSoundEffect can still be loading its embedded WAV the first
            // time it is requested. Queue one play when loading completes.
            if (effect->status() == QSoundEffect::Ready)
            {
                effect->stop();
                effect->play();
            }
            else if (effect->status() == QSoundEffect::Loading)
            {
                QObject::connect(effect, &QSoundEffect::statusChanged,
                                 effect, [effect]()
                {
                    if (effect->status() == QSoundEffect::Ready)
                    {
                        effect->stop();
                        effect->play();
                    }
                }, Qt::SingleShotConnection);
            }
        }
    }
}

static QLabel* heading(
    const QString& text,
    int size,
    const QString& color = QStringLiteral("#F7F8FF"))
{
    auto* label = new QLabel(text);

    label->setStyleSheet(
        QStringLiteral(
            "color:%1;font-size:%2px;font-weight:800;"
            ).arg(color).arg(size)
        );

    return label;
}

static QPushButton* neonButton(
    const QString& text,
    const QString& color = QStringLiteral("#35E0D0"))
{
    auto* button = new QPushButton(text);

    button->setCursor(Qt::PointingHandCursor);
    button->setMinimumHeight(48);

    button->setStyleSheet(
        QStringLiteral(
            "QPushButton{background:%1;color:#10182A;border:0;"
            "border-radius:13px;padding:10px 22px;"
            "font-size:14px;font-weight:800;}"
            "QPushButton:hover{background:#F7F8FF;}"
            "QPushButton:pressed{padding-top:12px;}"
            ).arg(color)
        );

    return button;
}

static QLabel* muted(const QString& text)
{
    auto* label = new QLabel(text);

    label->setWordWrap(true);

    label->setStyleSheet(
        QStringLiteral(
            "color:#AAB5CF;font-size:13px;line-height:1.4;"
            )
        );

    return label;
}

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle(QStringLiteral("Arcade Arena"));

    resize(1180, 820);
    setMinimumSize(900, 650);

    setStyleSheet(styleSheet());

    m_pages = new QStackedWidget(this);

    m_browsePage = buildBrowsePage();
    m_setupPage = buildSetupPage();
    m_playPage = buildPlayPage();

    m_pages->addWidget(m_browsePage);
    m_pages->addWidget(m_setupPage);
    m_pages->addWidget(m_playPage);

    setCentralWidget(m_pages);

    m_pages->setCurrentWidget(m_browsePage);
}

QString MainWindow::styleSheet() const
{
    return QStringLiteral(R"(
        QMainWindow,QWidget#root {
            background:#101629;
            color:#F7F8FF;
        }

        QWidget {
            color:#F7F8FF;
        }

        QScrollArea {
            border:0;
            background:transparent;
        }

        QComboBox {
            background:#202943;
            color:#F7F8FF;
            border:1px solid #3B4969;
            border-radius:10px;
            padding:10px 12px;
            min-height:24px;
        }

        QComboBox QAbstractItemView {
            background:#202943;
            color:#F7F8FF;
            selection-background-color:#35AFA8;
        }

        QFrame#panel {
            background:#171F35;
            border:1px solid #2D3A59;
            border-radius:18px;
        }

        QLabel#eyebrow {
            color:#35E0D0;
            font-size:11px;
            font-weight:800;
            letter-spacing:2px;
        }
    )");
}

QWidget* MainWindow::buildBrowsePage()
{
    auto* page = new QWidget;
    page->setObjectName(QStringLiteral("root"));

    auto* root = new QVBoxLayout(page);
    root->setContentsMargins(48, 30, 48, 28);
    root->setSpacing(16);

    auto* top = new QHBoxLayout;
    auto* brand = new QVBoxLayout;

    brand->addWidget(heading(QStringLiteral("ARCADE ARENA"), 29));

    auto* tagline = muted(
        QStringLiteral("PICK A GAME. BRING A FRIEND. LET THE FUN BEGIN.")
        );

    tagline->setStyleSheet(
        QStringLiteral(
            "color:#9AA8C8;font-size:11px;font-weight:700;"
            "letter-spacing:2px;"
            )
        );

    brand->addWidget(tagline);

    top->addLayout(brand);
    top->addStretch();

    auto* count = heading(
        QStringLiteral("11 GAMES"),
        13,
        QStringLiteral("#FFCA5C")
        );

    count->setStyleSheet(
        QStringLiteral(
            "color:#FFCA5C;font-size:13px;font-weight:800;"
            "background:#292B42;border-radius:12px;"
            "padding:10px 14px;"
            )
        );

    top->addWidget(count, 0, Qt::AlignTop);

    auto* creditsButton = neonButton(QStringLiteral("CREDITS"),
                                     QStringLiteral("#B69CFF"));
    creditsButton->setMinimumHeight(40);
    creditsButton->setMaximumWidth(120);
    connect(creditsButton, &QPushButton::clicked, this, [this]()
    {
        QMessageBox credits(this);
        credits.setWindowTitle(QStringLiteral("ARCADE ARENA — CREDITS"));
        credits.setText(QStringLiteral("TEAM CREDITS"));
        credits.setInformativeText(
            QStringLiteral(
                "TEAM MEMBER 1: ______________________________\n"
                "ROLE / CONTRIBUTION: _________________________\n\n"
                "TEAM MEMBER 2: ______________________________\n"
                "ROLE / CONTRIBUTION: _________________________\n\n"
                "TEAM MEMBER 3: ______________________________\n"
                "ROLE / CONTRIBUTION: _________________________\n\n"
                "PROJECT SUPERVISOR: __________________________\n"
                "SPECIAL THANKS: ______________________________"
            ));
        credits.setStandardButtons(QMessageBox::Ok);
        credits.setStyleSheet(QStringLiteral(
            "QMessageBox{background:#171F35;color:#F7F8FF;}"
            "QLabel{color:#F7F8FF;min-width:390px;}"
            "QPushButton{background:#35E0D0;color:#10182A;"
            "border:0;border-radius:8px;padding:7px 20px;font-weight:800;}"
        ));
        credits.exec();
    });
    top->addWidget(creditsButton, 0, Qt::AlignTop);

    root->addLayout(top);
    root->addSpacing(8);

    root->addWidget(
        heading(QStringLiteral("CHOOSE YOUR GAME"), 19)
        );

    root->addWidget(
        muted(QStringLiteral(
            "Scroll through the arcade and tap a game to see how to play."
            ))
        );

    auto* marquee = new QLabel(QStringLiteral(
        "✦  INSERT COIN  •  11 CLASSIC CHALLENGES  •  SOLO OR LOCAL MULTIPLAYER  •  ARCADE MODE  ✦"
    ));
    marquee->setAlignment(Qt::AlignCenter);
    marquee->setMinimumHeight(38);
    marquee->setStyleSheet(QStringLiteral(
        "QLabel{background:#202943;color:#FFCA5C;border:1px solid #66543A;"
        "border-radius:10px;padding:8px;font-size:11px;font-weight:900;"
        "letter-spacing:1px;}"
    ));
    root->addWidget(marquee);

    auto* scroll = new QScrollArea;

    scroll->setWidgetResizable(true);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    auto* container = new QWidget;
    auto* grid = new QGridLayout(container);

    grid->setContentsMargins(4, 8, 12, 12);
    grid->setHorizontalSpacing(18);
    grid->setVerticalSpacing(18);

    const auto& games = gameCatalog();

    for (int i = 0; i < games.size(); ++i)
    {
        auto* card = new NeonCard(games[i]);

        connect(
            card,
            &NeonCard::selected,
            this,
            &MainWindow::chooseGame
            );

        grid->addWidget(card, i / 3, i % 3);
    }

    grid->setColumnStretch(0, 1);
    grid->setColumnStretch(1, 1);
    grid->setColumnStretch(2, 1);

    scroll->setWidget(container);

    root->addWidget(scroll, 1);

    return page;
}

QWidget* MainWindow::buildSetupPage()
{
    auto* page = new QWidget;
    page->setObjectName(QStringLiteral("root"));

    auto* root = new QVBoxLayout(page);

    root->setContentsMargins(64, 44, 64, 44);
    root->setSpacing(18);

    auto* back = neonButton(
        QStringLiteral("←  BACK TO GAMES"),
        QStringLiteral("#2B3855")
        );

    back->setStyleSheet(
        QStringLiteral(
            "QPushButton{background:#26324D;color:#E8ECFA;"
            "border:1px solid #3B4969;border-radius:12px;"
            "padding:10px 18px;font-weight:700;}"
            "QPushButton:hover{background:#344563;}"
            )
        );

    back->setMaximumWidth(190);

    connect(back, &QPushButton::clicked, this, [this]()
            {
                m_pages->setCurrentWidget(m_browsePage);
            });

    root->addWidget(back, 0, Qt::AlignLeft);

    m_setupTitle = heading(QStringLiteral("GAME TITLE"), 28);
    root->addWidget(m_setupTitle);

    auto* panel = new QFrame;
    panel->setObjectName(QStringLiteral("panel"));

    auto* panelLayout = new QVBoxLayout(panel);

    panelLayout->setContentsMargins(24, 22, 24, 22);
    panelLayout->setSpacing(12);

    panelLayout->addWidget(
        heading(QStringLiteral("HOW TO PLAY"), 13, QStringLiteral("#35E0D0"))
        );

    m_rules = muted(QStringLiteral("Game rules appear here."));

    panelLayout->addWidget(m_rules);
    root->addWidget(panel);

    root->addWidget(
        heading(QStringLiteral("CHOOSE YOUR PLAYERS"), 17)
        );

    auto* players = new QHBoxLayout;
    players->setSpacing(18);

    auto makePlayer = [&](const QString& name,
                          const QString& symbol,
                          QComboBox*& combo)
    {
        auto* frame = new QFrame;
        frame->setObjectName(QStringLiteral("panel"));

        auto* layout = new QVBoxLayout(frame);

        layout->setContentsMargins(20, 18, 20, 18);
        layout->setSpacing(10);

        layout->addWidget(heading(name + QStringLiteral("  ") + symbol, 15));

        combo = new QComboBox;

        combo->addItems(QStringList{
            QStringLiteral("Human"),
            QStringLiteral("Random Player"),
            QStringLiteral("Smart AI")
        });

        layout->addWidget(combo);

        return frame;
    };

    players->addWidget(
        makePlayer(QStringLiteral("PLAYER 1"), QStringLiteral("✕"), m_playerOne)
        );

    players->addWidget(
        makePlayer(QStringLiteral("PLAYER 2"), QStringLiteral("○"), m_playerTwo)
        );

    root->addLayout(players);
    root->addStretch();

    auto* start = neonButton(
        QStringLiteral("LET'S PLAY!   →"),
        QStringLiteral("#FFCA5C")
        );

    start->setMinimumHeight(58);

    QFont font = start->font();
    font.setPointSize(15);
    start->setFont(font);

    connect(
        start,
        &QPushButton::clicked,
        this,
        &MainWindow::startSelectedGame
        );

    root->addWidget(start);

    return page;
}

QWidget* MainWindow::buildPlayPage()
{
    auto* page = new QWidget;
    page->setObjectName(QStringLiteral("root"));

    auto* root = new QVBoxLayout(page);

    root->setContentsMargins(42, 26, 42, 28);
    root->setSpacing(14);

    auto* top = new QHBoxLayout;

    auto* back = neonButton(
        QStringLiteral("←  MENU"),
        QStringLiteral("#26324D")
        );

    back->setStyleSheet(
        QStringLiteral(
            "QPushButton{background:#26324D;color:#E8ECFA;"
            "border:1px solid #3B4969;border-radius:12px;"
            "padding:10px 18px;font-weight:700;}"
            "QPushButton:hover{background:#344563;}"
            )
        );

    connect(back, &QPushButton::clicked, this, [this]()
            {
                m_pages->setCurrentWidget(m_browsePage);
            });

    top->addWidget(back);
    top->addStretch();

    m_turnLabel = heading(
        QStringLiteral("X'S TURN"),
        17,
        QStringLiteral("#35E0D0")
        );

    top->addWidget(m_turnLabel);

    root->addLayout(top);

    root->addWidget(
        heading(QStringLiteral("GAME ON!"), 24),
        0,
        Qt::AlignHCenter
        );

    m_board = new BoardWidget;

    root->addWidget(m_board, 1, Qt::AlignCenter);

    connect(
        m_board,
        &BoardWidget::gameFinished,
        this,
        &MainWindow::onGameFinished
        );

    connect(m_board, &BoardWidget::moveMade, this, [this]()
            {
                if (!m_board->isFinished())
                    playArcadeSound(QStringLiteral("move"));

                QTimer::singleShot(250, this, [this]()
                                   {
                                       playComputerIfNeeded();
                                   });
            });

    connect(m_board, &BoardWidget::statusChanged,
            this, [this](const QString& status)
            {
                m_turnLabel->setText(status.toUpper());
            });

    return page;
}

void MainWindow::chooseGame(const QString& id)
{
    for (const auto& game : gameCatalog())
    {
        if (game.id == id)
        {
            m_selected = game;
            break;
        }
    }

    m_setupTitle->setText(m_selected.name);
    m_rules->setText(m_selected.rules);

    refreshPlayerOptions();

    m_pages->setCurrentWidget(m_setupPage);
    playArcadeSound(QStringLiteral("select"));
}

void MainWindow::refreshPlayerOptions()
{
    for (auto* combo : {m_playerOne, m_playerTwo})
    {
        combo->setCurrentIndex(0);

        if (combo->count() == 3)
        {
            combo->setItemData(
                2,
                m_selected.hasAI ? QVariant() : QVariant(0),
                Qt::UserRole - 1
                );

            combo->setItemText(
                2,
                m_selected.hasAI
                    ? QStringLiteral("Smart AI")
                    : QStringLiteral("Smart AI (not available)")
                );
        }
    }
}

void MainWindow::startSelectedGame()
{
    m_playerOneType = m_playerOne->currentText().startsWith(QStringLiteral("Smart"))
        ? QStringLiteral("Smart AI") : m_playerOne->currentText();
    m_playerTwoType = m_playerTwo->currentText().startsWith(QStringLiteral("Smart"))
        ? QStringLiteral("Smart AI") : m_playerTwo->currentText();

    m_board->startNewGame(m_selected.id);
    m_turnLabel->setText(QStringLiteral("X'S TURN"));
    m_pages->setCurrentWidget(m_playPage);
    playComputerIfNeeded();
}

void MainWindow::playComputerIfNeeded()
{
    if (!m_board || m_board->isFinished())
        return;

    const QString turn = m_board->currentTurn();

    QString playerType;

    if (turn == QStringLiteral("X"))
        playerType = m_playerOneType;
    else
        playerType = m_playerTwoType;

    const bool computer = isComputerPlayer(playerType);

    m_board->setHumanInputEnabled(!computer);

    if (!computer)
        return;

    const bool smart =
        playerType == QStringLiteral("Smart AI");

    QTimer::singleShot(350, m_board, [this, smart]()
                       {
                           if (!m_board || m_board->isFinished())
                               return;

                           m_board->makeComputerMove(smart);

                           // Restore the correct input state after the computer moves.
                           if (!m_board->isFinished())
                           {
                               const QString nextTurn = m_board->currentTurn();

                               const QString nextPlayer =
                                   nextTurn == QStringLiteral("X")
                                       ? m_playerOneType
                                       : m_playerTwoType;

                               m_board->setHumanInputEnabled(
                                   !isComputerPlayer(nextPlayer)
                                   );
                           }
                       });
}

void MainWindow::onGameFinished(const QString& result)
{
    if (result.contains(QStringLiteral("draw"), Qt::CaseInsensitive))
    {
        playArcadeSound(QStringLiteral("draw"));
    }
    else
    {
        QString winner;
        if (result.contains(QStringLiteral("X wins"), Qt::CaseInsensitive))
            winner = QStringLiteral("X");
        else if (result.contains(QStringLiteral("O wins"), Qt::CaseInsensitive))
            winner = QStringLiteral("O");
        else if (result.contains(QStringLiteral("S player wins"), Qt::CaseInsensitive))
            winner = QStringLiteral("X");
        else if (result.contains(QStringLiteral("U player wins"), Qt::CaseInsensitive))
            winner = QStringLiteral("O");

        const QString winnerType = winner == QStringLiteral("X")
            ? m_playerOneType : m_playerTwoType;
        const QString loserType = winner == QStringLiteral("X")
            ? m_playerTwoType : m_playerOneType;

        // If the winning side is computer-controlled, the human side lost.
        if (!winner.isEmpty() && isComputerPlayer(winnerType) && !isComputerPlayer(loserType))
            playArcadeSound(QStringLiteral("lose"));
        else
            playArcadeSound(QStringLiteral("win"));
    }

    QMessageBox box(this);

    box.setWindowTitle(QStringLiteral("ROUND COMPLETE"));
    box.setText(result);

    box.setInformativeText(
        QStringLiteral("Back to the arcade menu?")
        );

    box.setStandardButtons(QMessageBox::Ok);

    box.setStyleSheet(
        QStringLiteral(
            "QMessageBox{background:#171F35;color:#F7F8FF;}"
            "QLabel{color:#F7F8FF;min-width:220px;}"
            )
        );

    box.exec();

    m_pages->setCurrentWidget(m_browsePage);
}

bool MainWindow::isComputerPlayer(const QString& type) const
{
    return type == QStringLiteral("Random Player") ||
           type == QStringLiteral("Smart AI");
}