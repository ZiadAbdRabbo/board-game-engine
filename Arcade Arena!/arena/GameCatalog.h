
#pragma once

#include <QString>
#include <QVector>

struct GameInfo
{
    QString id;
    QString name;
    QString tagline;
    QString rules;
    QString preview;

    bool hasAI = true;

    int rows = 3;
    int cols = 3;
};

const QVector<GameInfo>& gameCatalog();
