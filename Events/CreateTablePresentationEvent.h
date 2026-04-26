#ifndef CREATETABLEPRESENTATIONEVENT_H
#define CREATETABLEPRESENTATIONEVENT_H

#include <QEvent>
#include "customeventtypes.h"
#include <QString>

class CreateTablePresentationEvent: public QEvent{
public:
    CreateTablePresentationEvent(const QString& filename):QEvent(convert_custom_event_to_qt_event(CustomEventType::CreateTablePresentation)),filename(filename){

    }

    QString& get_filename(){
        return filename;
    }

private:
    QString filename{};
};


#endif // CREATETABLEPRESENTATIONEVENT_H
