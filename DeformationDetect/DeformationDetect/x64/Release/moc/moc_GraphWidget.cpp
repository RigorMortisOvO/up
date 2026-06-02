/****************************************************************************
** Meta object code from reading C++ file 'GraphWidget.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.9.8)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../GraphWidget.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'GraphWidget.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.9.8. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_GraphWidget_t {
    QByteArrayData data[17];
    char stringdata0[294];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_GraphWidget_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_GraphWidget_t qt_meta_stringdata_GraphWidget = {
    {
QT_MOC_LITERAL(0, 0, 11), // "GraphWidget"
QT_MOC_LITERAL(1, 12, 28), // "show_tansformer_value_signal"
QT_MOC_LITERAL(2, 41, 0), // ""
QT_MOC_LITERAL(3, 42, 11), // "slotTimeout"
QT_MOC_LITERAL(4, 54, 16), // "start_show_curve"
QT_MOC_LITERAL(5, 71, 20), // "curve_data_show_slot"
QT_MOC_LITERAL(6, 92, 3), // "pts"
QT_MOC_LITERAL(7, 96, 24), // "std::vector<cv::Point2f>"
QT_MOC_LITERAL(8, 121, 14), // "src_feture_pts"
QT_MOC_LITERAL(9, 136, 14), // "out_feture_pts"
QT_MOC_LITERAL(10, 151, 20), // "std::vector<QPointF>"
QT_MOC_LITERAL(11, 172, 29), // "std::vector<TransformerData>&"
QT_MOC_LITERAL(12, 202, 20), // "cal_result_data_list"
QT_MOC_LITERAL(13, 223, 27), // "send_curve_region_name_slot"
QT_MOC_LITERAL(14, 251, 11), // "region_name"
QT_MOC_LITERAL(15, 263, 13), // "show_curve_xy"
QT_MOC_LITERAL(16, 277, 16) // "clear_curve_slot"

    },
    "GraphWidget\0show_tansformer_value_signal\0"
    "\0slotTimeout\0start_show_curve\0"
    "curve_data_show_slot\0pts\0"
    "std::vector<cv::Point2f>\0src_feture_pts\0"
    "out_feture_pts\0std::vector<QPointF>\0"
    "std::vector<TransformerData>&\0"
    "cal_result_data_list\0send_curve_region_name_slot\0"
    "region_name\0show_curve_xy\0clear_curve_slot"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_GraphWidget[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
       9,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    3,   59,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       3,    0,   66,    2, 0x0a /* Public */,
       4,    0,   67,    2, 0x0a /* Public */,
       5,    3,   68,    2, 0x0a /* Public */,
       5,    3,   75,    2, 0x0a /* Public */,
       5,    2,   82,    2, 0x0a /* Public */,
      13,    1,   87,    2, 0x0a /* Public */,
      15,    0,   90,    2, 0x0a /* Public */,
      16,    0,   91,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::Int, QMetaType::Float, QMetaType::Float,    2,    2,    2,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, 0x80000000 | 7, 0x80000000 | 7,    6,    8,    9,
    QMetaType::Void, QMetaType::QString, 0x80000000 | 10, 0x80000000 | 10,    6,    8,    9,
    QMetaType::Void, QMetaType::QString, 0x80000000 | 11,    6,   12,
    QMetaType::Void, QMetaType::QString,   14,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void GraphWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        GraphWidget *_t = static_cast<GraphWidget *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->show_tansformer_value_signal((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< float(*)>(_a[2])),(*reinterpret_cast< float(*)>(_a[3]))); break;
        case 1: _t->slotTimeout(); break;
        case 2: _t->start_show_curve(); break;
        case 3: _t->curve_data_show_slot((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< std::vector<cv::Point2f>(*)>(_a[2])),(*reinterpret_cast< std::vector<cv::Point2f>(*)>(_a[3]))); break;
        case 4: _t->curve_data_show_slot((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< std::vector<QPointF>(*)>(_a[2])),(*reinterpret_cast< std::vector<QPointF>(*)>(_a[3]))); break;
        case 5: _t->curve_data_show_slot((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< std::vector<TransformerData>(*)>(_a[2]))); break;
        case 6: _t->send_curve_region_name_slot((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 7: _t->show_curve_xy(); break;
        case 8: _t->clear_curve_slot(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            typedef void (GraphWidget::*_t)(int , float , float );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&GraphWidget::show_tansformer_value_signal)) {
                *result = 0;
                return;
            }
        }
    }
}

const QMetaObject GraphWidget::staticMetaObject = {
    { &QObject::staticMetaObject, qt_meta_stringdata_GraphWidget.data,
      qt_meta_data_GraphWidget,  qt_static_metacall, nullptr, nullptr}
};


const QMetaObject *GraphWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *GraphWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_GraphWidget.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int GraphWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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
void GraphWidget::show_tansformer_value_signal(int _t1, float _t2, float _t3)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
