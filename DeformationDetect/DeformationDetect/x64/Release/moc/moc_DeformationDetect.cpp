/****************************************************************************
** Meta object code from reading C++ file 'DeformationDetect.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.9.8)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../DeformationDetect.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#include <QtCore/QVector>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'DeformationDetect.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.9.8. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_DeformationDetect_t {
    QByteArrayData data[130];
    char stringdata0[2410];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_DeformationDetect_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_DeformationDetect_t qt_meta_stringdata_DeformationDetect = {
    {
QT_MOC_LITERAL(0, 0, 17), // "DeformationDetect"
QT_MOC_LITERAL(1, 18, 22), // "curve_data_show_signal"
QT_MOC_LITERAL(2, 41, 0), // ""
QT_MOC_LITERAL(3, 42, 25), // "std::vector<cv::KeyPoint>"
QT_MOC_LITERAL(4, 68, 17), // "pen_isopen_signal"
QT_MOC_LITERAL(5, 86, 15), // "pen_type_signal"
QT_MOC_LITERAL(6, 102, 11), // "PainterType"
QT_MOC_LITERAL(7, 114, 17), // "save_image_signal"
QT_MOC_LITERAL(8, 132, 20), // "is_show_image_signal"
QT_MOC_LITERAL(9, 153, 19), // "send_backend_signal"
QT_MOC_LITERAL(10, 173, 15), // "send_img_signal"
QT_MOC_LITERAL(11, 189, 22), // "add_curise_data_signal"
QT_MOC_LITERAL(12, 212, 20), // "clear_painter_signal"
QT_MOC_LITERAL(13, 233, 19), // "update_image_signal"
QT_MOC_LITERAL(14, 253, 25), // "update_calib_image_signal"
QT_MOC_LITERAL(15, 279, 17), // "read_focus_signal"
QT_MOC_LITERAL(16, 297, 17), // "show_curve_signal"
QT_MOC_LITERAL(17, 315, 19), // "clear_widget_signal"
QT_MOC_LITERAL(18, 335, 18), // "clear_curve_signal"
QT_MOC_LITERAL(19, 354, 20), // "update_region_signal"
QT_MOC_LITERAL(20, 375, 19), // "std::vector<QPoint>"
QT_MOC_LITERAL(21, 395, 24), // "update_all_region_signal"
QT_MOC_LITERAL(22, 420, 19), // "invoke_infer_signal"
QT_MOC_LITERAL(23, 440, 10), // "show_image"
QT_MOC_LITERAL(24, 451, 5), // "image"
QT_MOC_LITERAL(25, 457, 17), // "show_image_thread"
QT_MOC_LITERAL(26, 475, 14), // "show_mat_image"
QT_MOC_LITERAL(27, 490, 7), // "cv::Mat"
QT_MOC_LITERAL(28, 498, 7), // "QLabel*"
QT_MOC_LITERAL(29, 506, 5), // "label"
QT_MOC_LITERAL(30, 512, 18), // "painter_play_image"
QT_MOC_LITERAL(31, 531, 20), // "std::vector<QPointF>"
QT_MOC_LITERAL(32, 552, 7), // "src_pts"
QT_MOC_LITERAL(33, 560, 7), // "out_pts"
QT_MOC_LITERAL(34, 568, 12), // "MaxMinWidget"
QT_MOC_LITERAL(35, 581, 23), // "on_lens_control_clicked"
QT_MOC_LITERAL(36, 605, 23), // "on_camera_calib_clicked"
QT_MOC_LITERAL(37, 629, 21), // "on_snap_image_clicked"
QT_MOC_LITERAL(38, 651, 20), // "on_save_data_clicked"
QT_MOC_LITERAL(39, 672, 24), // "on_camera_config_clicked"
QT_MOC_LITERAL(40, 697, 21), // "on_open_camera_clcked"
QT_MOC_LITERAL(41, 719, 17), // "display_time_slot"
QT_MOC_LITERAL(42, 737, 4), // "time"
QT_MOC_LITERAL(43, 742, 14), // "StartPointSlot"
QT_MOC_LITERAL(44, 757, 1), // "p"
QT_MOC_LITERAL(45, 759, 13), // "StopPointSlot"
QT_MOC_LITERAL(46, 773, 16), // "ReleasePointSlot"
QT_MOC_LITERAL(47, 790, 19), // "PointTextChangeSlot"
QT_MOC_LITERAL(48, 810, 14), // "RgihtMouseSlot"
QT_MOC_LITERAL(49, 825, 21), // "RgihtPolygonMouseSlot"
QT_MOC_LITERAL(50, 847, 16), // "QVector<QPointF>"
QT_MOC_LITERAL(51, 864, 3), // "pts"
QT_MOC_LITERAL(52, 868, 28), // "on_add_pre_point_btn_clicked"
QT_MOC_LITERAL(53, 897, 31), // "on_add_defpre_point_btn_clicked"
QT_MOC_LITERAL(54, 929, 20), // "open_pre_piont_lists"
QT_MOC_LITERAL(55, 950, 18), // "loop_detect_config"
QT_MOC_LITERAL(56, 969, 15), // "warnning_config"
QT_MOC_LITERAL(57, 985, 11), // "ModelSelect"
QT_MOC_LITERAL(58, 997, 5), // "index"
QT_MOC_LITERAL(59, 1003, 28), // "on_paint_polygon_btn_clicked"
QT_MOC_LITERAL(60, 1032, 28), // "on_paint_ellipse_btn_clicked"
QT_MOC_LITERAL(61, 1061, 25), // "on_paint_rect_btn_clicked"
QT_MOC_LITERAL(62, 1087, 25), // "on_paint_line_btn_clicked"
QT_MOC_LITERAL(63, 1113, 27), // "on_paint_delete_btn_clicked"
QT_MOC_LITERAL(64, 1141, 31), // "on_add_feture_point_btn_clicked"
QT_MOC_LITERAL(65, 1173, 41), // "start_close_add_region_detect..."
QT_MOC_LITERAL(66, 1215, 18), // "display_curve_slot"
QT_MOC_LITERAL(67, 1234, 20), // "update_curise_region"
QT_MOC_LITERAL(68, 1255, 18), // "updata_cureve_name"
QT_MOC_LITERAL(69, 1274, 18), // "painter_all_region"
QT_MOC_LITERAL(70, 1293, 18), // "python_ansys_param"
QT_MOC_LITERAL(71, 1312, 8), // "QString&"
QT_MOC_LITERAL(72, 1321, 11), // "input_param"
QT_MOC_LITERAL(73, 1333, 26), // "show_tansformer_value_slot"
QT_MOC_LITERAL(74, 1360, 11), // "curve_index"
QT_MOC_LITERAL(75, 1372, 7), // "x_value"
QT_MOC_LITERAL(76, 1380, 7), // "y_value"
QT_MOC_LITERAL(77, 1388, 24), // "start_detect_thread_solt"
QT_MOC_LITERAL(78, 1413, 27), // "on_send_tcpdata_btn_clicked"
QT_MOC_LITERAL(79, 1441, 32), // "on_show_curve_widget_btn_clicked"
QT_MOC_LITERAL(80, 1474, 9), // "checkself"
QT_MOC_LITERAL(81, 1484, 16), // "QTreeWidgetItem*"
QT_MOC_LITERAL(82, 1501, 4), // "item"
QT_MOC_LITERAL(83, 1506, 7), // "popMenu"
QT_MOC_LITERAL(84, 1514, 10), // "deleteItem"
QT_MOC_LITERAL(85, 1525, 11), // "userClicked"
QT_MOC_LITERAL(86, 1537, 12), // "WriteXmlData"
QT_MOC_LITERAL(87, 1550, 15), // "WriteCruiseData"
QT_MOC_LITERAL(88, 1566, 11), // "ReadXmlData"
QT_MOC_LITERAL(89, 1578, 14), // "ReadCruiseData"
QT_MOC_LITERAL(90, 1593, 20), // "add_curise_data_slot"
QT_MOC_LITERAL(91, 1614, 11), // "curise_name"
QT_MOC_LITERAL(92, 1626, 12), // "yuntai_point"
QT_MOC_LITERAL(93, 1639, 10), // "lens_point"
QT_MOC_LITERAL(94, 1650, 23), // "updata_tree_curise_data"
QT_MOC_LITERAL(95, 1674, 23), // "update_tree_curise_slot"
QT_MOC_LITERAL(96, 1698, 23), // "init_tree_curise_region"
QT_MOC_LITERAL(97, 1722, 25), // "update_tree_curise_region"
QT_MOC_LITERAL(98, 1748, 11), // "region_name"
QT_MOC_LITERAL(99, 1760, 23), // "reduce_tree_curise_slot"
QT_MOC_LITERAL(100, 1784, 25), // "add_pre_curise_point_slot"
QT_MOC_LITERAL(101, 1810, 5), // "point"
QT_MOC_LITERAL(102, 1816, 21), // "on_pushButton_clicked"
QT_MOC_LITERAL(103, 1838, 20), // "init_curise_xml_file"
QT_MOC_LITERAL(104, 1859, 8), // "xml_data"
QT_MOC_LITERAL(105, 1868, 20), // "make_curise_xml_file"
QT_MOC_LITERAL(106, 1889, 17), // "add_curise_region"
QT_MOC_LITERAL(107, 1907, 26), // "region_clicked_cureve_show"
QT_MOC_LITERAL(108, 1934, 11), // "region_rect"
QT_MOC_LITERAL(109, 1946, 20), // "read_lens_focus_slot"
QT_MOC_LITERAL(110, 1967, 26), // "on_start_calib_btn_clicked"
QT_MOC_LITERAL(111, 1994, 26), // "on_calib_param_btn_clicked"
QT_MOC_LITERAL(112, 2021, 27), // "on_finish_calib_btn_clicked"
QT_MOC_LITERAL(113, 2049, 28), // "on_delete_points_btn_clicked"
QT_MOC_LITERAL(114, 2078, 16), // "delete_all_calib"
QT_MOC_LITERAL(115, 2095, 26), // "on_exist_calib_btn_clicked"
QT_MOC_LITERAL(116, 2122, 30), // "on_add_first_point_btn_clicked"
QT_MOC_LITERAL(117, 2153, 31), // "on_add_second_point_btn_clicked"
QT_MOC_LITERAL(118, 2185, 30), // "on_add_third_point_btn_clicked"
QT_MOC_LITERAL(119, 2216, 31), // "on_add_fourth_point_btn_clicked"
QT_MOC_LITERAL(120, 2248, 21), // "cal_calibration_param"
QT_MOC_LITERAL(121, 2270, 24), // "std::vector<cv::Point2f>"
QT_MOC_LITERAL(122, 2295, 10), // "image_list"
QT_MOC_LITERAL(123, 2306, 9), // "real_list"
QT_MOC_LITERAL(124, 2316, 16), // "start_infer_slot"
QT_MOC_LITERAL(125, 2333, 22), // "update_curve_show_slot"
QT_MOC_LITERAL(126, 2356, 11), // "resizeEvent"
QT_MOC_LITERAL(127, 2368, 13), // "QResizeEvent*"
QT_MOC_LITERAL(128, 2382, 5), // "event"
QT_MOC_LITERAL(129, 2388, 21) // "on_detect_btn_clicked"

    },
    "DeformationDetect\0curve_data_show_signal\0"
    "\0std::vector<cv::KeyPoint>\0pen_isopen_signal\0"
    "pen_type_signal\0PainterType\0"
    "save_image_signal\0is_show_image_signal\0"
    "send_backend_signal\0send_img_signal\0"
    "add_curise_data_signal\0clear_painter_signal\0"
    "update_image_signal\0update_calib_image_signal\0"
    "read_focus_signal\0show_curve_signal\0"
    "clear_widget_signal\0clear_curve_signal\0"
    "update_region_signal\0std::vector<QPoint>\0"
    "update_all_region_signal\0invoke_infer_signal\0"
    "show_image\0image\0show_image_thread\0"
    "show_mat_image\0cv::Mat\0QLabel*\0label\0"
    "painter_play_image\0std::vector<QPointF>\0"
    "src_pts\0out_pts\0MaxMinWidget\0"
    "on_lens_control_clicked\0on_camera_calib_clicked\0"
    "on_snap_image_clicked\0on_save_data_clicked\0"
    "on_camera_config_clicked\0on_open_camera_clcked\0"
    "display_time_slot\0time\0StartPointSlot\0"
    "p\0StopPointSlot\0ReleasePointSlot\0"
    "PointTextChangeSlot\0RgihtMouseSlot\0"
    "RgihtPolygonMouseSlot\0QVector<QPointF>\0"
    "pts\0on_add_pre_point_btn_clicked\0"
    "on_add_defpre_point_btn_clicked\0"
    "open_pre_piont_lists\0loop_detect_config\0"
    "warnning_config\0ModelSelect\0index\0"
    "on_paint_polygon_btn_clicked\0"
    "on_paint_ellipse_btn_clicked\0"
    "on_paint_rect_btn_clicked\0"
    "on_paint_line_btn_clicked\0"
    "on_paint_delete_btn_clicked\0"
    "on_add_feture_point_btn_clicked\0"
    "start_close_add_region_detect_thread_slot\0"
    "display_curve_slot\0update_curise_region\0"
    "updata_cureve_name\0painter_all_region\0"
    "python_ansys_param\0QString&\0input_param\0"
    "show_tansformer_value_slot\0curve_index\0"
    "x_value\0y_value\0start_detect_thread_solt\0"
    "on_send_tcpdata_btn_clicked\0"
    "on_show_curve_widget_btn_clicked\0"
    "checkself\0QTreeWidgetItem*\0item\0popMenu\0"
    "deleteItem\0userClicked\0WriteXmlData\0"
    "WriteCruiseData\0ReadXmlData\0ReadCruiseData\0"
    "add_curise_data_slot\0curise_name\0"
    "yuntai_point\0lens_point\0updata_tree_curise_data\0"
    "update_tree_curise_slot\0init_tree_curise_region\0"
    "update_tree_curise_region\0region_name\0"
    "reduce_tree_curise_slot\0"
    "add_pre_curise_point_slot\0point\0"
    "on_pushButton_clicked\0init_curise_xml_file\0"
    "xml_data\0make_curise_xml_file\0"
    "add_curise_region\0region_clicked_cureve_show\0"
    "region_rect\0read_lens_focus_slot\0"
    "on_start_calib_btn_clicked\0"
    "on_calib_param_btn_clicked\0"
    "on_finish_calib_btn_clicked\0"
    "on_delete_points_btn_clicked\0"
    "delete_all_calib\0on_exist_calib_btn_clicked\0"
    "on_add_first_point_btn_clicked\0"
    "on_add_second_point_btn_clicked\0"
    "on_add_third_point_btn_clicked\0"
    "on_add_fourth_point_btn_clicked\0"
    "cal_calibration_param\0std::vector<cv::Point2f>\0"
    "image_list\0real_list\0start_infer_slot\0"
    "update_curve_show_slot\0resizeEvent\0"
    "QResizeEvent*\0event\0on_detect_btn_clicked"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_DeformationDetect[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
      97,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
      19,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    3,  499,    2, 0x06 /* Public */,
       4,    1,  506,    2, 0x06 /* Public */,
       5,    1,  509,    2, 0x06 /* Public */,
       7,    1,  512,    2, 0x06 /* Public */,
       8,    1,  515,    2, 0x06 /* Public */,
       9,    1,  518,    2, 0x06 /* Public */,
      10,    1,  521,    2, 0x06 /* Public */,
      11,    3,  524,    2, 0x06 /* Public */,
      12,    0,  531,    2, 0x06 /* Public */,
      13,    1,  532,    2, 0x06 /* Public */,
      14,    1,  535,    2, 0x06 /* Public */,
      15,    0,  538,    2, 0x06 /* Public */,
      15,    1,  539,    2, 0x06 /* Public */,
      16,    0,  542,    2, 0x06 /* Public */,
      17,    0,  543,    2, 0x06 /* Public */,
      18,    0,  544,    2, 0x06 /* Public */,
      19,    1,  545,    2, 0x06 /* Public */,
      21,    0,  548,    2, 0x06 /* Public */,
      22,    0,  549,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
      23,    1,  550,    2, 0x0a /* Public */,
      25,    1,  553,    2, 0x0a /* Public */,
      26,    2,  556,    2, 0x0a /* Public */,
      30,    3,  561,    2, 0x0a /* Public */,
      30,    1,  568,    2, 0x0a /* Public */,
      34,    0,  571,    2, 0x0a /* Public */,
      35,    0,  572,    2, 0x0a /* Public */,
      36,    0,  573,    2, 0x0a /* Public */,
      37,    0,  574,    2, 0x0a /* Public */,
      38,    0,  575,    2, 0x0a /* Public */,
      39,    0,  576,    2, 0x0a /* Public */,
      40,    0,  577,    2, 0x0a /* Public */,
      41,    1,  578,    2, 0x0a /* Public */,
      43,    1,  581,    2, 0x0a /* Public */,
      45,    1,  584,    2, 0x0a /* Public */,
      46,    1,  587,    2, 0x0a /* Public */,
      47,    1,  590,    2, 0x0a /* Public */,
      48,    0,  593,    2, 0x0a /* Public */,
      49,    1,  594,    2, 0x0a /* Public */,
      52,    0,  597,    2, 0x0a /* Public */,
      53,    0,  598,    2, 0x0a /* Public */,
      54,    0,  599,    2, 0x0a /* Public */,
      55,    0,  600,    2, 0x0a /* Public */,
      56,    0,  601,    2, 0x0a /* Public */,
      57,    1,  602,    2, 0x0a /* Public */,
      59,    0,  605,    2, 0x0a /* Public */,
      60,    0,  606,    2, 0x0a /* Public */,
      61,    0,  607,    2, 0x0a /* Public */,
      62,    0,  608,    2, 0x0a /* Public */,
      63,    0,  609,    2, 0x0a /* Public */,
      64,    0,  610,    2, 0x0a /* Public */,
      65,    0,  611,    2, 0x0a /* Public */,
      66,    0,  612,    2, 0x0a /* Public */,
      67,    0,  613,    2, 0x0a /* Public */,
      68,    0,  614,    2, 0x0a /* Public */,
      69,    0,  615,    2, 0x0a /* Public */,
      70,    1,  616,    2, 0x0a /* Public */,
      73,    3,  619,    2, 0x0a /* Public */,
      77,    0,  626,    2, 0x0a /* Public */,
      78,    0,  627,    2, 0x0a /* Public */,
      79,    0,  628,    2, 0x0a /* Public */,
      80,    2,  629,    2, 0x0a /* Public */,
      83,    1,  634,    2, 0x0a /* Public */,
      84,    0,  637,    2, 0x0a /* Public */,
      85,    0,  638,    2, 0x0a /* Public */,
      86,    0,  639,    2, 0x0a /* Public */,
      87,    0,  640,    2, 0x0a /* Public */,
      88,    0,  641,    2, 0x0a /* Public */,
      89,    0,  642,    2, 0x0a /* Public */,
      90,    3,  643,    2, 0x0a /* Public */,
      94,    1,  650,    2, 0x0a /* Public */,
      95,    1,  653,    2, 0x0a /* Public */,
      96,    1,  656,    2, 0x0a /* Public */,
      97,    2,  659,    2, 0x0a /* Public */,
      99,    1,  664,    2, 0x0a /* Public */,
     100,    2,  667,    2, 0x0a /* Public */,
     102,    0,  672,    2, 0x0a /* Public */,
     103,    1,  673,    2, 0x0a /* Public */,
     105,    1,  676,    2, 0x0a /* Public */,
     106,    1,  679,    2, 0x0a /* Public */,
     107,    3,  682,    2, 0x0a /* Public */,
     109,    0,  689,    2, 0x0a /* Public */,
     109,    1,  690,    2, 0x0a /* Public */,
     110,    0,  693,    2, 0x0a /* Public */,
     111,    0,  694,    2, 0x0a /* Public */,
     112,    0,  695,    2, 0x0a /* Public */,
     113,    0,  696,    2, 0x0a /* Public */,
     114,    0,  697,    2, 0x0a /* Public */,
     115,    0,  698,    2, 0x0a /* Public */,
     116,    0,  699,    2, 0x0a /* Public */,
     117,    0,  700,    2, 0x0a /* Public */,
     118,    0,  701,    2, 0x0a /* Public */,
     119,    0,  702,    2, 0x0a /* Public */,
     120,    2,  703,    2, 0x0a /* Public */,
     124,    0,  708,    2, 0x0a /* Public */,
     125,    0,  709,    2, 0x0a /* Public */,
     126,    1,  710,    2, 0x0a /* Public */,
     129,    0,  713,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::QString, 0x80000000 | 3, 0x80000000 | 3,    2,    2,    2,
    QMetaType::Void, QMetaType::Bool,    2,
    QMetaType::Void, 0x80000000 | 6,    2,
    QMetaType::Void, QMetaType::Bool,    2,
    QMetaType::Void, QMetaType::Bool,    2,
    QMetaType::Void, QMetaType::QString,    2,
    QMetaType::Void, QMetaType::QByteArray,    2,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::QString,    2,    2,    2,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QImage,    2,
    QMetaType::Void, QMetaType::QImage,    2,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,    2,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 20,    2,
    QMetaType::Void,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void, QMetaType::QImage,   24,
    QMetaType::Void, QMetaType::QImage,   24,
    QMetaType::Void, 0x80000000 | 27, 0x80000000 | 28,   24,   29,
    QMetaType::Void, QMetaType::QImage, 0x80000000 | 31, 0x80000000 | 31,   24,   32,   33,
    QMetaType::Void, QMetaType::QImage,   24,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Int,
    QMetaType::Void, QMetaType::QString,   42,
    QMetaType::Void, QMetaType::QPoint,   44,
    QMetaType::Void, QMetaType::QPoint,   44,
    QMetaType::Void, QMetaType::QPoint,   44,
    QMetaType::Void, QMetaType::QString,    2,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 50,   51,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   58,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Bool,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 71,   72,
    QMetaType::Void, QMetaType::Int, QMetaType::Float, QMetaType::Float,   74,   75,   76,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 81, QMetaType::Int,   82,   58,
    QMetaType::Void, QMetaType::QPoint,    2,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::QString,   91,   92,   93,
    QMetaType::Void, QMetaType::QString,   91,
    QMetaType::Void, QMetaType::QString,   91,
    QMetaType::QString, QMetaType::QString,   91,
    QMetaType::Void, QMetaType::QString, QMetaType::QString,   91,   98,
    QMetaType::Void, QMetaType::QString,   91,
    QMetaType::Void, QMetaType::QString, QMetaType::QString,   91,  101,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,  104,
    QMetaType::Void, QMetaType::QString,  104,
    QMetaType::Void, QMetaType::QString,   98,
    QMetaType::Bool, QMetaType::QString, QMetaType::QString, 0x80000000 | 71,   91,   98,  108,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,    2,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 121, 0x80000000 | 121,  122,  123,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 127,  128,
    QMetaType::Void,

       0        // eod
};

