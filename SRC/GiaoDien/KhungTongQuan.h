#pragma once

#include <QFrame>

#include "DuLieuChung.h"

class QLabel;
class QProgressBar;
class QPushButton;
class QSpinBox;

class KhungTongQuan : public QFrame {
    Q_OBJECT

public:
    explicit KhungTongQuan(DuLieuUngDung* duLieuGoc, QWidget* cha = nullptr);

    void capNhatHienThi();

private:
    DuLieuUngDung* duLieu;
    QSpinBox* oChonThang;
    QSpinBox* oChonNam;
    QPushButton* nutLamMoi;
    QLabel* nhanTongThu;
    QLabel* nhanTongChi;
    QLabel* nhanSoDu;
    QLabel* nhanChiLonNhat;
    QLabel* nhanHanMuc;
    QProgressBar* thanhHanMuc;
    QLabel* nhanCanhBao;
};
