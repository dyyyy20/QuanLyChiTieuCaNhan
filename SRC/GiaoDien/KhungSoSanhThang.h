#pragma once

#include <QFrame>

#include "DuLieuChung.h"

class BieuDoVeTay;
class QLabel;
class QPushButton;
class QSpinBox;
class QTableWidget;

class KhungSoSanhThang : public QFrame {
    Q_OBJECT

public:
    explicit KhungSoSanhThang(DuLieuUngDung* duLieuGoc, QWidget* cha = nullptr);

    void capNhatHienThi();
    void datCheDoToi(int cheDoToi);

private:
    DuLieuUngDung* duLieu;
    QSpinBox* oThangMot;
    QSpinBox* oNamMot;
    QSpinBox* oThangHai;
    QSpinBox* oNamHai;
    QSpinBox* oNamBieuDo;
    QPushButton* nutSoSanh;
    QLabel* nhanTomTatChi;
    QLabel* nhanThangCaoNhat;
    BieuDoVeTay* bieuDoCot;
    QTableWidget* bangSoSanh;
};
