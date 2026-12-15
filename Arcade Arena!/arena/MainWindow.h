
#pragma once

#include "GameCatalog.h"

#include <QMainWindow>
#include <QString>

class QComboBox;
class QStackedWidget;
class QLabel;
class BoardWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private:
    bool isComputerPlayer(const QString& type) const;
    QStackedWidget* m_pages = nullptr;

    QWidget* m_browsePage = nullptr;
    QWidget* m_setupPage = nullptr;
    QWidget* m_playPage = nullptr;

    GameInfo m_selected;

    QComboBox* m_playerOne = nullptr;
    QComboBox* m_playerTwo = nullptr;

    QLabel* m_setupTitle = nullptr;
    QLabel* m_rules = nullptr;
    QLabel* m_turnLabel = nullptr;

    BoardWidget* m_board = nullptr;

    QString m_playerOneType = QStringLiteral("Human");
    QString m_playerTwoType = QStringLiteral("Human");

    QWidget* buildBrowsePage();
    QWidget* buildSetupPage();
    QWidget* buildPlayPage();

    void chooseGame(const QString& id);
    void refreshPlayerOptions();
    void startSelectedGame();
    void onGameFinished(const QString& result);
    void playComputerIfNeeded();


    QString styleSheet() const;
};
