#ifndef CALCUATECFAREVENT_H
#define CALCUATECFAREVENT_H

#include "customeventtypes.h"
#include <QWidget>
#include <functional>

using DetectedCFARS = QVector<QPair<quint16,quint16>>;
using DetectedCFARSSmartPtr = std::shared_ptr<DetectedCFARS>;

class CalcuateCFAREvent:public QEvent{
private:
    using AnswerCallback = std::function<void(DetectedCFARSSmartPtr)>;

public:
    CalcuateCFAREvent(quint16 xb, quint16 yb, quint16 xs, quint16 ys, AnswerCallback answer_callback):
        QEvent(convert_custom_event_to_qt_event(CustomEventType::CalculateCFAR)),
        answer_callback(answer_callback),
        xb(xb),
        yb(yb),
        xs(xs),
        ys(ys)
    {
        qRegisterMetaType<DetectedCFARSSmartPtr>("DetectedCFARSSmartPtr");
    }

public:
    AnswerCallback& get_answer_callback(){
        return answer_callback;
    }

        quint16 get_xb() const{
            return xb;
    }

    quint16 get_yb() const{
        return yb;
    }

    quint16 get_xs() const{
        return xs;
    }

    quint16 get_ys() const{
        return ys;
    }
private:
    AnswerCallback answer_callback{};
    quint16 xb;
    quint16 yb;
    quint16 xs;
    quint16 ys;
};


#endif // CALCUATECFAREVENT_H
