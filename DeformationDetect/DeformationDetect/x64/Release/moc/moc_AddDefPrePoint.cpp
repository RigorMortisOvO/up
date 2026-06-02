/****************************************************************************
** Meta object code from reading C++ file 'AddDefPrePoint.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.9.8)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../AddDefPrePoint.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'AddDefPrePoint.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.9.8. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_MyButton_t {
    QByteArrayData data[1];
    char stringdata0[9];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_MyButton_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_MyButton_t qt_meta_stringdata_MyButton = {
    {
QT_MOC_LITERAL(0, 0, 8) // "MyButton"

    },
    "MyButton"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_MyButton[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
       0,    0, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

       0        // eod
};

void MyButton::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    Q_UNUSED(_o);
    Q_UNUSED(_id);
    Q_UNUSED(_c);
    Q_UNUSED(_a);
}

const QMetaObject MyButton::staticMetaObject = {
    { &QPushButton::staticMetaObject, qt_meta_stringdata_MyButton.data,
      qt_meta_data_MyButton,  qt_static_metacall, nullptr, nullptr}
};


const QMetaObject *MyButton::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *MyButton::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_MyButton.stringdata0))
        return static_cast<void*>(this);
    return QPushButton::qt_metacast(_clname);
}

int MyButton::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QPushButton::qt_metacall(_c, _id, _a);
    return _id;
}
struct qt_meta_stringdata_AddDefPrePoint_t {
    QByteArrayData data[30];
    char stringdata0[659];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_AddDefPrePoint_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_AddDefPrePoint_t qt_meta_stringdata_AddDefPrePoint = {
    {
QT_MOC_LITERAL(0, 0, 14), // "AddDefPrePoint"
QT_MOC_LITERAL(1, 15, 21), // "add_curise_data_sinal"
QT_MOC_LITERAL(2, 37, 0), // ""
QT_MOC_LITERAL(3, 38, 21), // "reconnect_lens_signal"
QT_MOC_LITERAL(4, 60, 19), // "reconnect_yt_signal"
QT_MOC_LITERAL(5, 80, 22), // "on_confirm_btn_clicked"
QT_MOC_LITERAL(6, 103, 21), // "on_cancel_btn_clicked"
QT_MOC_LITERAL(7, 125, 30), // "on_open_focus_port_btn_clicked"
QT_MOC_LITERAL(8, 156, 27), // "on_focus_preset_btn_clicked"
QT_MOC_LITERAL(9, 184, 26), // "on_focus_invok_btn_clicked"
QT_MOC_LITERAL(10, 211, 27), // "on_focus_delete_btn_clicked"
QT_MOC_LITERAL(11, 239, 25), // "on_read_focus_btn_clicked"
QT_MOC_LITERAL(12, 265, 24), // "on_set_focus_btn_clicked"
QT_MOC_LITERAL(13, 290, 24), // "on_read_zoom_btn_clicked"
QT_MOC_LITERAL(14, 315, 23), // "on_set_zoom_btn_clicked"
QT_MOC_LITERAL(15, 339, 17), // "receive_data_slot"
QT_MOC_LITERAL(16, 357, 9), // "recv_data"
QT_MOC_LITERAL(17, 367, 26), // "on_open_ytport_btn_clicked"
QT_MOC_LITERAL(18, 394, 24), // "on_yt_preset_btn_clicked"
QT_MOC_LITERAL(19, 419, 24), // "on_yt_invoke_btn_clicked"
QT_MOC_LITERAL(20, 444, 24), // "on_yt_delete_btn_clicked"
QT_MOC_LITERAL(21, 469, 27), // "on_read_ytpitch_btn_clicked"
QT_MOC_LITERAL(22, 497, 26), // "on_set_ytpitch_btn_clicked"
QT_MOC_LITERAL(23, 524, 27), // "on_read_ytlevel_btn_clicked"
QT_MOC_LITERAL(24, 552, 26), // "on_set_ytlevel_btn_clicked"
QT_MOC_LITERAL(25, 579, 25), // "on_start_test_btn_clicked"
QT_MOC_LITERAL(26, 605, 14), // "open_lens_port"
QT_MOC_LITERAL(27, 620, 9), // "open_flag"
QT_MOC_LITERAL(28, 630, 12), // "open_yt_port"
QT_MOC_LITERAL(29, 643, 15) // "receive_yt_slot"

    },
    "AddDefPrePoint\0add_curise_data_sinal\0"
    "\0reconnect_lens_signal\0reconnect_yt_signal\0"
    "on_confirm_btn_clicked\0on_cancel_btn_clicked\0"
    "on_open_focus_port_btn_clicked\0"
    "on_focus_preset_btn_clicked\0"
    "on_focus_invok_btn_clicked\0"
    "on_focus_delete_btn_clicked\0"
    "on_read_focus_btn_clicked\0"
    "on_set_focus_btn_clicked\0"
    "on_read_zoom_btn_clicked\0"
    "on_set_zoom_btn_clicked\0receive_data_slot\0"
    "recv_data\0on_open_ytport_btn_clicked\0"
    "on_yt_preset_btn_clicked\0"
    "on_yt_invoke_btn_clicked\0"
    "on_yt_delete_btn_clicked\0"
    "on_read_ytpitch_btn_clicked\0"
    "on_set_ytpitch_btn_clicked\0"
    "on_read_ytlevel_btn_clicked\0"
    "on_set_ytlevel_btn_clicked\0"
    "on_start_test_btn_clicked\0open_lens_port\0"
    "open_flag\0open_yt_port\0receive_yt_slot"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_AddDefPrePoint[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
      26,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       3,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    3,  144,    2, 0x06 /* Public */,
       3,    1,  151,    2, 0x06 /* Public */,
       4,    1,  154,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       5,    0,  157,    2, 0x0a /* Public */,
       6,    0,  158,    2, 0x0a /* Public */,
       7,    0,  159,    2, 0x0a /* Public */,
       8,    0,  160,    2, 0x0a /* Public */,
       9,    0,  161,    2, 0x0a /* Public */,
      10,    0,  162,    2, 0x0a /* Public */,
      11,    0,  163,    2, 0x0a /* Public */,
      12,    0,  164,    2, 0x0a /* Public */,
      13,    0,  165,    2, 0x0a /* Public */,
      14,    0,  166,    2, 0x0a /* Public */,
      15,    1,  167,    2, 0x0a /* Public */,
      17,    0,  170,    2, 0x0a /* Public */,
      18,    0,  171,    2, 0x0a /* Public */,
      19,    0,  172,    2, 0x0a /* Public */,
      20,    0,  173,    2, 0x0a /* Public */,
      21,    0,  174,    2, 0x0a /* Public */,
      22,    0,  175,    2, 0x0a /* Public */,
      23,    0,  176,    2, 0x0a /* Public */,
      24,    0,  177,    2, 0x0a /* Public */,
      25,    0,  178,    2, 0x0a /* Public */,
      26,    1,  179,    2, 0x0a /* Public */,
      28,    1,  182,    2, 0x0a /* Public */,
      29,    1,  185,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::QString,    2,    2,    2,
    QMetaType::Void, QMetaType::QString,    2,
    QMetaType::Void, QMetaType::QString,    2,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,   16,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Bool, QMetaType::Bool,   27,
    QMetaType::Bool, QMetaType::Bool,   27,
    QMetaType::Void, QMetaType::QString,   16,

       0        // eod
};

