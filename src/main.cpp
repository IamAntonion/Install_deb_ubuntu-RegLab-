#include "widget_chemodanov.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    widget_chemodanov w;
    w.show();
    return a.exec();
}
