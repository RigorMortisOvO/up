/****************************************************************************
** Meta object code from reading C++ file 'PlayImage.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.9.8)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../PlayImage.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'PlayImage.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.9.8. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_PlayImage_t {
    QByteArrayData data[18];
    char stringdata0[200];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_PlayImage_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_PlayImage_t qt_meta_stringdata_PlayImage = {
    {
QT_MOC_LITERAL(0, 0, 9), // "PlayImage"
QT_MOC_LITERAL(1, 10, 16), // "StartPointSignal"
QT_MOC_LITERAL(2, 27, 0), // ""
QT_MOC_LITERAL(3, 28, 1), // "p"
QT_MOC_LITERAL(4, 30, 15), // "StopPointSignal"
QT_MOC_LITERAL(5, 46, 18), // "ReleasePointSignal"
QT_MOC_LITERAL(6, 65, 16), // "RgihtMouseSignal"
QT_MOC_LITERAL(7, 82, 23), // "RgihtPolygonMouseSignal"
QT_MOC_LITERAL(8, 106, 2), // "p1"
QT_MOC_LITERAL(9, 109, 2), // "p2"
QT_MOC_LITERAL(10, 112, 13), // "pen_type_slot"
QT_MOC_LITERAL(11, 126, 11), // "PainterType"
QT_MOC_LITERAL(12, 138, 12), // "painter_type"
QT_MOC_LITERAL(13, 151, 15), // "pen_isopen_slot"
QT_MOC_LITERAL(14, 167, 8), // "open_pen"
QT_MOC_LITERAL(15, 176, 5), // "clear"
QT_MOC_LITERAL(16, 182, 11), // "updateImage"
QT_MOC_LITERAL(17, 194, 5) // "image"

    },
    "PlayImage\0StartPointSignal\0\0p\0"
    "StopPointSignal\0ReleasePointSignal\0"
    "RgihtMouseSignal\0RgihtPolygonMouseSignal\0"
    "p1\0p2\0pen_type_slot\0PainterType\0"
    "painter_type\0pen_isopen_slot\0open_pen\0"
    "clear\0updateImage\0image"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_PlayImage[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
       9,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       5,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    1,   59,    2, 0x06 /* Public */,
       4,    1,   62,    2, 0x06 /* Public */,
       5,    1,   65,    2, 0x06 /* Public */,
       6,    0,   68,    2, 0x06 /* Public */,
       7,    2,   69,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
      10,    1,   74,    2, 0x0a /* Public */,
      13,    1,   77,    2, 0x0a /* Public */,
      15,    0,   80,    2, 0x0a /* Public */,
      16,    1,   81,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::QPoint,    3,
    QMetaType::Void, QMetaType::QPoint,    3,
    QMetaType::Void, QMetaType::QPoint,    3,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QPoint, QMetaType::QPoint,    8,    9,

 // slots: parameters
    QMetaType::Void, 0x80000000 | 11,   12,
    QMetaType::Void, QMetaType::Bool,   14,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QImage,   17,

       0        // eod
};

void PlayImage::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        PlayImage *_t = static_cast<PlayImage *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->StartPointSignal((*reinterpret_cast< QPoint(*)>(_a[1]))); break;
        case 1: _t->StopPointSignal((*reinterpret_cast< QPoint(*)>(_a[1]))); break;
        case 2: _t->ReleasePointSignal((*reinterpret_cast< QPoint(*)>(_a[1]))); break;
        case 3: _t->RgihtMouseSignal(); break;
        case 4: _t->RgihtPolygonMouseSignal((*reinterpret_cast< QPoint(*)>(_a[1])),(*reinterpret_cast< QPoint(*)>(_a[2]))); break;
        case 5: _t->pen_type_slot((*reinterpret_cast< PainterType(*)>(_a[1]))); break;
        case 6: _t->pen_isopen_slot((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 7: _t->clear(); break;
        case 8: _t->updateImage((*reinterpret_cast< QImage(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            typedef void (PlayImage::*_t)(QPoint );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&PlayImage::StartPointSignal)) {
                *result = 0;
                return;
            }
        }
        {
            typedef void (PlayImage::*_t)(QPoint );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&PlayImage::StopPointSignal)) {
                *result = 1;
                return;
            }
        }
        {
            typedef void (PlayImage::*_t)(QPoint );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&PlayImage::ReleasePointSignal)) {
                *result = 2;
                return;
            }
        }
        {
            typedef void (PlayImage::*_t)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&PlayImage::RgihtMouseSignal)) {
                *result = 3;
                return;
            }
        }
        {
            typedef void (PlayImage::*_t)(QPoint , QPoint );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&PlayImage::RgihtPolygonMouseSignal)) {
                *result = 4;
                return;
            }
        }
    }
}

const QMetaObject PlayImage::staticMetaObject = {
    { &QWidget::staticMetaObject, qt_meta_stringdata_PlayImage.data,
      qt_meta_data_PlayImage,  qt_static_metacall, nullptr, nullptr}
};


const QMetaObject *PlayImage::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *PlayImage::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_PlayImage.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int PlayImage::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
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
void PlayImage::StartPointSignal(QPoint _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void PlayImage::StopPointSignal(QPoint _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void PlayImage::ReleasePointSignal(QPoint _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void PlayImage::RgihtMouseSignal()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void PlayImage::RgihtPolygonMouseSignal(QPoint _t1, QPoint _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
