#ifndef READDATAFROMFILEEVENT_H
#define READDATAFROMFILEEVENT_H


#include <QEvent>
#include "customeventtypes.h"
#include <QString>
#include <functional>
#include <memory>

class ReadDataFromFileEvent: public QEvent{
private:
    using AnswerCallback = std::function<void(std::shared_ptr<QVector<float>>)>;

public:
    ReadDataFromFileEvent(quint16 row_count, quint16 column_count, AnswerCallback answer_callback):QEvent(convert_custom_event_to_qt_event(CustomEventType::ReadDataFromFile)),row_count(row_count), column_count(column_count), answer_callback(answer_callback){

    }

public:
    AnswerCallback& get_answer_callback(){
        return answer_callback;
    }


    quint16 get_row_count(){
        return row_count;
    }

    quint16 get_column_count(){
        return column_count;
    }

private:
    quint16 row_count{};
    quint16 column_count{};
    AnswerCallback answer_callback{};
};

#endif // READDATAFROMFILEEVENT_H
