/****************************************************************************
** Meta object code from reading C++ file 'AddRegion.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.9.8)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../AddRegion.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'AddRegion.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.9.8. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_AddRegion_t {
    QByteArrayData data[6];
    char stringdata0[124];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_AddRegion_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_AddRegion_t qt_meta_stringdata_AddRegion = {
    {
QT_MOC_LITERAL(0, 0, 9), // "AddRegion"
QT_MOC_LITERAL(1, 10, 43), // "start_close_add_region_detect..."
QT_MOC_LITERAL(2, 54, 0), // ""
QT_MOC_LITERAL(3, 55, 23), // "add_child_region_signal"
QT_MOC_LITERAL(4, 79, 22), // "on_confrim_btn_clicked"
QT_MOC_LITERAL(5, 102, 21) // "on_cancel_btn_clicked"

    },
    "AddRegion\0start_close_add_region_detect_thread_signal\0"
    "\0add_child_region_signal\0"
    "on_confrim_btn_clicked\0on_cancel_btn_clicked"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_AddRegion[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
       4,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       2,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   34,    2, 0x06 /* Public */,
       3,    1,   35,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       4,    0,   38,    2, 0x0a /* Public */,
       5,    0,   39,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,    2,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void AddRegion::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        AddRegion *_t = static_cast<AddRegion *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->start_close_add_region_detect_thread_signal(); break;
        case 1: _t->add_child_region_signal((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 2: _t->on_confrim_btn_clicked(); break;
        case 3: _t->on_cancel_btn_clicked(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            typedef void (AddRegion::*_t)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&AddRegion::start_close_add_region_detect_thread_signal)) {
                *result = 0;
                return;
            }
        }
        {
            typedef void (AddRegion::*_t)(QString );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&AddRegion::add_child_region_signal)) {
                *result = 1;
                return;
            }
        }
    }
}

const QMetaObject AddRegion::staticMetaObject = {
    { &QDialog::staticMetaObject, qt_meta_stringdata_AddRegion.data,
      qt_meta_data_AddRegion,  qt_static_metacall, nullptr, nullptr}
};


const QMetaObject *AddRegion::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AddRegion::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_AddRegion.stringdata0))
        return static_cast<void*>(this);
    return QDialog::qt_metacast(_clname);
}

int AddRegion::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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
void AddRegion::start_close_add_region_detect_thread_signal()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void AddRegion::add_child_region_signal(QString _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