void DeformationDetect::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        DeformationDetect *_t = static_cast<DeformationDetect *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->curve_data_show_signal((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< std::vector<cv::KeyPoint>(*)>(_a[2])),(*reinterpret_cast< std::vector<cv::KeyPoint>(*)>(_a[3]))); break;
        case 1: _t->pen_isopen_signal((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 2: _t->pen_type_signal((*reinterpret_cast< PainterType(*)>(_a[1]))); break;
        case 3: _t->save_image_signal((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 4: _t->is_show_image_signal((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 5: _t->send_backend_signal((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 6: _t->send_img_signal((*reinterpret_cast< QByteArray(*)>(_a[1]))); break;
        case 7: _t->add_curise_data_signal((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< QString(*)>(_a[2])),(*reinterpret_cast< QString(*)>(_a[3]))); break;
        case 8: _t->clear_painter_signal(); break;
        case 9: _t->update_image_signal((*reinterpret_cast< QImage(*)>(_a[1]))); break;
        case 10: _t->update_calib_image_signal((*reinterpret_cast< QImage(*)>(_a[1]))); break;
        case 11: _t->read_focus_signal(); break;
        case 12: _t->read_focus_signal((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 13: _t->show_curve_signal(); break;
        case 14: _t->clear_widget_signal(); break;
        case 15: _t->clear_curve_signal(); break;
        case 16: _t->update_region_signal((*reinterpret_cast< std::vector<QPoint>(*)>(_a[1]))); break;
        case 17: _t->update_all_region_signal(); break;
        case 18: _t->invoke_infer_signal(); break;
        case 19: _t->show_image((*reinterpret_cast< QImage(*)>(_a[1]))); break;
        case 20: _t->show_image_thread((*reinterpret_cast< QImage(*)>(_a[1]))); break;
        case 21: _t->show_mat_image((*reinterpret_cast< cv::Mat(*)>(_a[1])),(*reinterpret_cast< QLabel*(*)>(_a[2]))); break;
        case 22: _t->painter_play_image((*reinterpret_cast< QImage(*)>(_a[1])),(*reinterpret_cast< std::vector<QPointF>(*)>(_a[2])),(*reinterpret_cast< std::vector<QPointF>(*)>(_a[3]))); break;
        case 23: _t->painter_play_image((*reinterpret_cast< QImage(*)>(_a[1]))); break;
        case 24: _t->MaxMinWidget(); break;
        case 25: _t->on_lens_control_clicked(); break;
        case 26: _t->on_camera_calib_clicked(); break;
        case 27: _t->on_snap_image_clicked(); break;
        case 28: _t->on_save_data_clicked(); break;
        case 29: _t->on_camera_config_clicked(); break;
        case 30: { int _r = _t->on_open_camera_clcked();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 31: _t->display_time_slot((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 32: _t->StartPointSlot((*reinterpret_cast< QPoint(*)>(_a[1]))); break;
        case 33: _t->StopPointSlot((*reinterpret_cast< QPoint(*)>(_a[1]))); break;
        case 34: _t->ReleasePointSlot((*reinterpret_cast< QPoint(*)>(_a[1]))); break;
        case 35: _t->PointTextChangeSlot((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 36: _t->RgihtMouseSlot(); break;
        case 37: _t->RgihtPolygonMouseSlot((*reinterpret_cast< QVector<QPointF>(*)>(_a[1]))); break;
        case 38: _t->on_add_pre_point_btn_clicked(); break;
        case 39: _t->on_add_defpre_point_btn_clicked(); break;
        case 40: _t->open_pre_piont_lists(); break;
        case 41: _t->loop_detect_config(); break;
        case 42: _t->warnning_config(); break;
        case 43: _t->ModelSelect((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 44: _t->on_paint_polygon_btn_clicked(); break;
        case 45: _t->on_paint_ellipse_btn_clicked(); break;
        case 46: _t->on_paint_rect_btn_clicked(); break;
        case 47: _t->on_paint_line_btn_clicked(); break;
        case 48: _t->on_paint_delete_btn_clicked(); break;
        case 49: _t->on_add_feture_point_btn_clicked(); break;
        case 50: _t->start_close_add_region_detect_thread_slot(); break;
        case 51: _t->display_curve_slot(); break;
        case 52: { bool _r = _t->update_curise_region();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 53: _t->updata_cureve_name(); break;
        case 54: _t->painter_all_region(); break;
        case 55: _t->python_ansys_param((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 56: _t->show_tansformer_value_slot((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< float(*)>(_a[2])),(*reinterpret_cast< float(*)>(_a[3]))); break;
        case 57: _t->start_detect_thread_solt(); break;
        case 58: _t->on_send_tcpdata_btn_clicked(); break;
        case 59: _t->on_show_curve_widget_btn_clicked(); break;
        case 60: _t->checkself((*reinterpret_cast< QTreeWidgetItem*(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2]))); break;
        case 61: _t->popMenu((*reinterpret_cast< const QPoint(*)>(_a[1]))); break;
        case 62: _t->deleteItem(); break;
        case 63: _t->userClicked(); break;
        case 64: _t->WriteXmlData(); break;
        case 65: _t->WriteCruiseData(); break;
        case 66: _t->ReadXmlData(); break;
        case 67: _t->ReadCruiseData(); break;
        case 68: _t->add_curise_data_slot((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< QString(*)>(_a[2])),(*reinterpret_cast< QString(*)>(_a[3]))); break;
        case 69: _t->updata_tree_curise_data((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 70: _t->update_tree_curise_slot((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 71: { QString _r = _t->init_tree_curise_region((*reinterpret_cast< QString(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< QString*>(_a[0]) = std::move(_r); }  break;
        case 72: _t->update_tree_curise_region((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< QString(*)>(_a[2]))); break;
        case 73: _t->reduce_tree_curise_slot((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 74: _t->add_pre_curise_point_slot((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< QString(*)>(_a[2]))); break;
        case 75: _t->on_pushButton_clicked(); break;
        case 76: _t->init_curise_xml_file((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 77: _t->make_curise_xml_file((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 78: _t->add_curise_region((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 79: { bool _r = _t->region_clicked_cureve_show((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< QString(*)>(_a[2])),(*reinterpret_cast< QString(*)>(_a[3])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 80: _t->read_lens_focus_slot(); break;
        case 81: _t->read_lens_focus_slot((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 82: _t->on_start_calib_btn_clicked(); break;
        case 83: _t->on_calib_param_btn_clicked(); break;
        case 84: _t->on_finish_calib_btn_clicked(); break;
        case 85: _t->on_delete_points_btn_clicked(); break;
        case 86: _t->delete_all_calib(); break;
        case 87: _t->on_exist_calib_btn_clicked(); break;
        case 88: _t->on_add_first_point_btn_clicked(); break;
        case 89: _t->on_add_second_point_btn_clicked(); break;
        case 90: _t->on_add_third_point_btn_clicked(); break;
        case 91: _t->on_add_fourth_point_btn_clicked(); break;
        case 92: _t->cal_calibration_param((*reinterpret_cast< std::vector<cv::Point2f>(*)>(_a[1])),(*reinterpret_cast< std::vector<cv::Point2f>(*)>(_a[2]))); break;
        case 93: _t->start_infer_slot(); break;
        case 94: _t->update_curve_show_slot(); break;
        case 95: _t->resizeEvent((*reinterpret_cast< QResizeEvent*(*)>(_a[1]))); break;
        case 96: _t->on_detect_btn_clicked(); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 21:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 1:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QLabel* >(); break;
            }
            break;
        case 37:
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
            typedef void (DeformationDetect::*_t)(QString , std::vector<cv::KeyPoint> , std::vector<cv::KeyPoint> );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DeformationDetect::curve_data_show_signal)) {
                *result = 0;
                return;
            }
        }
        {
            typedef void (DeformationDetect::*_t)(bool );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DeformationDetect::pen_isopen_signal)) {
                *result = 1;
                return;
            }
        }
        {
            typedef void (DeformationDetect::*_t)(PainterType );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DeformationDetect::pen_type_signal)) {
                *result = 2;
                return;
            }
        }
        {
            typedef void (DeformationDetect::*_t)(bool );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DeformationDetect::save_image_signal)) {
                *result = 3;
                return;
            }
        }
        {
            typedef void (DeformationDetect::*_t)(bool );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DeformationDetect::is_show_image_signal)) {
                *result = 4;
                return;
            }
        }
        {
            typedef void (DeformationDetect::*_t)(QString );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DeformationDetect::send_backend_signal)) {
                *result = 5;
                return;
            }
        }
        {
            typedef void (DeformationDetect::*_t)(QByteArray );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DeformationDetect::send_img_signal)) {
                *result = 6;
                return;
            }
        }
        {
            typedef void (DeformationDetect::*_t)(QString , QString , QString );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DeformationDetect::add_curise_data_signal)) {
                *result = 7;
                return;
            }
        }
        {
            typedef void (DeformationDetect::*_t)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DeformationDetect::clear_painter_signal)) {
                *result = 8;
                return;
            }
        }
        {
            typedef void (DeformationDetect::*_t)(QImage );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DeformationDetect::update_image_signal)) {
                *result = 9;
                return;
            }
        }
        {
            typedef void (DeformationDetect::*_t)(QImage );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DeformationDetect::update_calib_image_signal)) {
                *result = 10;
                return;
            }
        }
        {
            typedef void (DeformationDetect::*_t)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DeformationDetect::read_focus_signal)) {
                *result = 11;
                return;
            }
        }
        {
            typedef void (DeformationDetect::*_t)(QString );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DeformationDetect::read_focus_signal)) {
                *result = 12;
                return;
            }
        }
        {
            typedef void (DeformationDetect::*_t)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DeformationDetect::show_curve_signal)) {
                *result = 13;
                return;
            }
        }
        {
            typedef void (DeformationDetect::*_t)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DeformationDetect::clear_widget_signal)) {
                *result = 14;
                return;
            }
        }
        {
            typedef void (DeformationDetect::*_t)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DeformationDetect::clear_curve_signal)) {
                *result = 15;
                return;
            }
        }
        {
            typedef void (DeformationDetect::*_t)(std::vector<QPoint> );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DeformationDetect::update_region_signal)) {
                *result = 16;
                return;
            }
        }
        {
            typedef void (DeformationDetect::*_t)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DeformationDetect::update_all_region_signal)) {
                *result = 17;
                return;
            }
        }
        {
            typedef void (DeformationDetect::*_t)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DeformationDetect::invoke_infer_signal)) {
                *result = 18;
                return;
            }
        }
    }
}