void AddDefPrePoint::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        AddDefPrePoint *_t = static_cast<AddDefPrePoint *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->add_curise_data_sinal((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< QString(*)>(_a[2])),(*reinterpret_cast< QString(*)>(_a[3]))); break;
        case 1: _t->reconnect_lens_signal((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 2: _t->reconnect_yt_signal((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 3: _t->on_confirm_btn_clicked(); break;
        case 4: _t->on_cancel_btn_clicked(); break;
        case 5: _t->on_open_focus_port_btn_clicked(); break;
        case 6: _t->on_focus_preset_btn_clicked(); break;
        case 7: _t->on_focus_invok_btn_clicked(); break;
        case 8: _t->on_focus_delete_btn_clicked(); break;
        case 9: _t->on_read_focus_btn_clicked(); break;
        case 10: _t->on_set_focus_btn_clicked(); break;
        case 11: _t->on_read_zoom_btn_clicked(); break;
        case 12: _t->on_set_zoom_btn_clicked(); break;
        case 13: _t->receive_data_slot((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 14: _t->on_open_ytport_btn_clicked(); break;
        case 15: _t->on_yt_preset_btn_clicked(); break;
        case 16: _t->on_yt_invoke_btn_clicked(); break;
        case 17: _t->on_yt_delete_btn_clicked(); break;
        case 18: _t->on_read_ytpitch_btn_clicked(); break;
        case 19: _t->on_set_ytpitch_btn_clicked(); break;
        case 20: _t->on_read_ytlevel_btn_clicked(); break;
        case 21: _t->on_set_ytlevel_btn_clicked(); break;
        case 22: _t->on_start_test_btn_clicked(); break;
        case 23: { bool _r = _t->open_lens_port((*reinterpret_cast< bool(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 24: { bool _r = _t->open_yt_port((*reinterpret_cast< bool(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 25: _t->receive_yt_slot((*reinterpret_cast< QString(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            typedef void (AddDefPrePoint::*_t)(QString , QString , QString );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&AddDefPrePoint::add_curise_data_sinal)) {
                *result = 0;
                return;
            }
        }
        {
            typedef void (AddDefPrePoint::*_t)(QString );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&AddDefPrePoint::reconnect_lens_signal)) {
                *result = 1;
                return;
            }
        }
        {
            typedef void (AddDefPrePoint::*_t)(QString );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&AddDefPrePoint::reconnect_yt_signal)) {
                *result = 2;
                return;
            }
        }
    }
}

const QMetaObject AddDefPrePoint::staticMetaObject = {
    { &QDialog::staticMetaObject, qt_meta_stringdata_AddDefPrePoint.data,
      qt_meta_data_AddDefPrePoint,  qt_static_metacall, nullptr, nullptr}
};


const QMetaObject *AddDefPrePoint::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AddDefPrePoint::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_AddDefPrePoint.stringdata0))
        return static_cast<void*>(this);
    return QDialog::qt_metacast(_clname);
}

int AddDefPrePoint::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 26)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 26;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 26)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 26;
    }
    return _id;
}

// SIGNAL 0
void AddDefPrePoint::add_curise_data_sinal(QString _t1, QString _t2, QString _t3)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void AddDefPrePoint::reconnect_lens_signal(QString _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void AddDefPrePoint::reconnect_yt_signal(QString _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
