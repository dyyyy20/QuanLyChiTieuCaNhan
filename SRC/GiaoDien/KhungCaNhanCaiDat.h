#pragma once

#include <QFrame>
#include <QString>

#include "DuLieuChung.h"

class QComboBox;
class QDoubleSpinBox;
class QLineEdit;
class QPushButton;
class QRadioButton;
class QTableWidget;

class KhungCaNhanCaiDat : public QFrame {
    Q_OBJECT

public:
    explicit KhungCaNhanCaiDat(DuLieuUngDung* duLieuGoc, const QString& duongDanDuLieu, QWidget* cha = nullptr);

    void capNhatHienThi();

signals:
    void duLieuDaThayDoi();
    void cheDoToiDaDoi(int cheDoToi);

private:
    void xuLyLuuCaiDat();
    void xuLyThemDanhMuc();
    void xuLyXoaDanhMuc();
    void xuLyLuuTep();
    void xuLyNapTep();
    void xuLyDatLaiMacDinh();

    DuLieuUngDung* duLieu;
    QString thuMucDuLieu;

    // Cai dat ca nhan
    QLineEdit* oTenNguoiDung;
    QDoubleSpinBox* oHanMucThang;
    QComboBox* oDonViTienTe;
    QDoubleSpinBox* oTyGiaUsd;
    QRadioButton* nutSang;
    QRadioButton* nutToi;
    QPushButton* nutLuuCaiDat;

    // Quan ly danh muc
    QLineEdit* oTenDanhMucMoi;
    QComboBox* oLoaiDanhMucMoi;
    QPushButton* nutThemDanhMuc;
    QTableWidget* bangDanhMuc;
    QPushButton* nutXoaDanhMuc;

    // Quan ly tep du lieu
    QPushButton* nutLuuTep;
    QPushButton* nutNapTep;
    QPushButton* nutDatLai;
};
