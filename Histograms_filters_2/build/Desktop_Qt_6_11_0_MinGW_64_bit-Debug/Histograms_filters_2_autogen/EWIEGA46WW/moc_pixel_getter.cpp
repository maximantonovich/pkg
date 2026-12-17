/****************************************************************************
** Meta object code from reading C++ file 'pixel_getter.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../pixel_getter.h"
#include <QtCore/qmetatype.h>
#include <QtCore/QList>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'pixel_getter.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.11.0. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN12pixel_getterE_t {};
} // unnamed namespace

template <> constexpr inline auto pixel_getter::qt_create_metaobjectdata<qt_meta_tag_ZN12pixel_getterE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "pixel_getter",
        "original_ready",
        "",
        "QImage",
        "img",
        "QList<quint32>",
        "hR",
        "hG",
        "hB",
        "equalized_ready",
        "contrasted_ready",
        "smoothed_ready",
        "got_image",
        "file",
        "process_all",
        "filter_box",
        "radius",
        "edgeMode",
        "filter_gaussian",
        "sigma"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'original_ready'
        QtMocHelpers::SignalData<void(QImage, QVector<quint32>, QVector<quint32>, QVector<quint32>)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 }, { 0x80000000 | 5, 6 }, { 0x80000000 | 5, 7 }, { 0x80000000 | 5, 8 },
        }}),
        // Signal 'equalized_ready'
        QtMocHelpers::SignalData<void(QImage, QVector<quint32>, QVector<quint32>, QVector<quint32>)>(9, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 }, { 0x80000000 | 5, 6 }, { 0x80000000 | 5, 7 }, { 0x80000000 | 5, 8 },
        }}),
        // Signal 'contrasted_ready'
        QtMocHelpers::SignalData<void(QImage, QVector<quint32>, QVector<quint32>, QVector<quint32>)>(10, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 }, { 0x80000000 | 5, 6 }, { 0x80000000 | 5, 7 }, { 0x80000000 | 5, 8 },
        }}),
        // Signal 'smoothed_ready'
        QtMocHelpers::SignalData<void(QImage, QVector<quint32>, QVector<quint32>, QVector<quint32>)>(11, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 }, { 0x80000000 | 5, 6 }, { 0x80000000 | 5, 7 }, { 0x80000000 | 5, 8 },
        }}),
        // Slot 'got_image'
        QtMocHelpers::SlotData<void(const QString &)>(12, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 13 },
        }}),
        // Slot 'process_all'
        QtMocHelpers::SlotData<void()>(14, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'filter_box'
        QtMocHelpers::SlotData<void(int, int)>(15, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 16 }, { QMetaType::Int, 17 },
        }}),
        // Slot 'filter_gaussian'
        QtMocHelpers::SlotData<void(int, double, int)>(18, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 16 }, { QMetaType::Double, 19 }, { QMetaType::Int, 17 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<pixel_getter, qt_meta_tag_ZN12pixel_getterE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject pixel_getter::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN12pixel_getterE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN12pixel_getterE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN12pixel_getterE_t>.metaTypes,
    nullptr
} };

void pixel_getter::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<pixel_getter *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->original_ready((*reinterpret_cast<std::add_pointer_t<QImage>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QList<quint32>>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QList<quint32>>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<QList<quint32>>>(_a[4]))); break;
        case 1: _t->equalized_ready((*reinterpret_cast<std::add_pointer_t<QImage>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QList<quint32>>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QList<quint32>>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<QList<quint32>>>(_a[4]))); break;
        case 2: _t->contrasted_ready((*reinterpret_cast<std::add_pointer_t<QImage>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QList<quint32>>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QList<quint32>>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<QList<quint32>>>(_a[4]))); break;
        case 3: _t->smoothed_ready((*reinterpret_cast<std::add_pointer_t<QImage>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QList<quint32>>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QList<quint32>>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<QList<quint32>>>(_a[4]))); break;
        case 4: _t->got_image((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 5: _t->process_all(); break;
        case 6: _t->filter_box((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        case 7: _t->filter_gaussian((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<double>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[3]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 0:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 3:
            case 2:
            case 1:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QList<quint32> >(); break;
            }
            break;
        case 1:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 3:
            case 2:
            case 1:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QList<quint32> >(); break;
            }
            break;
        case 2:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 3:
            case 2:
            case 1:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QList<quint32> >(); break;
            }
            break;
        case 3:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 3:
            case 2:
            case 1:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QList<quint32> >(); break;
            }
            break;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (pixel_getter::*)(QImage , QVector<quint32> , QVector<quint32> , QVector<quint32> )>(_a, &pixel_getter::original_ready, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (pixel_getter::*)(QImage , QVector<quint32> , QVector<quint32> , QVector<quint32> )>(_a, &pixel_getter::equalized_ready, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (pixel_getter::*)(QImage , QVector<quint32> , QVector<quint32> , QVector<quint32> )>(_a, &pixel_getter::contrasted_ready, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (pixel_getter::*)(QImage , QVector<quint32> , QVector<quint32> , QVector<quint32> )>(_a, &pixel_getter::smoothed_ready, 3))
            return;
    }
}

const QMetaObject *pixel_getter::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *pixel_getter::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN12pixel_getterE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int pixel_getter::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 8)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 8)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    }
    return _id;
}

// SIGNAL 0
void pixel_getter::original_ready(QImage _t1, QVector<quint32> _t2, QVector<quint32> _t3, QVector<quint32> _t4)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1, _t2, _t3, _t4);
}

// SIGNAL 1
void pixel_getter::equalized_ready(QImage _t1, QVector<quint32> _t2, QVector<quint32> _t3, QVector<quint32> _t4)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1, _t2, _t3, _t4);
}

// SIGNAL 2
void pixel_getter::contrasted_ready(QImage _t1, QVector<quint32> _t2, QVector<quint32> _t3, QVector<quint32> _t4)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1, _t2, _t3, _t4);
}

// SIGNAL 3
void pixel_getter::smoothed_ready(QImage _t1, QVector<quint32> _t2, QVector<quint32> _t3, QVector<quint32> _t4)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1, _t2, _t3, _t4);
}
QT_WARNING_POP
