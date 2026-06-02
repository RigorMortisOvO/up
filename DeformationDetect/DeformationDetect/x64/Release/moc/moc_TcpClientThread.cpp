/****************************************************************************
** Meta object code from reading C++ file 'TcpClientThread.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.9.8)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../TcpClientThread.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'TcpClientThread.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.9.8. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_CTcpClientThread_t {
    QByteArrayData data[21];
    char stringdata0[241];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_CTcpClientThread_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_CTcpClientThread_t qt_meta_stringdata_CTcpClientThread = {
    {
QT_MOC_LITERAL(0, 0, 16), // "CTcpClientThread"
QT_MOC_LITERAL(1, 17, 15), // "signalConnected"
QT_MOC_LITERAL(2, 33, 0), // ""
QT_MOC_LITERAL(3, 34, 17), // "signalMsgRevieved"
QT_MOC_LITERAL(4, 52, 16), // "signalMsgWritten"
QT_MOC_LITERAL(5, 69, 18), // "signalDisconnected"
QT_MOC_LITERAL(6, 88, 14), // "connect_signal"
QT_MOC_LITERAL(7, 103, 11), // "onConnected"
QT_MOC_LITERAL(8, 115, 10), // "onRecieved"
QT_MOC_LITERAL(9, 126, 6), // "onSend"
QT_MOC_LITERAL(10, 133, 3), // "msg"
QT_MOC_LITERAL(11, 137, 9), // "onWritten"
QT_MOC_LITERAL(12, 147, 5), // "bytes"
QT_MOC_LITERAL(13, 153, 14), // "onDisconnected"
QT_MOC_LITERAL(14, 168, 9), // "onTimeOut"
QT_MOC_LITERAL(15, 178, 9), // "onStarted"
QT_MOC_LITERAL(16, 188, 11), // "deleteLater"
QT_MOC_LITERAL(17, 200, 7), // "release"
QT_MOC_LITERAL(18, 208, 13), // "send_tcp_data"
QT_MOC_LITERAL(19, 222, 4), // "data"
QT_MOC_LITERAL(20, 227, 13) // "send_img_data"

    },
    "CTcpClientThread\0signalConnected\0\0"
    "signalMsgRevieved\0signalMsgWritten\0"
    "signalDisconnected\0connect_signal\0"
    "onConnected\0onRecieved\0onSend\0msg\0"
    "onWritten\0bytes\0onDisconnected\0onTimeOut\0"
    "onStarted\0deleteLater\0release\0"
    "send_tcp_data\0data\0send_img_data"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_CTcpClientThread[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
      16,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       5,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    1,   94,    2, 0x06 /* Public */,
       3,    1,   97,    2, 0x06 /* Public */,
       4,    2,  100,    2, 0x06 /* Public */,
       5,    1,  105,    2, 0x06 /* Public */,
       6,    1,  108,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       7,    0,  111,    2, 0x0a /* Public */,
       8,    0,  112,    2, 0x0a /* Public */,
       9,    1,  113,    2, 0x0a /* Public */,
      11,    1,  116,    2, 0x0a /* Public */,
      13,    0,  119,    2, 0x0a /* Public */,
      14,    0,  120,    2, 0x0a /* Public */,
      15,    0,  121,    2, 0x0a /* Public */,
      16,    0,  122,    2, 0x0a /* Public */,
      17,    0,  123,    2, 0x0a /* Public */,
      18,    1,  124,    2, 0x0a /* Public */,
      20,    1,  127,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::QString,    2,
    QMetaType::Void, QMetaType::QString,    2,
    QMetaType::Void, QMetaType::QString, QMetaType::LongLong,    2,    2,
    QMetaType::Void, QMetaType::QString,    2,
    QMetaType::Void, QMetaType::Bool,    2,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,   10,
    QMetaType::Void, QMetaType::LongLong,   12,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,   19,
    QMetaType::Void, QMetaType::QByteArray,   19,

       0        // eod
};

void CTcpClientThread::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        CTcpClientThread *_t = static_cast<CTcpClientThread *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->signalConnected((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 1: _t->signalMsgRevieved((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 2: _t->signalMsgWritten((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< qint64(*)>(_a[2]))); break;
        case 3: _t->signalDisconnected((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 4: _t->connect_signal((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 5: _t->onConnected(); break;
        case 6: _t->onRecieved(); break;
        case 7: _t->onSend((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 8: _t->onWritten((*reinterpret_cast< qint64(*)>(_a[1]))); break;
        case 9: _t->onDisconnected(); break;
        case 10: _t->onTimeOut(); break;
        case 11: _t->onStarted(); break;
        case 12: _t->deleteLater(); break;
        case 13: _t->release(); break;
        case 14: _t->send_tcp_data((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 15: _t->send_img_data((*reinterpret_cast< QByteArray(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            typedef void (CTcpClientThread::*_t)(QString );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CTcpClientThread::signalConnected)) {
                *result = 0;
                return;
            }
        }
        {
            typedef void (CTcpClientThread::*_t)(QString );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CTcpClientThread::signalMsgRevieved)) {
                *result = 1;
                return;
            }
        }
        {
            typedef void (CTcpClientThread::*_t)(QString , qint64 );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CTcpClientThread::signalMsgWritten)) {
                *result = 2;
                return;
            }
        }
        {
            typedef void (CTcpClientThread::*_t)(QString );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CTcpClientThread::signalDisconnected)) {
                *result = 3;
                return;
            }
        }
        {
            typedef void (CTcpClientThread::*_t)(bool );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CTcpClientThread::connect_signal)) {
                *result = 4;
                return;
            }
        }
    }
}

const QMetaObject CTcpClientThread::staticMetaObject = {
    { &QObject::staticMetaObject, qt_meta_stringdata_CTcpClientThread.data,
      qt_meta_data_CTcpClientThread,  qt_static_metacall, nullptr, nullptr}
};


const QMetaObject *CTcpClientThread::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CTcpClientThread::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CTcpClientThread.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int CTcpClientThread::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 16)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 16;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 16)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 16;
    }
    return _id;
}

// SIGNAL 0
void CTcpClientThread::signalConnected(QString _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void CTcpClientThread::signalMsgRevieved(QString _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void CTcpClientThread::signalMsgWritten(QString _t1, qint64 _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void CTcpClientThread::signalDisconnected(QString _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void CTcpClientThread::connect_signal(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
