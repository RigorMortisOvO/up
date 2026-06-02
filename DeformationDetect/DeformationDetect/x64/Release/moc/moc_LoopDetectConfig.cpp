/****************************************************************************
** Meta object code from reading C++ file 'LoopDetectConfig.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.9.8)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../LoopDetectConfig.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'LoopDetectConfig.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.9.8. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_LoopDetectConfig_t {
    QByteArrayData data[6];
    char stringdata0[115];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_LoopDetectConfig_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_LoopDetectConfig_t qt_meta_stringdata_LoopDetectConfig = {
    {
QT_MOC_LITERAL(0, 0, 16), // "LoopDetectConfig"
QT_MOC_LITERAL(1, 17, 24), // "start_loop_detect_singal"
QT_MOC_LITERAL(2, 42, 0), // ""
QT_MOC_LITERAL(3, 43, 21), // "on_cancel_btn_clicked"
QT_MOC_LITERAL(4, 65, 22), // "on_confirm_btn_clicked"
QT_MOC_LITERAL(5, 88, 26) // "on_loop_detect_btn_clicked"

    },
    "LoopDetectConfig\0start_loop_detect_singal\0"
    "\0on_cancel_btn_clicked\0on_confirm_btn_clicked\0"
    "on_loop_detect_btn_clicked"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_LoopDetectConfig[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
       4,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    2,   34,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       3,    0,   39,    2, 0x0a /* Public */,
       4,    0,   40,    2, 0x0a /* Public */,
       5,    0,   41,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::Bool, QMetaType::Int,    2,    2,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void LoopDetectConfig::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        LoopDetectConfig *_t = static_cast<LoopDetectConfig *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->start_loop_detect_singal((*reinterpret_cast< bool(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2]))); break;
        case 1: _t->on_cancel_btn_clicked(); break;
        case 2: _t->on_confirm_btn_clicked(); break;
        case 3: _t->on_loop_detect_btn_clicked(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            typedef void (LoopDetectConfig::*_t)(bool , int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&LoopDetectConfig::start_loop_detect_singal)) {
                *result = 0;
                return;
            }
        }
    }
}

const QMetaObject LoopDetectConfig::staticMetaObject = {
    { &QDialog::staticMetaObject, qt_meta_stringdata_LoopDetectConfig.data,
      qt_meta_data_LoopDetectConfig,  qt_static_metacall, nullptr, nullptr}
};


const QMetaObject *LoopDetectConfig::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *LoopDetectConfig::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_LoopDetectConfig.stringdata0))
        return static_cast<void*>(this);
    return QDialog::qt_metacast(_clname);
}

int LoopDetectConfig::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 4)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 4;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 4)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 4;
    }
    return _id;
}

// SIGNAL 0
void LoopDetectConfig::start_loop_detect_singal(bool _t1, int _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
