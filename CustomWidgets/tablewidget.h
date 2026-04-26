#ifndef TABLEWIDGET_H
#define TABLEWIDGET_H

#include <QTableWidget>
#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QDebug>
#include <memory>
#include <QString>
#include "Events/calcuatecfarevent.h"
#include <QTableWidgetItem>

class TableWidget:public QWidget
{
    Q_OBJECT
public:
    TableWidget(QWidget *parent = nullptr):QWidget(parent){
        initialize_widget();
    };

public slots:
    void set_table_data(std::shared_ptr<QVector<float>> data){
        auto table_widget = this->get_table();
        quint16 row_count = table_widget->rowCount();

        quint16 cell_num = 0;
        for(auto data_start = data->begin(), data_end = data->end(); data_start != data_end; data_start++, cell_num++)
        {
            quint16 row_num = cell_num / row_count;
            quint16 column_num = cell_num % row_count;
            table_widget->setItem(row_num,column_num, new QTableWidgetItem(QString::number(*data_start)));
        }
    }

    void set_cfars(DetectedCFARSSmartPtr detected_cfars){
        clear_cfars();
        auto table_widget = get_table();
        for(auto& cfar: *detected_cfars){
            table_widget->item(cfar.first,cfar.second)->setBackground(Qt::red);
        }
    }

public:
    void set_row_count(quint16 row_count){
        auto table_widget = get_table();
        if(Q_UNLIKELY(!table_widget))
            return;
        table_widget->setRowCount(row_count);
    }

    void set_column_count(quint16 column_count){
        auto table_widget = get_table();
        if(Q_UNLIKELY(!table_widget))
            return;
        table_widget->setColumnCount(column_count);
    }


private:
    QTableWidget* get_table(){
        return this->findChild<QTableWidget*>("table_widget");
    }

private:
    void initialize_widget(){
        qRegisterMetaType<std::shared_ptr<QVector<float>>>("std::shared_ptr<QVector<float>>");
        this->setAttribute(Qt::WA_StyledBackground);
        this->setObjectName("table_widget_browser");
        auto main_layout = new QVBoxLayout();
        main_layout->addWidget(new QLabel("Предпросмотр таблицы:"));
        auto table_widget = new QTableWidget();
        table_widget->setObjectName("table_widget");
        main_layout->addWidget(table_widget);
        this->setLayout(main_layout);
    }

    void clear_cfars(){
        auto table_widget = this->get_table();
        for (int row = 0, row_count = table_widget->rowCount(); row < row_count; row++) {
            for (int col = 0, column_count = table_widget->columnCount(); col < column_count; col++) {
                table_widget->item(row,col)->setBackground(QBrush());
            }
        }
    }
};

#endif // TABLEWIDGET_H
