#ifndef CUSTOMDOCKWIDGET_H
#define CUSTOMDOCKWIDGET_H

#include <QDockWidget>
#include <string_view>

class CustomDockWidget: public QDockWidget
{
public:
    CustomDockWidget(std::string_view dockwidget_name, QWidget* underlying_widget, QWidget* parent = nullptr): QDockWidget(dockwidget_name.data(),parent){
        underlying_widget->setObjectName(dockwidget_name.data());
        underlying_widget->setParent(this);
        this->setWidget(underlying_widget);
        this->setWindowTitle(dockwidget_name.data());
        this->setObjectName(QString(dockwidget_name.data()) + "_dockwidget");
    }
};

#endif // CUSTOMDOCKWIDGET_H
