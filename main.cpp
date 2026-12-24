#include "VisionStudioWindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName(QStringLiteral("VisionStudio"));
    QApplication::setOrganizationName(QStringLiteral("mi123b"));

    VisionStudioWindow window;
    window.show();

    return app.exec();
}
