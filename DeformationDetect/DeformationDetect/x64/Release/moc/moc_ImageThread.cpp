/****************************************************************************
** Meta object code from reading C++ file 'ImageThread.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.9.8)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../ImageThread.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'ImageThread.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.9.8. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_ImageThread_t {
    QByteArrayData data[12];
    char stringdata0[171];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_ImageThread_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_ImageThread_t qt_meta_stringdata_ImageThread = {
    {
QT_MOC_LITERAL(0, 0, 11), // "ImageThread"
QT_MOC_LITERAL(1, 12, 22), // "show_real_image_signal"
QT_MOC_LITERAL(2, 35, 0), // ""
QT_MOC_LITERAL(3, 36, 20), // "std::vector<QPointF>"
QT_MOC_LITERAL(4, 57, 18), // "start_infer_signal"
QT_MOC_LITERAL(5, 76, 12), // "ImageProcess"
QT_MOC_LITERAL(6, 89, 11), // "CloseCamera"
QT_MOC_LITERAL(7, 101, 18), // "is_show_image_slot"
QT_MOC_LITERAL(8, 120, 10), // "show_image"
QT_MOC_LITERAL(9, 131, 17), // "ImageProcessTimer"
QT_MOC_LITERAL(10, 149, 12), // "transform_12"
QT_MOC_LITERAL(11, 162, 8) // "SendData"

    },
    "ImageThread\0show_real_image_signal\0\0"
    "std::vector<QPointF>\0start_infer_signal\0"
    "ImageProcess\0CloseCamera\0is_show_image_slot\0"
    "show_image\0ImageProcessTimer\0transform_12\0"
    "SendData"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_ImageThread[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
       8,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       2,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    3,   54,    2, 0x06 /* Public */,
       4,    0,   61,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       5,    0,   62,    2, 0x0a /* Public */,
       6,    0,   63,    2, 0x0a /* Public */,
       7,    1,   64,    2, 0x0a /* Public */,
       9,    0,   67,    2, 0x0a /* Public */,
      10,    0,   68,    2, 0x0a /* Public */,
      11,    0,   69,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::QImage, 0x80000000 | 3, 0x80000000 | 3,    2,    2,    2,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Bool,    8,
    QMetaType::Void,
    QMetaType::Bool,
    QMetaType::Void,

       0        // eod
};

void ImageThread::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        ImageThread *_t = static_cast<ImageThread *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->show_real_image_signal((*reinterpret_cast< QImage(*)>(_a[1])),(*reinterpret_cast< std::vector<QPointF>(*)>(_a[2])),(*reinterpret_cast< std::vector<QPointF>(*)>(_a[3]))); break;
        case 1: _t->start_infer_signal(); break;
        case 2: _t->ImageProcess(); break;
        case 3: _t->CloseCamera(); break;
        case 4: _t->is_show_image_slot((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 5: _t->ImageProcessTimer(); break;
        case 6: { bool _r = _t->transform_12();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 7: _t->SendData(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            typedef void (ImageThread::*_t)(QImage , std::vector<QPointF> , std::vector<QPointF> );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ImageThread::show_real_image_signal)) {
                *result = 0;
                return;
            }
        }
        {
            typedef void (ImageThread::*_t)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ImageThread::start_infer_signal)) {
                *result = 1;
                return;
            }
        }
    }
}

const QMetaObject ImageThread::staticMetaObject = {
    { &QObject::staticMetaObject, qt_meta_stringdata_ImageThread.data,
      qt_meta_data_ImageThread,  qt_static_metacall, nullptr, nullptr}
};


const QMetaObject *ImageThread::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ImageThread::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_ImageThread.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int ImageThread::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 8)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 8)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 8;
    }
    return _id;
}

// SIGNAL 0
void ImageThread::show_real_image_signal(QImage _t1, std::vector<QPointF> _t2, std::vector<QPointF> _t3)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void ImageThread::start_infer_signal()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
