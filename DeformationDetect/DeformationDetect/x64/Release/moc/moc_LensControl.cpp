/****************************************************************************
** Meta object code from reading C++ file 'LensControl.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.9.8)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../LensControl.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'LensControl.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.9.8. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_LensControl_t {
    QByteArrayData data[13];
    char stringdata0[154];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_LensControl_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_LensControl_t qt_meta_stringdata_LensControl = {
    {
QT_MOC_LITERAL(0, 0, 11), // "LensControl"
QT_MOC_LITERAL(1, 12, 19), // "receive_data_signal"
QT_MOC_LITERAL(2, 32, 0), // ""
QT_MOC_LITERAL(3, 33, 25), // "receive_focus_data_signal"
QT_MOC_LITERAL(4, 59, 16), // "open_port_signal"
QT_MOC_LITERAL(5, 76, 8), // "OpenPort"
QT_MOC_LITERAL(6, 85, 8), // "port_num"
QT_MOC_LITERAL(7, 94, 9), // "ClosePort"
QT_MOC_LITERAL(8, 104, 8), // "SendData"
QT_MOC_LITERAL(9, 113, 9), // "send_data"
QT_MOC_LITERAL(10, 123, 10), // "ReciveData"
QT_MOC_LITERAL(11, 134, 9), // "recv_data"
QT_MOC_LITERAL(12, 144, 9) // "read_data"

    },
    "LensControl\0receive_data_signal\0\0"
    "receive_focus_data_signal\0open_port_signal\0"
    "OpenPort\0port_num\0ClosePort\0SendData\0"
    "send_data\0ReciveData\0recv_data\0read_data"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_LensControl[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
       9,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       3,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    1,   59,    2, 0x06 /* Public */,
       3,    1,   62,    2, 0x06 /* Public */,
       4,    1,   65,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       5,    0,   68,    2, 0x0a /* Public */,
       5,    1,   69,    2, 0x0a /* Public */,
       7,    0,   72,    2, 0x0a /* Public */,
       8,    1,   73,    2, 0x0a /* Public */,
      10,    1,   76,    2, 0x0a /* Public */,
      12,    0,   79,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::QString,    2,
    QMetaType::Void, QMetaType::QString,    2,
    QMetaType::Void, QMetaType::Bool,    2,

 // slots: parameters
    QMetaType::Bool,
    QMetaType::Bool, QMetaType::QString,    6,
    QMetaType::Bool,
    QMetaType::Bool, QMetaType::QByteArray,    9,
    QMetaType::Bool, QMetaType::QByteArray,   11,
    QMetaType::Void,

       0        // eod
};

void LensControl::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        LensControl *_t = static_cast<LensControl *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->receive_data_signal((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 1: _t->receive_focus_data_signal((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 2: _t->open_port_signal((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 3: { bool _r = _t->OpenPort();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 4: { bool _r = _t->OpenPort((*reinterpret_cast< QString(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 5: { bool _r = _t->ClosePort();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 6: { bool _r = _t->SendData((*reinterpret_cast< QByteArray(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 7: { bool _r = _t->ReciveData((*reinterpret_cast< QByteArray(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 8: _t->read_data(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            typedef void (LensControl::*_t)(QString );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&LensControl::receive_data_signal)) {
                *result = 0;
                return;
            }
        }
        {
            typedef void (LensControl::*_t)(QString );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&LensControl::receive_focus_data_signal)) {
                *result = 1;
                return;
            }
        }
        {
            typedef void (LensControl::*_t)(bool );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&LensControl::open_port_signal)) {
                *result = 2;
                return;
            }
        }
    }
}

const QMetaObject LensControl::staticMetaObject = {
    { &QObject::staticMetaObject, qt_meta_stringdata_LensControl.data,
      qt_meta_data_LensControl,  qt_static_metacall, nullptr, nullptr}
};


const QMetaObject *LensControl::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *LensControl::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_LensControl.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int LensControl::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 9)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 9;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 9)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 9;
    }
    return _id;
}

// SIGNAL 0
void LensControl::receive_data_signal(QString _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void LensControl::receive_focus_data_signal(QString _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void LensControl::open_port_signal(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
