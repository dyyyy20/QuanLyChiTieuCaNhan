#include "XuLyTongQuan.h"

#include <cstring>

// ============================================================
// THANH VIEN 1 - MUC 1: TONG QUAN
// Chi viet code C++ thuan (struct, mang tinh, char[]).
// Khong include Qt hoac STL container dong trong tep nay.
// ============================================================

double tinhTongThu(const DanhSachGiaoDich& ds, int thang, int nam) {
    // TODO (TV1):
    // 1. Duyet tu i = 0 den ds.soLuong - 1.
    // 2. Neu ds.danhSach[i].loaiGiaoDich == LOAITHU:
    //    - Neu (thang == 0 || ds.danhSach[i].ngayThucHien.thang == thang)
    //      va (nam == 0 || ds.danhSach[i].ngayThucHien.nam == nam)
    //      thi cong don ds.danhSach[i].soTien vao tong.
    // 3. Tra ve tong.
    (void)ds;
    (void)thang;
    (void)nam;
    return 0.0;
}

double tinhTongChi(const DanhSachGiaoDich& ds, int thang, int nam) {
    // TODO (TV1):
    // Tuong tu tinhTongThu, nhung loc ds.danhSach[i].loaiGiaoDich == LOAICHI.
    (void)ds;
    (void)thang;
    (void)nam;
    return 0.0;
}

int timGiaoDichChiLonNhat(const DanhSachGiaoDich& ds, int thang, int nam, GiaoDich& ketQua) {
    // TODO (TV1):
    // 1. Khoi tao bien coTimThay = 0.
    // 2. Duyet ds.danhSach[0..ds.soLuong-1], chi xet LOAICHI va khop thang/nam (0 = tat ca).
    // 3. Neu chua tim thay hoac soTien lon hon ketQua.soTien thi cap nhat ketQua va coTimThay = 1.
    // 4. Tra ve coTimThay.
    (void)ds;
    (void)thang;
    (void)nam;
    std::memset(&ketQua, 0, sizeof(ketQua));
    return 0;
}

ThongTinTongQuan tinhThongTinTongQuan(const DuLieuUngDung& duLieu, int thangHienTai, int namHienTai) {
    // TODO (TV1):
    // 1. Goi tinhTongThu va tinhTongChi theo thangHienTai, namHienTai (hoac toan bo tuy quy uoc nhom).
    // 2. Tinh soDu = tongThu - tongChi.
    // 3. Tinh tongChiThangHienTai va so sanh voi duLieu.caiDat.hanMucThang:
    //    - Neu hanMucThang > 0: phanTramHanMuc = (tongChiThangHienTai / hanMucThang) * 100.0
    //    - Neu tongChiThangHienTai > hanMucThang: vuotHanMuc = 1, nguoc lai = 0.
    // 4. Dien tongSoGiaoDich (so giao dich trong thang hoac toan bo).
    // 5. Goi timGiaoDichChiLonNhat de dien giaoDichChiLonNhat va coGiaoDichChiLonNhat.
    (void)duLieu;
    (void)thangHienTai;
    (void)namHienTai;

    ThongTinTongQuan ketQua;
    std::memset(&ketQua, 0, sizeof(ketQua));
    return ketQua;
}
