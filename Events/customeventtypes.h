#ifndef CUSTOMEVENTTYPES_H
#define CUSTOMEVENTTYPES_H
#include <QEvent>
#include <type_traits>

using qt_event_underlying_type = std::underlying_type_t<QEvent::Type>;
enum class CustomEventType: qt_event_underlying_type{
    CreateTablePresentation = QEvent::Type::User+1,
    CalculateValuesInFile,
    ReadDataFromFile,
    CalculateCFAR
};

inline QEvent::Type convert_custom_event_to_qt_event(CustomEventType event_type){
    return static_cast<QEvent::Type>(static_cast<qt_event_underlying_type>(event_type));
}

inline CustomEventType convert_qt_event_to_custom_event(QEvent::Type event_type){
    return static_cast<CustomEventType>(static_cast<qt_event_underlying_type>(event_type));
}
#endif // CUSTOMEVENTTYPES_H
