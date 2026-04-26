#ifndef THREADWORKER_H
#define THREADWORKER_H

#include <QObject>
#include <QThread>
#include <QDebug>
#include "Events/calculatevaluesinfileevent.h"
#include "Events/ReadDataFromFileEvent.h"
#include <QFile>
#include <QDataStream>
#include <iostream>
#include <math.h>
#include "Events/calcuatecfarevent.h"


class ThreadWorker: public QObject
{
    Q_OBJECT
public:
    ThreadWorker(QObject *parent = nullptr):QObject(parent){

    };

private:
    class FileCache{
    public:
        using Data = QVector<float>;
        using DataSmartPtr = std::shared_ptr<Data>;

    public:
        FileCache(){
            file_data->reserve(max_file_size);
            sum_table->reserve(max_file_size);
            detected_cfars->reserve(max_file_size);
        };

    public:
        void set_filename(QString filename){
            this->filename = std::move(filename);
            open_file(this->filename);
            if(!is_file_open())
                return;
            this->values_count_in_file = get_values_count_in_file<float>(this->file);
            file_data->resize(this->values_count_in_file);
            this->file_data = read_data_from_file_to_buffer(this->file, this->file_data);
        }

        const QString& get_filename() const{
            return this->filename;
        }

        quint32 get_values_count_in_file() const{
            return this->values_count_in_file;
        }

        bool is_file_open(){
            return this->file.isOpen();
        }

        const DataSmartPtr& get_file_data(){
            return this->file_data;
        }

        bool is_empty() const{
            return this->file_data->isEmpty();
        }


        bool is_table_params_changed(quint16 row_count, quint16 column_count){
            if(this->row_count && this->column_count)
                return this->row_count != row_count || this->column_count != column_count;
            else
                return true;
        }

        void set_table_params(quint16 row_count, quint16 column_count){
            this->row_count = row_count;
            this->column_count = column_count;
            this->sum_table = this->create_sum_table(this->file_data, this->sum_table,row_count,column_count);
        }

        void calculate_sum_table(){
            this->sum_table = this->create_sum_table(this->file_data, this->sum_table,*row_count,*column_count);
        }

        bool is_window_params_changed(quint16 xb, quint16 yb, quint16 xs, quint16 ys) const{
            if(this->xs && this->ys && this->xb && this->yb)
                return this->xs != xs || this->ys != ys || this->yb != yb  || this->xb != xb;
            else
                return true;
        }

        void set_window_params(quint16 xb, quint16 yb, quint16 xs, quint16 ys){
            this->xs = xs;
            this->xb = xb;
            this->ys = ys;
            this->yb = yb;
        }

        void calculate_detected_cfars(){
            this->detected_cfars = run_cfar_analyze(detected_cfars,file_data,sum_table,*this->row_count,*this->column_count, *xb, *yb, *xs, *ys, 0.01);
        }

        const DetectedCFARSSmartPtr& get_detected_cfars() const{
            return this->detected_cfars;
        }

    private:
        void open_file(const QString& filename){
            file.close();
            file.setFileName(filename);
            file.open(QIODevice::ReadOnly);
        }

        template<typename T>
        quint32 get_values_count_in_file(const QFile& file){
            return file.size()/sizeof(T);
        }

        DataSmartPtr& read_data_from_file_to_buffer(QFile& file, DataSmartPtr& buffer){
            file.seek(0);
            QDataStream stream(&file);
            stream.setFloatingPointPrecision(QDataStream::SinglePrecision);
            for(auto& value : *buffer)
                stream >> value;
            return buffer;
        }

        DataSmartPtr& create_sum_table(const DataSmartPtr& file_data, DataSmartPtr& buffer, quint16 row_count, quint16 column_count){
            quint32 sum_table_cols = column_count + 1;
            quint32 sum_table_rows = row_count + 1;
            quint32 sum_table_size = sum_table_cols * sum_table_rows;
            auto& buffer_ref = *buffer;
            buffer_ref.resize(sum_table_size);
            for (quint32 column = 0; column <= column_count; column++)
                buffer_ref[column] = 0.;

            for (quint32 row = 0, row_index = 0; row <= row_count; row++, row_index+=sum_table_cols)
                buffer_ref[row_index] = 0.;

            for (quint16 row = 0; row < row_count; row++) {
                float row_sum = 0.;
                for (quint16 column = 0; column < column_count; column++) {
                    quint32 data_index = static_cast<quint32>(row * column_count + column);
                    row_sum += file_data->at(data_index);
                    quint32 integral_sum_index = static_cast<quint32>(((row + 1) * sum_table_cols ) + (column + 1));
                    buffer_ref[integral_sum_index] = buffer_ref[row * sum_table_cols + (column + 1)] + row_sum;
                }
            }
            return buffer;
        }

        float calculate_window_sum(quint16 x1, quint16 y1, quint16 x2, quint16 y2, quint16 column_count, const DataSmartPtr& sum_table_ptr) const {
                quint32 sum_table_column_count = column_count + 1;
                auto &sum_table = *sum_table_ptr;
                float right_lower = sum_table[(y2 + 1) * sum_table_column_count + (x2 + 1)];
                float left_lower = sum_table[y1 * sum_table_column_count + (x2 + 1)];
                float right_upper = sum_table[(y2 + 1) * sum_table_column_count + x1];
                float left_upper = sum_table[y1 * sum_table_column_count + x1];

                return right_lower - left_lower - right_upper + left_upper;
        }

