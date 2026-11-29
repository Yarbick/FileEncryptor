#include "segments/desktop/objects/MainWindow/MainWindow.h"

#include <QApplication>
#include <QTextStream>
#include <QFile>


int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // Загрузка стилей
    QFile styleFile(":/styles/style.qss");
    if (styleFile.open(QFile::ReadOnly | QFile::Text))
        app.setStyleSheet(QTextStream(&styleFile).readAll());

    MainWindow window;
    window.show();

    return app.exec();
}
