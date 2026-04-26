#ifndef FILETABLEPRESENTATION_H
#define FILETABLEPRESENTATION_H

#include <QTableWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QFile>
#include "Thread/backgroundthread.h"
#include <QApplication>
#include "Events/calculatevaluesinfileevent.h"
#include "Events/ReadDataFromFileEvent.h"
#include "Events/calcuatecfarevent.h"
#include <QHBoxLayout>
#include <QPushButton>
#include <QLineEdit>
#include "tableparameters.h"
#include "tablewidget.h"
#include "windowparams.h"

class FileTablePresentation: public QWidget
{
    Q_OBJECT
public:
    FileTablePresentation(QString filename, QWidget * parent = nullptr): QWidget(parent), filename(std::move(filename)){
        initialize_widget();
        set_widget_to_file(this->filename);
    };


public:
    void update_file(QString filename){
        this->filename = std::move(filename);
        set_widget_to_file(this->filename);
    }

private slots:
    void fill_file_data(){
        QApplication::postEvent(&BackgroundThread::get_thread().get_thread_worker(),
                                new CalculateValuesInFileEvent(filename,[this](quint16 values_count){ QMetaObject::invokeMethod(this, "set_file_values_count", Q_ARG(quint16,values_count));}));
    }

    void set_file_values_count(quint16 values_count){
        auto values_label = this->findChild<QLabel*>("values_count");
        if(Q_UNLIKELY(!values_label))
            return;
        values_label->setText(QString("Значений в файле: %1").arg(values_count));
        auto table_parameters = this->get_table_parameters_widget();
        if(Q_UNLIKELY(!table_parameters))
            return ;

        if(!values_count){
            emit table_parameters->table_parameters_entered(false);
            table_parameters->hide();
            return;
        }
        table_parameters->show();
    }

    void window_parameters_entered(bool is_valid){

        auto window_params_widget = get_window_parameters_widget();
        if(Q_UNLIKELY(!window_params_widget))
            return;

        auto start_calculate_button = get_calculate_button();
        if(Q_UNLIKELY(!start_calculate_button))
            return;

        if(!is_valid){
            start_calculate_button->hide();
            return;
        }
        start_calculate_button->show();
    }

    void table_parameters_entered(bool is_valid){
        auto table_params_widget = get_table_parameters_widget();
        if(Q_UNLIKELY(!table_params_widget))
            return;

        auto table_widget = get_table_widget();
        if(Q_UNLIKELY(!table_widget))
            return ;

        auto window_params_widget = get_window_parameters_widget();
        if(Q_UNLIKELY(!window_params_widget))
            return;

        if(!is_valid){
            window_params_widget->hide();
            table_widget->hide();
            emit window_params_widget->window_params_entered(false);
            return;
        }


        auto table_row_count = *table_params_widget->get_row_count();
        auto table_column_count = *table_params_widget->get_column_count();

        table_widget->set_row_count(table_row_count);
        table_widget->set_column_count(table_column_count);
        table_widget->show();

        window_params_widget->set_table_row_count(table_row_count);
        window_params_widget->set_table_column_count(table_column_count);

        window_params_widget->show();

        QApplication::postEvent(&BackgroundThread::get_thread().get_thread_worker(),
                                new ReadDataFromFileEvent(table_row_count,table_column_count,[table_widget](std::shared_ptr<QVector<float>> data){
                                    QMetaObject::invokeMethod(table_widget, "set_table_data", Q_ARG(std::shared_ptr<QVector<float>>,std::move(data)));}));

    }


