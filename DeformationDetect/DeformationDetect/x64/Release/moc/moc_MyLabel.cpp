/****************************************************************************
** Meta object code from reading C++ file 'MyLabel.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.9.8)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../MyLabel.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#include <QtCore/QVector>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'MyLabel.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.9.8. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_MyLabel_t {
    QByteArrayData data[22];
    char stringdata0[276];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_MyLabel_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_MyLabel_t qt_meta_stringdata_MyLabel = {
    {
QT_MOC_LITERAL(0, 0, 7), // "MyLabel"
QT_MOC_LITERAL(1, 8, 16), // "StartPointSignal"
QT_MOC_LITERAL(2, 25, 0), // ""
QT_MOC_LITERAL(3, 26, 1), // "p"
QT_MOC_LITERAL(4, 28, 15), // "StopPointSignal"
QT_MOC_LITERAL(5, 44, 18), // "ReleasePointSignal"
QT_MOC_LITERAL(6, 63, 23), // "RgihtPolygonMouseSignal"
QT_MOC_LITERAL(7, 87, 16), // "QVector<QPointF>"
QT_MOC_LITERAL(8, 104, 3), // "pts"
QT_MOC_LITERAL(9, 108, 16), // "RgihtMouseSignal"
QT_MOC_LITERAL(10, 125, 15), // "is_painter_slot"
QT_MOC_LITERAL(11, 141, 7), // "painter"
QT_MOC_LITERAL(12, 149, 13), // "pen_type_slot"
QT_MOC_LITERAL(13, 163, 11), // "PainterType"
QT_MOC_LITERAL(14, 175, 12), // "painter_type"
QT_MOC_LITERAL(15, 188, 11), // "clearWidget"
QT_MOC_LITERAL(16, 200, 12), // "updateWidget"
QT_MOC_LITERAL(17, 213, 19), // "std::vector<QPoint>"
QT_MOC_LITERAL(18, 233, 13), // "update_wdiget"
QT_MOC_LITERAL(19, 247, 8), // "onResize"
QT_MOC_LITERAL(20, 256, 13), // "QResizeEvent*"
QT_MOC_LITERAL(21, 270, 5) // "event"

    },
    "MyLabel\0StartPointSignal\0\0p\0StopPointSignal\0"
    "ReleasePointSignal\0RgihtPolygonMouseSignal\0"
    "QVector<QPointF>\0pts\0RgihtMouseSignal\0"
    "is_painter_slot\0painter\0pen_type_slot\0"
    "PainterType\0painter_type\0clearWidget\0"
    "updateWidget\0std::vector<QPoint>\0"
    "update_wdiget\0onResize\0QResizeEvent*\0"
    "event"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_MyLabel[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
      11,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       5,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    1,   69,    2, 0x06 /* Public */,
       4,    1,   72,    2, 0x06 /* Public */,
       5,    1,   75,    2, 0x06 /* Public */,
       6,    1,   78,    2, 0x06 /* Public */,
       9,    0,   81,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
      10,    1,   82,    2, 0x0a /* Public */,
      12,    1,   85,    2, 0x0a /* Public */,
      15,    0,   88,    2, 0x0a /* Public */,
      16,    1,   89,    2, 0x0a /* Public */,
      18,    0,   92,    2, 0x0a /* Public */,
      19,    1,   93,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::QPoint,    3,
    QMetaType::Void, QMetaType::QPoint,    3,
    QMetaType::Void, QMetaType::QPoint,    3,
    QMetaType::Void, 0x80000000 | 7,    8,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void, QMetaType::Bool,   11,
    QMetaType::Void, 0x80000000 | 13,   14,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 17,    8,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 20,   21,

       0        // eod
};

void MyLabel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        MyLabel *_t = static_cast<MyLabel *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->StartPointSignal((*reinterpret_cast< QPoint(*)>(_a[1]))); break;
        case 1: _t->StopPointSignal((*reinterpret_cast< QPoint(*)>(_a[1]))); break;
        case 2: _t->ReleasePointSignal((*reinterpret_cast< QPoint(*)>(_a[1]))); break;
        case 3: _t->RgihtPolygonMouseSignal((*reinterpret_cast< QVector<QPointF>(*)>(_a[1]))); break;
        case 4: _t->RgihtMouseSignal(); break;
        case 5: _t->is_painter_slot((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 6: _t->pen_type_slot((*reinterpret_cast< PainterType(*)>(_a[1]))); break;
        case 7: _t->clearWidget(); break;
        case 8: _t->updateWidget((*reinterpret_cast< std::vector<QPoint>(*)>(_a[1]))); break;
        case 9: _t->update_wdiget(); break;
        case 10: _t->onResize((*reinterpret_cast< QResizeEvent*(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 3:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QVector<QPointF> >(); break;
            }
            break;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            typedef void (MyLabel::*_t)(QPoint );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&MyLabel::StartPointSignal)) {
                *result = 0;
                return;
            }
        }
        {
            typedef void (MyLabel::*_t)(QPoint );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&MyLabel::StopPointSignal)) {
                *result = 1;
                return;
            }
        }
        {
            typedef void (MyLabel::*_t)(QPoint );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&MyLabel::ReleasePointSignal)) {
                *result = 2;
                return;
            }
        }
        {
            typedef void (MyLabel::*_t)(QVector<QPointF> );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&MyLabel::RgihtPolygonMouseSignal)) {
                *result = 3;
                return;
            }
        }
        {
            typedef void (MyLabel::*_t)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&MyLabel::RgihtMouseSignal)) {
                *result = 4;
                return;
            }
        }
    }
}

const QMetaObject MyLabel::staticMetaObject = {
    { &QLabel::staticMetaObject, qt_meta_stringdata_MyLabel.data,
      qt_meta_data_MyLabel,  qt_static_metacall, nullptr, nullptr}
};


const QMetaObject *MyLabel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *MyLabel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_MyLabel.stringdata0))
        return static_cast<void*>(this);
    return QLabel::qt_metacast(_clname);
}

int MyLabel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QLabel::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 11)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 11;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 11)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 11;
    }
    return _id;
}

// SIGNAL 0
void MyLabel::StartPointSignal(QPoint _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void MyLabel::StopPointSignal(QPoint _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void MyLabel::ReleasePointSignal(QPoint _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void MyLabel::RgihtPolygonMouseSignal(QVector<QPointF> _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void MyLabel::RgihtMouseSignal()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
