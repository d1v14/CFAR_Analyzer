#ifndef WINDOWPARAMS_H
#define WINDOWPARAMS_H

#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLineEdit>
#include <QLineEdit>
#include <QMessageBox>

class WindowParams:public QWidget
{
    Q_OBJECT
public:
    WindowParams(QWidget* parent = nullptr):QWidget(parent){
        initialize_widget();
    };


signals:
    void window_params_entered(bool is_valid);

private slots:
    void handle_window_params(){
        auto xs = get_xs();
        auto ys = get_ys();
        auto xb = get_xb();
        auto yb = get_yb();

        if(!xs || !ys || !xb || !yb || !table_row_count || !table_column_count)
            return;

        if(!(*table_row_count> *xb ) || !(table_column_count > *yb) || !(*xb > *xs) || !(*yb > *ys))
        {
            emit window_params_entered(false);
            QMessageBox::information(0, "Неверные параметры", "Параметры окна должны удовлетворять следующим условиям: Xb > Xs, Yb > Ys, X >> Xb, Y > Yb");
            return ;
        }

        if(*xb%2 == 0 || *yb%2 == 0 || *xs%2 == 0 || *ys%2 == 0)
        {
            emit window_params_entered(false);
            QMessageBox::information(0, "Неверные параметры", "Параметры окна должны быть нечетными");
            return;
        }
        emit window_params_entered(true);
    }


public:
    void set_table_row_count(quint16 row_count){
        this->table_row_count = row_count;
    }

    void set_table_column_count(quint16 column_count){
        this->table_column_count = column_count;
    }

    std::optional<quint16> get_xs(){
        auto xs = this->findChild<QLineEdit*>("xs");
        if(Q_UNLIKELY(!xs))
            return std::nullopt;

        return xs->text().toUInt();
    }

    std::optional<quint16> get_ys(){
        auto ys = this->findChild<QLineEdit*>("ys");
        if(Q_UNLIKELY(!ys))
            return std::nullopt;

        return ys->text().toUInt();
    }

    std::optional<quint16> get_xb(){
        auto xb = this->findChild<QLineEdit*>("xb");
        if(Q_UNLIKELY(!xb))
            return std::nullopt;

        return xb->text().toUInt();
    }

    std::optional<quint16> get_yb(){
        auto yb = this->findChild<QLineEdit*>("yb");
        if(Q_UNLIKELY(!yb))
            return std::nullopt;

        return yb->text().toUInt();
    }

private:
    void initialize_widget(){
        this->setAttribute(Qt::WA_StyledBackground);
        auto widget_layout = new QVBoxLayout();
        this->setObjectName("window_parameters_widget");

        auto xb_yb_layout = new QHBoxLayout();
        xb_yb_layout->addWidget(new QLabel("Xb:"));

        auto xb_lineedit = new QLineEdit();
        xb_lineedit->setObjectName("xb");
        xb_lineedit->setPlaceholderText("Xb");
        xb_yb_layout->addWidget(xb_lineedit);

        xb_yb_layout->addSpacing(1);

        xb_yb_layout->addWidget(new QLabel("Yb:"));

        auto yb_lineedit = new QLineEdit();
        yb_lineedit->setObjectName("yb");
        yb_lineedit->setPlaceholderText("Yb");
        xb_yb_layout->addWidget(yb_lineedit);


        auto xs_ys_layout = new QHBoxLayout();
        xs_ys_layout->addWidget(new QLabel("Xs:"));

        auto xs_lineedit = new QLineEdit();
        xs_lineedit->setObjectName("xs");
        xs_lineedit->setPlaceholderText("Xs");
        xs_ys_layout->addWidget(xs_lineedit);

        xs_ys_layout->addSpacing(1);

        xs_ys_layout->addWidget(new QLabel("Y:"));

        auto ys_lineedit = new QLineEdit();
        ys_lineedit->setObjectName("ys");
        ys_lineedit->setPlaceholderText("Ys");
        xs_ys_layout->addWidget(ys_lineedit);

        auto confirm_button = new QPushButton("Принять");
        connect(confirm_button, &QPushButton::clicked, this, &WindowParams::handle_window_params);

        widget_layout->addWidget(new QLabel("Параметры окна:"));
        widget_layout->addLayout(xb_yb_layout);
        widget_layout->addLayout(xs_ys_layout);
        widget_layout->addWidget(confirm_button);

        this->setLayout(widget_layout);
    }

private:
    std::optional<quint16> table_row_count{std::nullopt};
    std::optional<quint16> table_column_count{std::nullopt};
};

#endif // WINDOWPARAMS_H
