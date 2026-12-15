
#include "NeonCard.h"

#include <QPainter>
#include <QMouseEvent>
#include <QLinearGradient>
#include <QColor>
#include <QPen>
#include <QFont>
#include <QRectF>
#include <QPointF>
#include <QtGlobal>

NeonCard::NeonCard(const GameInfo& game, QWidget* parent)
    : QWidget(parent),
    m_game(game)
{
    setCursor(Qt::PointingHandCursor);
    setAttribute(Qt::WA_Hover);
    setMinimumSize(220, 260);
}

void NeonCard::paintEvent(QPaintEvent*)
{
    QPainter p(this);

    p.setRenderHint(QPainter::Antialiasing);

    const QRectF outer = rect().adjusted(5, 5, -5, -5);

    QColor accent = QColor(QStringLiteral("#35E0D0"));

    if (m_game.preview == QStringLiteral("memory") ||
        m_game.preview == QStringLiteral("numbers"))
    {
        accent = QColor(QStringLiteral("#FFCA5C"));
    }

    if (m_game.preview == QStringLiteral("four") ||
        m_game.preview == QStringLiteral("diamond"))
    {
        accent = QColor(QStringLiteral("#FF6C9D"));
    }

    if (m_game.preview == QStringLiteral("word") ||
        m_game.preview == QStringLiteral("sus"))
    {
        accent = QColor(QStringLiteral("#B69CFF"));
    }

    p.setPen(
        QPen(
            m_hovered ? accent : QColor(QStringLiteral("#343B58")),
            m_hovered ? 2.5 : 1.2
            )
        );

    p.setBrush(QColor(QStringLiteral("#171D31")));
    p.drawRoundedRect(outer, 18, 18);

    QRectF art = outer.adjusted(12, 12, -12, -76);

    p.setPen(Qt::NoPen);
    p.setBrush(QColor(QStringLiteral("#202943")));

    p.drawRoundedRect(art, 13, 13);

    // Board preview.
    int rows = m_game.rows;
    int cols = m_game.cols;

    if (m_game.preview == QStringLiteral("diamond"))
    {
        rows = 5;
        cols = 5;
    }

    if (m_game.preview == QStringLiteral("pyramid"))
    {
        rows = 3;
        cols = 5;
    }

    const qreal cell = qMin(
        (art.width() - 28) / cols,
        (art.height() - 26) / rows
        );

    const qreal boardW = cell * cols;
    const qreal boardH = cell * rows;

    const qreal sx = art.center().x() - boardW / 2;
    const qreal sy = art.center().y() - boardH / 2;

    p.setPen(QPen(QColor(QStringLiteral("#52617F")), 1.3));
    p.setBrush(QColor(QStringLiteral("#273451")));

    for (int y = 0; y < rows; ++y)
    {
        for (int x = 0; x < cols; ++x)
        {
            // Match the actual playable shapes in the card preview.
            // Pyramid Tic-Tac-Toe has 1, 3, then 5 cells per row.
            if (m_game.preview == QStringLiteral("pyramid") &&
                ((y == 0 && x != 2) ||
                 (y == 1 && (x < 1 || x > 3))))
            {
                continue;
            }

            if (m_game.preview == QStringLiteral("diamond") &&
                (x + y < 2 ||
                 x + y > 6 ||
                 x - y > 2 ||
                 y - x > 2))
            {
                continue;
            }

            QRectF tile(
                sx + x * cell + 2,
                sy + y * cell + 2,
                cell - 4,
                cell - 4
                );

            p.drawRoundedRect(tile, 5, 5);

            if ((x + y * 2) % 5 == 0)
            {
                p.setPen(QPen(accent, 2.4));

                QFont font(
                    QStringLiteral("Segoe UI"),
                    qMax(9, int(cell * 0.45)),
                    QFont::Bold
                    );

                p.setFont(font);

                p.drawText(
                    tile,
                    Qt::AlignCenter,
                    ((x + y) % 2 == 0)
                        ? QStringLiteral("X")
                        : QStringLiteral("O")
                    );

                p.setPen(
                    QPen(QColor(QStringLiteral("#52617F")), 1.3)
                    );
            }
        }
    }

    if (m_game.preview == QStringLiteral("four"))
    {
        p.setPen(Qt::NoPen);

        for (int y = 0; y < 6; ++y)
        {
            for (int x = 0; x < 7; ++x)
            {
                QColor dot = ((x * 3 + y * 5) % 7 == 0)
                ? QColor(QStringLiteral("#FF6C9D"))
                : QColor(QStringLiteral("#465777"));

                p.setBrush(dot);

                p.drawEllipse(
                    QPointF(
                        sx + x * cell + cell / 2,
                        sy + y * cell + cell / 2
                        ),
                    cell * 0.29,
                    cell * 0.29
                    );
            }
        }
    }

    QRectF titleRect(
        outer.left() + 14,
        outer.bottom() - 62,
        outer.width() - 28,
        25
        );

    p.setPen(QColor(QStringLiteral("#F5F7FF")));

    p.setFont(
        QFont(QStringLiteral("Segoe UI"), 11, QFont::DemiBold)
        );

    p.drawText(
        titleRect,
        Qt::AlignLeft | Qt::AlignVCenter,
        m_game.name
        );

    p.setPen(QColor(QStringLiteral("#AAB5CF")));

    p.setFont(QFont(QStringLiteral("Segoe UI"), 8));

    p.drawText(
        QRectF(
            titleRect.left(),
            titleRect.bottom() + 2,
            titleRect.width(),
            24
            ),
        Qt::AlignLeft | Qt::AlignTop,
        m_game.tagline
        );
}

void NeonCard::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton)
    {
        emit selected(m_game.id);
    }
}

void NeonCard::enterEvent(QEnterEvent*)
{
    m_hovered = true;
    update();
}

void NeonCard::leaveEvent(QEvent*)
{
    m_hovered = false;
    update();
}