        DetectedCFARSSmartPtr& run_cfar_analyze(DetectedCFARSSmartPtr& buffer, const DataSmartPtr& file_data, const DataSmartPtr& sum_table, quint16 row_count, quint16 column_count, quint16 xb, quint16 yb, quint16 xs, quint16 ys, float err_proba){
            buffer->clear();
            quint16 half_widht_b = xb / 2;
            quint16 half_height_b = yb / 2;
            quint16 half_width_s = xs / 2;
            quint16 half_height_s = ys / 2;

            quint32 sq = xb * yb - xs * ys;
            float Th = std::pow(1. / err_proba, 1. / static_cast<float>(sq)) - 1.;

            for (quint16 row = half_height_b; row < row_count - half_height_b; row++) {
                for (quint16 column = half_widht_b; column < column_count - column; column++) {
                    quint16 x1b = column - half_widht_b, x2b = column + half_widht_b;
                    quint16 y1b = row - half_height_b, y2b = row + half_height_b;
                    float sum_big_window = calculate_window_sum(x1b, y1b, x2b, y2b,column_count,sum_table);

                    quint16 x1s = column - half_width_s, x2s = column + half_width_s;
                    quint16 y1s = row - half_height_s, y2s = row + half_height_s;
                    float sun_small_window = calculate_window_sum(x1s, y1s, x2s, y2s,column_count,sum_table);

                    quint32 center_cell = static_cast<quint32>(row) * column_count + column;
                    float V = file_data->at(center_cell);

                    float threshold = (sum_big_window - sun_small_window) * Th;
                    if (V > threshold)
                        buffer->append({row, column});
                }
            }
            return buffer;
        }

        void print_data(quint16 row_count, quint16 column_count, Data& buffer){
            for (quint16 row = 0; row < row_count; row++) {
                for (quint16 column = 0; column < column_count; column++) {
                    std::cout << buffer.at(column + (row * column_count)) << " ";
                }
                std::cout << std::endl;
            }
        }

    private:
        static constexpr quint32 max_file_size{std::numeric_limits<uint16_t>::max()};

    private:
        QString filename{};
        QFile file{};
        quint32 values_count_in_file{};
        DataSmartPtr file_data{std::make_shared<Data>()};

        std::optional<quint16> row_count{std::nullopt};
        std::optional<quint16> column_count{std::nullopt};
        DataSmartPtr sum_table{std::make_shared<Data>()};

        std::optional<quint16> xb{std::nullopt};
        std::optional<quint16> yb{std::nullopt};
        std::optional<quint16> xs{std::nullopt};
        std::optional<quint16> ys{std::nullopt};

        DetectedCFARSSmartPtr detected_cfars{std::make_shared<DetectedCFARS>()};
    };

private:
    void customEvent(QEvent *event) override{
        static FileCache file_info_cached{};
        auto custom_event_type = convert_qt_event_to_custom_event(event->type());
        switch (custom_event_type) {
            case CustomEventType::CalculateValuesInFile:
            {
                auto calculate_values_in_file_event = static_cast<CalculateValuesInFileEvent*>(event);
                auto& filename = calculate_values_in_file_event->get_filename();
                if(file_info_cached.get_filename() != filename)
                {
                    file_info_cached.set_filename(std::move(filename));
                    if(!file_info_cached.is_file_open())
                        return;
                }

                calculate_values_in_file_event->get_answer_callback()(file_info_cached.get_values_count_in_file());
            }
            break;

            case CustomEventType::ReadDataFromFile:
            {
                auto read_data_from_file_event = static_cast<ReadDataFromFileEvent*>(event);
                if(!file_info_cached.is_file_open())
                    return;

                auto row_count = read_data_from_file_event->get_row_count();
                auto column_count = read_data_from_file_event->get_column_count();

                if(file_info_cached.is_table_params_changed(row_count,column_count))
                {
                    file_info_cached.set_table_params(row_count,column_count);
                    file_info_cached.calculate_sum_table();
                }

                read_data_from_file_event->get_answer_callback()(file_info_cached.get_file_data());
            }
            break;

            case CustomEventType::CalculateCFAR:
            {
                auto calculate_cfar_event = static_cast<CalcuateCFAREvent*>(event);
                if(!file_info_cached.is_file_open())
                    return;

                if(file_info_cached.is_empty())
                    return;

                auto xb = calculate_cfar_event->get_xb();
                auto yb = calculate_cfar_event->get_yb();
                auto xs = calculate_cfar_event->get_xs();
                auto ys = calculate_cfar_event->get_ys();

                if(file_info_cached.is_window_params_changed(xb,yb,xs,ys))
                {
                    file_info_cached.set_window_params(xb,yb,xs,ys);
                    file_info_cached.calculate_detected_cfars();
                }

                qDebug() << "CFARs count" << file_info_cached.get_detected_cfars()->size();
                calculate_cfar_event->get_answer_callback()(file_info_cached.get_detected_cfars());
            }
            break;

            default:{

            }
        }
    }
};

#endif // THREADWORKER_H
