#pragma once

#include <QFrame>

#include "DuLieuChung.h"

class BieuDoVeTay;
class QComboBox;
class QLabel;
class QPushButton;
class QSpinBox;
class QTableWidget;

class KhungThongKeChiTieu : public QFrame {
    Q_OBJECT

public:
    explicit KhungThongKeChiTieu(DuLieuUngDung* duLieuGoc, QWidget* cha = nullptr);

    void capNhatHienThi();
    void datCheDoToi(int cheDoToi);

private:
    DuLieuUngDung* duLieu;
    QComboBox* oChonLoai;
    QSpinBox* oChonThang;
    QSpinBox* oChonNam;
    QPushButton* nutThongKe;
    BieuDoVeTay* bieuDoTron;
    QTableWidget* bangThongKe;
    QLabel* nhanNhieuNhat;
    QLabel* nhanItNhat;
};
