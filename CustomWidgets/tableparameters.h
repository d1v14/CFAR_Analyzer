#ifndef TABLEPARAMETERS_H
#define TABLEPARAMETERS_H

#include <QWidget>
#include <optional>
#include <QVBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QDebug>

class TableParametersWidget: public QWidget
{
    Q_OBJECT
public:
    TableParametersWidget(QWidget *parent = nullptr):QWidget(parent){
        initialize_widget();
    }

signals:
    void table_parameters_entered(bool is_valid);

private slots:
    void handle_table_params(){
        if(*get_column_count() < 2 || *get_row_count() < 2)
        {
            emit table_parameters_entered(false);
            QMessageBox::information(0, "Неверные параметры", "Количество строк и столбцов матрицы должно превышать 40");
            return ;
        }
        emit table_parameters_entered(true);
    }

public:
    std::optional<quint16> get_row_count(){
        auto column_count_lineedit = this->findChild<QLineEdit*>("column_count");
        if(Q_UNLIKELY(!column_count_lineedit))
            return std::nullopt;

        return column_count_lineedit->text().toUInt();
    }

    std::optional<quint16> get_column_count(){
        auto row_count_lineedit = this->findChild<QLineEdit*>("row_count");
        if(Q_UNLIKELY(!row_count_lineedit))
            return std::nullopt;

        return row_count_lineedit->text().toUInt();
    }

private:
    void initialize_widget(){
        this->setAttribute(Qt::WA_StyledBackground);
        this->setObjectName("table_parameters_widget");
        auto widget_layout = new QVBoxLayout();
        auto table_params_widget = initialize_table_params();
        widget_layout->addWidget(table_params_widget);

        this->setLayout(widget_layout);
    }

    QWidget* initialize_table_params(){
        auto widget = new QWidget();
        widget->setAttribute(Qt::WA_StyledBackground);
        auto widget_layout = new QVBoxLayout();
        widget->setObjectName("table_params_enter");

        widget_layout->addWidget(new QLabel("Параметры таблицы:"));
        auto table_parameters_layout = new QHBoxLayout();
        table_parameters_layout->addWidget(new QLabel("X:"));

        auto row_count_lineedit = new QLineEdit();
        row_count_lineedit->setObjectName("row_count");
        row_count_lineedit->setPlaceholderText("Количество строк");
        table_parameters_layout->addWidget(row_count_lineedit);

        table_parameters_layout->addSpacing(1);

        table_parameters_layout->addWidget(new QLabel("Y:"));
        auto column_count_lineedit = new QLineEdit();
        column_count_lineedit->setObjectName("column_count");
        column_count_lineedit->setPlaceholderText("Количество столбцов");
        table_parameters_layout->addWidget(column_count_lineedit);

        auto confirm_button = new QPushButton("Принять");
        connect(confirm_button, &QPushButton::clicked, this, &TableParametersWidget::handle_table_params);
        widget_layout->addLayout(table_parameters_layout);
        widget_layout->addWidget(confirm_button);
        widget->setLayout(widget_layout);
        return widget;
    }
};

#endif // TABLEPARAMETERS_H
