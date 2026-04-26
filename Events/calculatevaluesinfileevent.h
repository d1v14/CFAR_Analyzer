#ifndef CALCULATEVALUESINFILEEVENT_H
#define CALCULATEVALUESINFILEEVENT_H

#include "customeventtypes.h"
#include <QWidget>
#include <functional>

class CalculateValuesInFileEvent:public QEvent{
private:
    using AnswerCallback = std::function<void(quint16)>;

public:
    CalculateValuesInFileEvent(const QString& filename, AnswerCallback answer_callback):QEvent(convert_custom_event_to_qt_event(CustomEventType::CalculateValuesInFile)),filename(filename), answer_callback(answer_callback){

    }

public:
    const QString& get_filename(){
        return filename;
    }

    AnswerCallback& get_answer_callback(){
        return answer_callback;
    }

private:
    QString filename{};
    AnswerCallback answer_callback{};
};

#endif // CALCULATEVALUESINFILEEVENT_H
