#ifndef FILEPREVIEWWIDGET_H
#define FILEPREVIEWWIDGET_H

#include <QFile>
#include <QVBoxLayout>
#include <QTextBrowser>
#include <QLabel>
#include <QPushButton>
#include <QHBoxLayout>
#include <QDockWidget>
#include "Events/CreateTablePresentationEvent.h"
#include <QApplication>
#include <QMainWindow>

class FilePreviewWidget: public QWidget
{
    Q_OBJECT

public:
    FilePreviewWidget(QString filename, QWidget* parent=nullptr):QWidget(parent), filename(filename){
        initialize_widget();
        set_widget_to_file(this->filename);
    }

public slots:
    void update_file(QString filename){
        this->filename = std::move(filename);
        set_widget_to_file(this->filename);
    }

private slots:
    void close_widget(){
        auto parent_dockwidget = qobject_cast<QDockWidget*>(this->parentWidget());
        if(parent_dockwidget)
            parent_dockwidget->close();
        else
            this->close();
    }

    void create_table_presentation(){
        auto parent_widget = this->parentWidget();
        for(; parent_widget && !qobject_cast<QMainWindow*>(parent_widget); parent_widget = parent_widget->parentWidget())
            ;

        QApplication::postEvent(parent_widget,new CreateTablePresentationEvent(filename));
    }

private:
    void initialize_widget(){
        this->setAttribute(Qt::WA_StyledBackground);
        auto main_layout = new QVBoxLayout();
        main_layout->setObjectName("main_layout");
        auto update_button = new QPushButton("Обновить");
        connect(update_button, &QPushButton::clicked, this, [this](){this->update_file(this->filename);});
        main_layout->addWidget(update_button);

        auto filename_label_text = "Файл: ";
        auto filename_label = new QLabel(filename_label_text);
//        filename_label->setAlignment(Qt::AlignCenter);
        filename_label->setObjectName("filename");
        main_layout->addWidget(filename_label);

        main_layout->addWidget(new QLabel("Содержимое файла:"));

        auto text_browser = new QTextBrowser(main_layout->widget());
        text_browser->setObjectName("text_browser");
        main_layout->addWidget(text_browser);

        auto buttons_layout = new QHBoxLayout();
        auto accept_button = new QPushButton("Открыть в табличном представлении");
        connect(accept_button, &QPushButton::clicked, this, &FilePreviewWidget::create_table_presentation);

        auto close_button = new QPushButton("Закрыть");
        connect(close_button, &QPushButton::clicked, this, &FilePreviewWidget::close_widget);

        buttons_layout->addWidget(accept_button);
        buttons_layout->addWidget(close_button);
        main_layout->addLayout(buttons_layout);
        this->setLayout(main_layout);
    }


    void set_widget_to_file(const QString& filename){
        fill_file_header(filename);
        fill_file_data(filename);
    }

    void fill_file_header(const QString& filename){
        auto filename_label = this->findChild<QLabel*>("filename");
        if(Q_UNLIKELY(!filename_label))
            return;
        filename_label->setText("Файл: " + filename);
    }

    void fill_file_data(const QString& filename){
        auto file = QFile(filename);
        auto text_browser = this->findChild<QTextBrowser*>("text_browser");
        if(Q_UNLIKELY(!text_browser))
            return;

        file.open(QIODevice::ReadOnly) ? text_browser->setText(file.readAll()) : text_browser->setText("Не удалось открыть файл!" + file.errorString());
    }



private:
    QString filename{};
};

#endif // FILEPREVIEWWIDGET_H
