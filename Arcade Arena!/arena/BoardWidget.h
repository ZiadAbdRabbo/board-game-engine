#pragma once
#include <QWidget>
#include <QString>
#include <QVector>
#include <QRectF>
#include <QPoint>

class QPaintEvent;
class QMouseEvent;

class BoardWidget : public QWidget
{
    Q_OBJECT
public:
    explicit BoardWidget(QWidget* parent = nullptr);
    void startNewGame(const QString& gameId);
    void startNewGame(int rows = 3, int cols = 3, bool misere = false);
    void setStatus(const QString& text);
    QString currentTurn() const;
    bool isFinished() const;
    void setHumanInputEnabled(bool enabled);
    void makeComputerMove(bool smart);
    QSize sizeHint() const override { return {600, 560}; }
signals:
    void gameFinished(const QString& result);
    void moveMade();
    void statusChanged(const QString& status);
protected:
    void paintEvent(QPaintEvent*) override;
    void mousePressEvent(QMouseEvent*) override;
private:
    QString m_gameId = QStringLiteral("misere");
    int m_rows = 3, m_cols = 3;
    QVector<QString> m_cells;
    QString m_turn = QStringLiteral("X"), m_status;
    bool m_finished = false, m_misere = false, m_humanInputEnabled = true;
    int m_moves = 0, m_selected = -1, m_sPoints = 0, m_uPoints = 0, m_lastSusCount = 0;
    QVector<int> m_xHistory, m_oHistory;
    QVector<int> m_numValues;
    QRectF cellRect(int row, int col) const;
    bool playable(int r, int c) const;
    bool checkLine(const QString& mark, int length = 3) const;
    bool boardFull() const;
    int countSequences(const QString& mark) const;
    int countSus() const;
    bool makeMove(int row, int col, const QString& value = QString());
    void afterMove();
    void finish(const QString& result);
    int chooseMove(bool smart) const;
};
