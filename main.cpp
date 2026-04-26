#include <QApplication>
#include "CustomWidgets/mainwindow.h"
#include <QStyleFactory>

void intialize_style(QApplication& application,std::string_view filename){
    auto a = QString(STYLES_PATH) + filename.data();
    QFile style_file(QString(STYLES_PATH) + filename.data());
    if(style_file.open(QIODevice::ReadOnly)){
        auto a = style_file.readAll();
        application.setStyleSheet(a);
    }
    else
        qDebug() << style_file.errorString();

}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    intialize_style(a,"main_stylesheet.qss");
    MainWindow main_window{};
    return a.exec();
}

