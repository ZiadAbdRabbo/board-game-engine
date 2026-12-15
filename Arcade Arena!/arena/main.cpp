
#include "MainWindow.h"

#include <QApplication>
#include <QFont>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    QApplication::setApplicationName(
        QStringLiteral("Arcade Arena")
        );

    QApplication::setOrganizationName(
        QStringLiteral("Arcade Arena")
        );

    QApplication::setStyle(
        QStringLiteral("Fusion")
        );

    QFont font(QStringLiteral("Segoe UI"), 10);
    app.setFont(font);

    MainWindow window;
    window.show();

    return app.exec();
}