const QMetaObject DeformationDetect::staticMetaObject = {
    { &QMainWindow::staticMetaObject, qt_meta_stringdata_DeformationDetect.data,
      qt_meta_data_DeformationDetect,  qt_static_metacall, nullptr, nullptr}
};


const QMetaObject *DeformationDetect::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *DeformationDetect::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_DeformationDetect.stringdata0))
        return static_cast<void*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int DeformationDetect::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 97)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 97;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 97)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 97;
    }
    return _id;
}

// SIGNAL 0
void DeformationDetect::curve_data_show_signal(QString _t1, std::vector<cv::KeyPoint> _t2, std::vector<cv::KeyPoint> _t3)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void DeformationDetect::pen_isopen_signal(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void DeformationDetect::pen_type_signal(PainterType _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void DeformationDetect::save_image_signal(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void DeformationDetect::is_show_image_signal(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}

// SIGNAL 5
void DeformationDetect::send_backend_signal(QString _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}

// SIGNAL 6
void DeformationDetect::send_img_signal(QByteArray _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}

// SIGNAL 7
void DeformationDetect::add_curise_data_signal(QString _t1, QString _t2, QString _t3)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 7, _a);
}

// SIGNAL 8
void DeformationDetect::clear_painter_signal()
{
    QMetaObject::activate(this, &staticMetaObject, 8, nullptr);
}

// SIGNAL 9
void DeformationDetect::update_image_signal(QImage _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 9, _a);
}

// SIGNAL 10
void DeformationDetect::update_calib_image_signal(QImage _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 10, _a);
}

// SIGNAL 11
void DeformationDetect::read_focus_signal()
{
    QMetaObject::activate(this, &staticMetaObject, 11, nullptr);
}

// SIGNAL 12
void DeformationDetect::read_focus_signal(QString _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 12, _a);
}

// SIGNAL 13
void DeformationDetect::show_curve_signal()
{
    QMetaObject::activate(this, &staticMetaObject, 13, nullptr);
}

// SIGNAL 14
void DeformationDetect::clear_widget_signal()
{
    QMetaObject::activate(this, &staticMetaObject, 14, nullptr);
}

// SIGNAL 15
void DeformationDetect::clear_curve_signal()
{
    QMetaObject::activate(this, &staticMetaObject, 15, nullptr);
}

// SIGNAL 16
void DeformationDetect::update_region_signal(std::vector<QPoint> _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 16, _a);
}

// SIGNAL 17
void DeformationDetect::update_all_region_signal()
{
    QMetaObject::activate(this, &staticMetaObject, 17, nullptr);
}

// SIGNAL 18
void DeformationDetect::invoke_infer_signal()
{
    QMetaObject::activate(this, &staticMetaObject, 18, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
