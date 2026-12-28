#pragma once

#include <QFrame>

#include "DuLieuChung.h"

class QComboBox;
class QDateEdit;
class QDoubleSpinBox;
class QLineEdit;
class QPushButton;
class QSpinBox;
class QTableWidget;

class KhungLichSuChiTieu : public QFrame {
    Q_OBJECT

public:
    explicit KhungLichSuChiTieu(DuLieuUngDung* duLieuGoc, QWidget* cha = nullptr);

    void capNhatHienThi();

signals:
    void duLieuDaThayDoi();

private:
    void napDanhSachDanhMucForm();
    void napDanhSachDanhMucLoc();
    void xuLyLuuGiaoDich();
    void xuLyHuySua();
    void xuLyChonSua();
    void xuLyXoa();
    void taiBangLichSu();

    DuLieuUngDung* duLieu;
    int maDangSua;

    // Form them / sua
    QComboBox* oLoaiNhap;
    QComboBox* oDanhMucNhap;
    QDoubleSpinBox* oSoTienNhap;
    QDateEdit* oNgayNhap;
    QLineEdit* oGhiChuNhap;
    QPushButton* nutLuuGiaoDich;
    QPushButton* nutHuySua;

    // Thanh tim kiem va loc
    QLineEdit* oTuKhoaLoc;
    QComboBox* oLoaiLoc;
    QComboBox* oDanhMucLoc;
    QSpinBox* oThangLoc;
    QSpinBox* oNamLoc;
    QComboBox* oSapXep;
    QPushButton* nutLoc;

    // Bang va nut thao tac dong
    QTableWidget* bangLichSu;
    QPushButton* nutSuaDong;
    QPushButton* nutXoaDong;
};
