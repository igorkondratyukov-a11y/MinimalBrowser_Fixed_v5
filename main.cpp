#include <QApplication>
#include <QCoreApplication>

#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QCoreApplication::setOrganizationName(QStringLiteral("MinimalBrowserProject"));
    QCoreApplication::setApplicationName(QStringLiteral("Minimal"));
    QCoreApplication::setApplicationVersion(QStringLiteral("1.1.0"));

    QApplication app(argc, argv);
    app.setApplicationDisplayName(QStringLiteral("Minimal"));

    MainWindow window;
    window.show();
    return app.exec();
}
