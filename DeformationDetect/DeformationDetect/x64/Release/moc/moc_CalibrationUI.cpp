/****************************************************************************
** Meta object code from reading C++ file 'CalibrationUI.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.9.8)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../CalibrationUI.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'CalibrationUI.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.9.8. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_CalibrationUI_t {
    QByteArrayData data[17];
    char stringdata0[309];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_CalibrationUI_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_CalibrationUI_t qt_meta_stringdata_CalibrationUI = {
    {
QT_MOC_LITERAL(0, 0, 13), // "CalibrationUI"
QT_MOC_LITERAL(1, 14, 17), // "is_painter_signal"
QT_MOC_LITERAL(2, 32, 0), // ""
QT_MOC_LITERAL(3, 33, 22), // "read_lens_focus_signal"
QT_MOC_LITERAL(4, 56, 26), // "on_start_calib_btn_clicked"
QT_MOC_LITERAL(5, 83, 25), // "on_next_point_btn_clicked"
QT_MOC_LITERAL(6, 109, 26), // "on_calib_param_btn_clicked"
QT_MOC_LITERAL(7, 136, 27), // "on_finish_calib_btn_clicked"
QT_MOC_LITERAL(8, 164, 28), // "on_delete_points_btn_clicked"
QT_MOC_LITERAL(9, 193, 14), // "StartPointSlot"
QT_MOC_LITERAL(10, 208, 23), // "update_calib_image_slot"
QT_MOC_LITERAL(11, 232, 5), // "image"
QT_MOC_LITERAL(12, 238, 10), // "show_image"
QT_MOC_LITERAL(13, 249, 7), // "myImage"
QT_MOC_LITERAL(14, 257, 25), // "on_read_focus_btn_clicked"
QT_MOC_LITERAL(15, 283, 20), // "read_lens_focus_slot"
QT_MOC_LITERAL(16, 304, 4) // "data"

    },
    "CalibrationUI\0is_painter_signal\0\0"
    "read_lens_focus_signal\0"
    "on_start_calib_btn_clicked\0"
    "on_next_point_btn_clicked\0"
    "on_calib_param_btn_clicked\0"
    "on_finish_calib_btn_clicked\0"
    "on_delete_points_btn_clicked\0"
    "StartPointSlot\0update_calib_image_slot\0"
    "image\0show_image\0myImage\0"
    "on_read_focus_btn_clicked\0"
    "read_lens_focus_slot\0data"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_CalibrationUI[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
      12,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       2,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    1,   74,    2, 0x06 /* Public */,
       3,    0,   77,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       4,    0,   78,    2, 0x0a /* Public */,
       5,    0,   79,    2, 0x0a /* Public */,
       6,    0,   80,    2, 0x0a /* Public */,
       7,    0,   81,    2, 0x0a /* Public */,
       8,    0,   82,    2, 0x0a /* Public */,
       9,    1,   83,    2, 0x0a /* Public */,
      10,    1,   86,    2, 0x0a /* Public */,
      12,    1,   89,    2, 0x0a /* Public */,
      14,    0,   92,    2, 0x0a /* Public */,
      15,    1,   93,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::Bool,    2,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QPoint,    2,
    QMetaType::Void, QMetaType::QImage,   11,
    QMetaType::Void, QMetaType::QImage,   13,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,   16,

       0        // eod
};

void CalibrationUI::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        CalibrationUI *_t = static_cast<CalibrationUI *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->is_painter_signal((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 1: _t->read_lens_focus_signal(); break;
        case 2: _t->on_start_calib_btn_clicked(); break;
        case 3: _t->on_next_point_btn_clicked(); break;
        case 4: _t->on_calib_param_btn_clicked(); break;
        case 5: _t->on_finish_calib_btn_clicked(); break;
        case 6: _t->on_delete_points_btn_clicked(); break;
        case 7: _t->StartPointSlot((*reinterpret_cast< QPoint(*)>(_a[1]))); break;
        case 8: _t->update_calib_image_slot((*reinterpret_cast< QImage(*)>(_a[1]))); break;
        case 9: _t->show_image((*reinterpret_cast< QImage(*)>(_a[1]))); break;
        case 10: _t->on_read_focus_btn_clicked(); break;
        case 11: _t->read_lens_focus_slot((*reinterpret_cast< QString(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            typedef void (CalibrationUI::*_t)(bool );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CalibrationUI::is_painter_signal)) {
                *result = 0;
                return;
            }
        }
        {
            typedef void (CalibrationUI::*_t)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CalibrationUI::read_lens_focus_signal)) {
                *result = 1;
                return;
            }
        }
    }
}

const QMetaObject CalibrationUI::staticMetaObject = {
    { &QMainWindow::staticMetaObject, qt_meta_stringdata_CalibrationUI.data,
      qt_meta_data_CalibrationUI,  qt_static_metacall, nullptr, nullptr}
};


const QMetaObject *CalibrationUI::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CalibrationUI::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CalibrationUI.stringdata0))
        return static_cast<void*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int CalibrationUI::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 12)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 12;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 12)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 12;
    }
    return _id;
}

// SIGNAL 0
void CalibrationUI::is_painter_signal(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void CalibrationUI::read_lens_focus_signal()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
