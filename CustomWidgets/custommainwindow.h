#ifndef CUSTOMMAINWINDOW_H
#define CUSTOMMAINWINDOW_H

#include <QMainWindow>
#include <string_view>
#include <QMenuBar>
#include <QStatusBar>
#include "customdockwidget.h"
#include <QLabel>
#include <QDebug>

class CustomMainWindow: public QMainWindow
{
    Q_OBJECT
public:
    CustomMainWindow(QWidget *parent = nullptr):QMainWindow(parent){
        add_menu_to_menu_bar(dockwidget_menu_name);
    };
    ~CustomMainWindow() = default;

private slots:
    void handle_window_view(){
        auto dock_widgets = this->findChildren<QDockWidget*>();
        auto visible_docs = std::count_if(dock_widgets.begin(),dock_widgets.end(),[](QDockWidget* dock){ return dock->isVisible();});
        auto introduction_label = this->findChild<QLabel*>("introduction_label");
        if(Q_UNLIKELY(!introduction_label))
            return ;
        visible_docs > 1 ? introduction_label->hide() : introduction_label->show();
    }

public:
    QAction* add_button_to_menu_bar(std::string_view button_name){
        auto menu_bar = this->menuBar();
        auto new_button = new QAction(button_name.data(),menu_bar);
        new_button->setObjectName(button_name.data());
        menu_bar->addAction(new_button);
        return new_button;
    }

    QAction* add_menu_to_menu_bar(std::string_view menu_name){
        auto menu_bar = this->menuBar();
        auto new_menu = new QMenu(menu_name.data(), menu_bar);
        new_menu->setObjectName(menu_name.data());
        auto menu_action = menu_bar->addMenu(new_menu);
        return menu_action;
    }

    QAction* insert_menu_to_menu_bar(quint8 index, std::string_view menu_name){
        auto menu_bar = this->menuBar();
        auto new_menu = new QMenu(menu_name.data(), menu_bar);
        new_menu->setObjectName(menu_name.data());
        auto menu_bar_actions = menu_bar->actions();
        QAction* menu_action{nullptr};
        if(index > menu_bar_actions.size())
            menu_action = menu_bar->insertMenu(menu_bar_actions.last(), new_menu);
        else
            menu_action = menu_bar->insertMenu(menu_bar_actions.at(0), new_menu);

        return menu_action;
    }

    QDockWidget* add_dockwidget(std::string_view dockwidget_name, QWidget* widget, Qt::DockWidgetArea dockwidget_area){
        auto dock_widget = new CustomDockWidget(dockwidget_name, widget,this);
        connect(dock_widget, &QDockWidget::visibilityChanged, this, &CustomMainWindow::handle_window_view);
        auto dock_widget_menu = this->findChild<QMenu*>(dockwidget_menu_name.data());
        if(Q_UNLIKELY(!dock_widget_menu))
            return nullptr;

        dock_widget_menu->addAction(dock_widget->toggleViewAction());

        this->addDockWidget(dockwidget_area,dock_widget);
        return dock_widget;
    }

    QDockWidget* add_dockwidget(std::string_view dockwidget_name, QWidget* widget)
    {
        static CustomDockWidget* last_dockwidget{nullptr};
        auto dock_widget = new CustomDockWidget(dockwidget_name, widget,this);
        connect(dock_widget, &QDockWidget::visibilityChanged, this, &CustomMainWindow::handle_window_view);
        auto dock_widget_menu = this->findChild<QMenu*>(dockwidget_menu_name.data());
        if(Q_UNLIKELY(!dock_widget_menu))
            return nullptr;

        dock_widget_menu->addAction(dock_widget->toggleViewAction());

        if(!last_dockwidget)
            this->addDockWidget(Qt::DockWidgetArea::LeftDockWidgetArea,dock_widget);
        else
            splitDockWidget(last_dockwidget, dock_widget, Qt::Horizontal);

        last_dockwidget = dock_widget;
        return dock_widget;
    }

    void show_menu(){
        this->menuBar()->show();
    }

    void hide_menu(){
        this->menuBar()->hide();
    }

    void show_status_bar(){
        this->statusBar()->show();
    }

    void hide_status_bar(){
        this->statusBar()->hide();
    }

    void show_status_message(const QString& message){
        this->statusBar()->showMessage(message);
    }

    void set_introduction_text(std::string_view introduction_text){
        auto introduction_label = new QLabel(introduction_text.data(),this);
        introduction_label->setObjectName("introduction_label");
        introduction_label->setAlignment(Qt::AlignCenter);
        this->setCentralWidget(introduction_label);
    }

private:
    static constexpr std::string_view dockwidget_menu_name{"Окна"};
};

#endif // CUSTOMMAINWINDOW_H
