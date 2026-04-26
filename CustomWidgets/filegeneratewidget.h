#ifndef FILEGENERATEWIDGET_H
#define FILEGENERATEWIDGET_H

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
#include <QHBoxLayout>
#include <QLineEdit>
#include <QMessageBox>
class FileGenerateWidget: public QWidget
{
    Q_OBJECT

public:
    FileGenerateWidget(QString filename, QWidget* parent=nullptr):QWidget(parent), filename(filename){
        initialize_widget();
        set_widget_to_file(this->filename);
    }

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

    void generate_values(){
        QFile file(this->filename);
        if(!file.open(QIODevice::WriteOnly))
        {
            QMessageBox::information(0, "Неудача при генерации", "Не удалось открыть файл для записи!");
            return;
        }
        auto values_count_lineedit = get_values_count_lineedit();
        if(Q_UNLIKELY(!values_count_lineedit))
            return;

        bool is_ok{true};
        auto values_count = values_count_lineedit->text().toUInt(&is_ok);
        if(!is_ok)
        {
            QMessageBox::information(0, "Неудача при генерации", "Введите корректное количество значений!");
            return;
        }

        QDataStream stream(&file);
        stream.setFloatingPointPrecision(QDataStream::SinglePrecision);
        for(quint16 value_id = 0; value_id < values_count; value_id++)
            stream << static_cast<float>(value_id);

    }

private:
    QLineEdit* get_values_count_lineedit(){
       return this->findChild<QLineEdit*>("values_count_lineedit");
    }

    void initialize_widget(){
        this->setAttribute(Qt::WA_StyledBackground);
        auto main_layout = new QVBoxLayout();
        main_layout->setObjectName("main_layout");

        auto filename_label_text = "Файл: ";
        auto filename_label = new QLabel(filename_label_text);
        filename_label->setObjectName("filename");
        main_layout->addWidget(filename_label);

        auto horizontal_layout = new QHBoxLayout();
        horizontal_layout->addWidget(new QLabel("Количество значений:"));

        auto values_count_lineedit = new QLineEdit();
        values_count_lineedit->setObjectName("values_count_lineedit");

        horizontal_layout->addWidget(values_count_lineedit);
        horizontal_layout->addStretch(1);

        auto buttons_layout = new QHBoxLayout();
        auto accept_button = new QPushButton("Сгенерировать");
        connect(accept_button, &QPushButton::clicked, this, &FileGenerateWidget::generate_values);

        auto close_button = new QPushButton("Закрыть");
        connect(close_button, &QPushButton::clicked, this, &FileGenerateWidget::close_widget);
        buttons_layout->addWidget(accept_button);
        buttons_layout->addWidget(close_button);

        main_layout->addLayout(horizontal_layout);
        main_layout->addLayout(buttons_layout);
        main_layout->addStretch(1);
        this->setLayout(main_layout);
    }


    void set_widget_to_file(const QString& filename){
        fill_file_header(filename);
    }

    void fill_file_header(const QString& filename){
        auto filename_label = this->findChild<QLabel*>("filename");
        if(Q_UNLIKELY(!filename_label))
            return;
        filename_label->setText("Файл: " + filename);
    }


private:
    QString filename{};
};

#endif // FILEGENERATEWIDGET_H
