/****************************************************************************
** Meta object code from reading C++ file 'PointLists.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.9.8)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../PointLists.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'PointLists.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.9.8. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_PointLists_t {
    QByteArrayData data[14];
    char stringdata0[204];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_PointLists_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_PointLists_t qt_meta_stringdata_PointLists = {
    {
QT_MOC_LITERAL(0, 0, 10), // "PointLists"
QT_MOC_LITERAL(1, 11, 25), // "update_tree_curise_signal"
QT_MOC_LITERAL(2, 37, 0), // ""
QT_MOC_LITERAL(3, 38, 25), // "reduce_tree_curise_signal"
QT_MOC_LITERAL(4, 64, 16), // "init_cruise_data"
QT_MOC_LITERAL(5, 81, 19), // "reduice_cruise_data"
QT_MOC_LITERAL(6, 101, 8), // "xml_path"
QT_MOC_LITERAL(7, 110, 11), // "curise_name"
QT_MOC_LITERAL(8, 122, 15), // "add_cruise_data"
QT_MOC_LITERAL(9, 138, 12), // "yuntai_point"
QT_MOC_LITERAL(10, 151, 10), // "lens_point"
QT_MOC_LITERAL(11, 162, 22), // "add_table_cruise_point"
QT_MOC_LITERAL(12, 185, 4), // "name"
QT_MOC_LITERAL(13, 190, 13) // "manual_delete"

    },
    "PointLists\0update_tree_curise_signal\0"
    "\0reduce_tree_curise_signal\0init_cruise_data\0"
    "reduice_cruise_data\0xml_path\0curise_name\0"
    "add_cruise_data\0yuntai_point\0lens_point\0"
    "add_table_cruise_point\0name\0manual_delete"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_PointLists[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
       7,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       2,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    1,   49,    2, 0x06 /* Public */,
       3,    1,   52,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       4,    0,   55,    2, 0x0a /* Public */,
       5,    2,   56,    2, 0x0a /* Public */,
       8,    3,   61,    2, 0x0a /* Public */,
      11,    3,   68,    2, 0x0a /* Public */,
      13,    0,   75,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::QString,    2,
    QMetaType::Void, QMetaType::QString,    2,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, QMetaType::QString,    6,    7,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::QString,    7,    9,   10,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::QString,   12,    9,   10,
    QMetaType::Void,

       0        // eod
};

void PointLists::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        PointLists *_t = static_cast<PointLists *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->update_tree_curise_signal((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 1: _t->reduce_tree_curise_signal((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 2: _t->init_cruise_data(); break;
        case 3: _t->reduice_cruise_data((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< QString(*)>(_a[2]))); break;
        case 4: _t->add_cruise_data((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< QString(*)>(_a[2])),(*reinterpret_cast< QString(*)>(_a[3]))); break;
        case 5: _t->add_table_cruise_point((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< QString(*)>(_a[2])),(*reinterpret_cast< QString(*)>(_a[3]))); break;
        case 6: _t->manual_delete(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            typedef void (PointLists::*_t)(QString );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&PointLists::update_tree_curise_signal)) {
                *result = 0;
                return;
            }
        }
        {
            typedef void (PointLists::*_t)(QString );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&PointLists::reduce_tree_curise_signal)) {
                *result = 1;
                return;
            }
        }
    }
}

const QMetaObject PointLists::staticMetaObject = {
    { &QDialog::staticMetaObject, qt_meta_stringdata_PointLists.data,
      qt_meta_data_PointLists,  qt_static_metacall, nullptr, nullptr}
};


const QMetaObject *PointLists::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *PointLists::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_PointLists.stringdata0))
        return static_cast<void*>(this);
    return QDialog::qt_metacast(_clname);
}

int PointLists::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 7)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 7)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 7;
    }
    return _id;
}

// SIGNAL 0
void PointLists::update_tree_curise_signal(QString _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void PointLists::reduce_tree_curise_signal(QString _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
