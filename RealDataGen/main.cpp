#include "RealDataGen.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    RealDataGen w;
    w.show();
    return a.exec();
}