    void start_table_calculation(){

        auto window_params_widget = get_window_parameters_widget();
        if(Q_UNLIKELY(!window_params_widget))
            return;

        auto xb = *window_params_widget->get_xb();
        auto yb = *window_params_widget->get_yb();
        auto xs = *window_params_widget->get_xs();
        auto ys = *window_params_widget->get_ys();


        auto table_widget = get_table_widget();
        if(Q_UNLIKELY(!table_widget))
            return ;

        QApplication::postEvent(&BackgroundThread::get_thread().get_thread_worker(),
                                new CalcuateCFAREvent(xb,yb,xs,ys,[table_widget](DetectedCFARSSmartPtr data){
                                    QMetaObject::invokeMethod(table_widget, "set_cfars", Q_ARG(DetectedCFARSSmartPtr,std::move(data)));}));
    }

private:
    void initialize_widget(){
        this->setAttribute(Qt::WA_StyledBackground);
        auto main_layout = new QVBoxLayout();
        main_layout->setObjectName("main_layout");
        auto file_read_widget = intialize_file_read_widget();
        main_layout->addWidget(file_read_widget);

        auto table_params_widget =initialize_table_params_widget();
        table_params_widget->hide();
        main_layout->addWidget(table_params_widget);

        auto window_params_widget = initialize_window_params_widget();
        window_params_widget->hide();
        main_layout->addWidget(window_params_widget);

        auto table_widget = initialize_table_widget();
        main_layout->addWidget(table_widget);
        table_widget->hide();

        auto calculate_button = initialize_calculate_start_pushbutton();
        main_layout->addWidget(calculate_button);
        calculate_button->hide();

        main_layout->addStretch(1);
        this->setLayout(main_layout);
    }


    QWidget* intialize_file_read_widget(){
        auto widget = new QWidget();
        auto main_layout = new QVBoxLayout();
        auto filename_label_text = "Файл: ";
        auto filename_label = new QLabel(filename_label_text);
        filename_label->setObjectName("filename");
        main_layout->addWidget(filename_label);
        auto values_count_label = new QLabel("Значений в файле: ");
        values_count_label->setObjectName("values_count");

        auto read_values_count_button = new QPushButton("Считать количество значений");
        connect(read_values_count_button, &QPushButton::clicked, this, &FileTablePresentation::fill_file_data);
        main_layout->addWidget(values_count_label);
        main_layout->addWidget(read_values_count_button);
        widget->setLayout(main_layout);
        return widget;
    }

    TableParametersWidget* initialize_table_params_widget(){
        auto table_parameters = new TableParametersWidget();
        connect(table_parameters, &TableParametersWidget::table_parameters_entered, this, &FileTablePresentation::table_parameters_entered);
        return table_parameters;
    }

    WindowParams* initialize_window_params_widget(){
        auto window_params = new WindowParams();
        connect(window_params, &WindowParams::window_params_entered, this, &FileTablePresentation::window_parameters_entered);
        return window_params;
    }


    TableWidget* initialize_table_widget(){
        auto table_widget = new TableWidget();
        return table_widget;
    }

    QPushButton* initialize_calculate_start_pushbutton(){
        auto push_button = new QPushButton("Выполнить проверку CFAR для заданных значений:");
        push_button->setObjectName("start_calculate_button");
        connect(push_button, &QPushButton::clicked, this, &FileTablePresentation::start_table_calculation);
        return push_button;
    }

    TableWidget* get_table_widget(){
        return this->findChild<TableWidget*>("table_widget_browser");
    }

    TableParametersWidget* get_table_parameters_widget(){
        return this->findChild<TableParametersWidget*>("table_parameters_widget");
    }

    WindowParams* get_window_parameters_widget(){
        return this->findChild<WindowParams*>("window_parameters_widget");
    }

    QPushButton* get_calculate_button(){
        return this->findChild<QPushButton*>("start_calculate_button");
    }


    void set_widget_to_file(const QString& filename){
        fill_file_header(filename);
        hide_all();
    }

    void fill_file_header(const QString& filename){
        auto filename_label = this->findChild<QLabel*>("filename");
        if(Q_UNLIKELY(!filename_label))
            return;
        filename_label->setText("Файл: " + filename);
    }

    void hide_all(){
        set_file_values_count(0);
    }

private:
    QString filename{};
};

#endif // FILETABLEPRESENTATION_H
