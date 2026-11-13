#include "cv1.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    cv1 window;
    window.show();
    return app.exec();
}
