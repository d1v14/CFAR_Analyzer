#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "CustomWidgets/custommainwindow.h"
#include <QDebug>
#include <QLabel>
#include <QFileDialog>
#include "filepreviewwidget.h"
#include "Events/CreateTablePresentationEvent.h"
#include "filetablepresentation.h"
#include "filegeneratewidget.h"

class MainWindow: public CustomMainWindow
{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr): CustomMainWindow(parent){
        initialize_user_inteface();
    }


public:
    void customEvent(QEvent *event) override{
        auto custom_event_type = convert_qt_event_to_custom_event(event->type());
        switch (custom_event_type) {
            case CustomEventType::CreateTablePresentation:
            {
                auto create_table_presentation_event = static_cast<CreateTablePresentationEvent*>(event);
                auto file_table_widget = this->findChild<FileTablePresentation*>("Файл в табличном представлении");
                qDebug() << file_table_widget;
                auto& file_path = create_table_presentation_event->get_filename();
                if(Q_UNLIKELY(!file_table_widget))
                {
                    show_status_message(QString("Открыто окно табличного представления файла: %1").arg(file_path));
                    this->add_dockwidget("Файл в табличном представлении", new FileTablePresentation(std::move(file_path)));
                }
                else
                {
                    file_table_widget->update_file(std::move(file_path));
                    show_status_message(QString("Окно табличного представления изменено на файл: %1").arg(file_path));
                }

            }
            break;
        default:
        {

        }

        }
    }

private slots:
    void open_file(){
        auto file_path = QFileDialog::getOpenFileName(this, "Открыть файл...", INPUT_DATA_PATH);
        if(Q_UNLIKELY(file_path.isEmpty()))
            return;

        auto file_previewer = this->findChild<FilePreviewWidget*>("Предпросмотр файла");
        if(Q_UNLIKELY(!file_previewer))
        {
            show_status_message(QString("Открыто окно предпросмотра файла: %1").arg(file_path));
            this->add_dockwidget("Предпросмотр файла", new FilePreviewWidget(std::move(file_path)));
        }
        else
        {
            show_status_message(QString("Окно предпросмотра файла изменено на файл: %1").arg(file_path));
            file_previewer->update_file(std::move(file_path));
        }
    }

    void generate_input_file(){
        auto file_path = QFileDialog::getOpenFileName(this, "Открыть файл...", INPUT_DATA_PATH);
        if(Q_UNLIKELY(file_path.isEmpty()))
            return;

        auto file_generator = this->findChild<FileGenerateWidget*>("Генератор файла");
        if(Q_UNLIKELY(!file_generator))
        {
            show_status_message(QString("Открыто окно генератора файла: %1").arg(file_path));
            this->add_dockwidget("Генератор файла", new FileGenerateWidget(std::move(file_path)));
        }
        else
        {
            show_status_message(QString("Окно генератора файла изменено на файл: %1").arg(file_path));
            file_generator->update_file(std::move(file_path));
        }
    }

private:
    void initialize_user_inteface(){
        initialize_file_menu();
        initialize_main_window();
    }

    void initialize_file_menu(){
       auto menu_action = this->insert_menu_to_menu_bar(0,"Файл");
       auto menu = menu_action->menu();
       auto open_file_action = menu->addAction("Выбрать файл");
       connect(open_file_action,&QAction::triggered,this, &MainWindow::open_file);

       auto generate_open_file = menu->addAction("Сгенерировать входной файл");
       connect(generate_open_file,&QAction::triggered,this, &MainWindow::generate_input_file);

       this->show_menu();
    }

    void initialize_main_window(){
        this->setWindowTitle("Анализ CFAR");
        this->setMinimumSize(1000,1000);
        this->set_introduction_text("Добро пожаловать в приложение для анализа CFAR!");
        this->show();
        this->show_status_message("Успешная инициализация");
    }
};

#endif // MAINWINDOW_H
