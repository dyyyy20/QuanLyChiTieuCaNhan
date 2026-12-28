#include "XuLyLichSuChiTieu.h"

// ============================================================
// THANH VIEN 3 - MUC 3: LICH SU CHI TIEU
// Chi viet code C++ thuan (struct, mang tinh, char[]).
// Khong include Qt hoac STL container dong trong tep nay.
// ============================================================

int kiemTraNgayHopLe(const NgayThang& nt) {
    // TODO (TV3):
    // 1. Kiem tra nam >= 1900 (hoac > 0) va thang nam trong [1..12].
    // 2. Xac dinh so ngay toi da trong thang (xu ly thang 2 nam nhuan: 29 ngay).
    // 3. Neu ngay nam trong [1..soNgayToiDa] tra ve 1, nguoc lai tra ve 0.
    (void)nt;
    return 0;
}

int themGiaoDich(DanhSachGiaoDich& ds, const GiaoDich& gdMoi) {
    // TODO (TV3):
    // 1. Kiem tra ds.soLuong < TOIDAGIAODICH.
    // 2. Kiem tra gdMoi.soTien > 0, loaiGiaoDich hop le (LOAICHI hoac LOAITHU),
    //    va kiemTraNgayHopLe(gdMoi.ngayThucHien) == 1.
    // 3. Neu ds.maTiepTheo <= 0 thi gan ds.maTiepTheo = 1.
    // 4. Sao chep gdMoi vao ds.danhSach[ds.soLuong], gan maGiaoDich = ds.maTiepTheo++.
    // 5. Thay ky tu '|' trong ghiChu (neu co) de khong lam hong dinh dang tep CSV.
    // 6. Tang ds.soLuong len 1 va tra ve 1.
    (void)ds;
    (void)gdMoi;
    return 0;
}

int timViTriTheoMa(const DanhSachGiaoDich& ds, int maGiaoDich) {
    // TODO (TV3):
    // Duyet ds.danhSach[0..ds.soLuong-1], neu maGiaoDich khop thi tra ve i.
    // Khong tim thay thi tra ve -1.
    (void)ds;
    (void)maGiaoDich;
    return -1;
}

int suaGiaoDich(DanhSachGiaoDich& ds, int maGiaoDich, const GiaoDich& gdCapNhat) {
    // TODO (TV3):
    // 1. Goi viTri = timViTriTheoMa(ds, maGiaoDich); neu viTri < 0 tra ve 0.
    // 2. Kiem tra du lieu hop le (soTien > 0, ngay hop le, loaiGiaoDich hop le).
    // 3. Cap nhat ds.danhSach[viTri] nhung giu nguyen maGiaoDich cu.
    // 4. Tra ve 1.
    (void)ds;
    (void)maGiaoDich;
    (void)gdCapNhat;
    return 0;
}

int xoaGiaoDich(DanhSachGiaoDich& ds, int maGiaoDich) {
    // TODO (TV3):
    // 1. Goi viTri = timViTriTheoMa(ds, maGiaoDich); neu viTri < 0 tra ve 0.
    // 2. Dich trai cac phan tu tu viTri + 1 den ds.soLuong - 1 ve truoc 1 o.
    // 3. Giam ds.soLuong di 1 va tra ve 1.
    (void)ds;
    (void)maGiaoDich;
    return 0;
}

int locVaTimKiemGiaoDich(const DanhSachGiaoDich& ds, const BoLocLichSu& boLoc, GiaoDich ketQua[], int toiDaKetQua) {
    // TODO (TV3):
    // 1. Khoi tao dem = 0.
    // 2. Duyet ds.danhSach[0..ds.soLuong-1], kiem tra lan luot cac dieu kien:
    //    - boLoc.loaiGiaoDich == -1 hoac khop loaiGiaoDich.
    //    - boLoc.danhMuc rong "" hoac strcmp khop danhMuc.
    //    - boLoc.thang == 0 hoac khop ngayThucHien.thang.
    //    - boLoc.nam == 0 hoac khop ngayThucHien.nam.
    //    - boLoc.tuKhoa rong "" hoac xuat hien (khong phan biet hoa/thuong) trong ghiChu hoac danhMuc.
    // 3. Neu khop va dem < toiDaKetQua thi chep vao ketQua[dem++].
    // 4. Tra ve dem.
    (void)ds;
    (void)boLoc;
    (void)ketQua;
    (void)toiDaKetQua;
    return 0;
}

void sapXepGiaoDich(GiaoDich mang[], int soLuong, int kieuSapXep) {
    // TODO (TV3):
    // Sap xep mang[0..soLuong-1] theo kieuSapXep:
    //   0 = moi nhat truoc (so sanh nam, thang, ngay, sau do maGiaoDich giam dan)
    //   1 = cu nhat truoc
    //   2 = soTien giam dan
    //   3 = soTien tang dan
    (void)mang;
    (void)soLuong;
    (void)kieuSapXep;
}
