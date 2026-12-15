
#pragma once

#include "GameCatalog.h"

#include <QWidget>

class QPaintEvent;
class QMouseEvent;
class QEnterEvent;
class QEvent;

class NeonCard : public QWidget
{
    Q_OBJECT

public:
    explicit NeonCard(const GameInfo& game, QWidget* parent = nullptr);

    QSize sizeHint() const override
    {
        return {250, 280};
    }

signals:
    void selected(const QString& gameId);

protected:
    void paintEvent(QPaintEvent*) override;
    void mousePressEvent(QMouseEvent*) override;
    void enterEvent(QEnterEvent*) override;
    void leaveEvent(QEvent*) override;

private:
    GameInfo m_game;
    bool m_hovered = false;
};
