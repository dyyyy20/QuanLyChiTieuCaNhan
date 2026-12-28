#include "XuLyThongKeChiTieu.h"

#include <cstring>

// ============================================================
// THANH VIEN 2 - MUC 2: THONG KE CHI TIEU
// Chi viet code C++ thuan (struct, mang tinh, char[]).
// Khong include Qt hoac STL container dong trong tep nay.
// ============================================================

KetQuaThongKe thongKeTheoDanhMuc(const DanhSachGiaoDich& ds, int loaiGiaoDich, int thang, int nam) {
    // TODO (TV2):
    // 1. Khoi tao ketQua rong (soLuongMuc = 0, tongTienTatCa = 0.0, viTriNhieuNhat = -1, viTriItNhat = -1).
    // 2. Duyet ds.danhSach[0..ds.soLuong-1]:
    //    - Loc theo loaiGiaoDich, thang (0 = tat ca), nam (0 = tat ca).
    //    - Tim xem danhMuc da ton tai trong ketQua.danhSachMuc chua (dung strcmp).
    //    - Neu da co: cong don tongTien va tang soGiaoDich.
    //    - Neu chua co va soLuongMuc < TOIDADANHMUC: them muc moi (nho strncpy va gan '\0').
    //    - Cong don ketQua.tongTienTatCa.
    // 3. Sau khi gom xong, neu tongTienTatCa > 0, tinh phanTram = (tongTien / tongTienTatCa) * 100.0 cho tung muc.
    // 4. Tra ve ketQua.
    (void)ds;
    (void)loaiGiaoDich;
    (void)thang;
    (void)nam;

    KetQuaThongKe ketQua;
    std::memset(&ketQua, 0, sizeof(ketQua));
    ketQua.viTriNhieuNhat = -1;
    ketQua.viTriItNhat = -1;
    return ketQua;
}

void sapXepThongKeGiamDan(KetQuaThongKe& ketQua) {
    // TODO (TV2):
    // 1. Dung Bubble Sort hoac Selection Sort sap xep ketQua.danhSachMuc[0..ketQua.soLuongMuc-1]
    //    giam dan theo truong tongTien.
    // 2. Goi lai timDanhMucNhieuVaItNhat(ketQua) neu can giu dung chi so sau khi sap xep.
    (void)ketQua;
}

void timDanhMucNhieuVaItNhat(KetQuaThongKe& ketQua) {
    // TODO (TV2):
    // 1. Neu ketQua.soLuongMuc <= 0: gan viTriNhieuNhat = -1, viTriItNhat = -1 roi return.
    // 2. Khoi tao viTriNhieuNhat = 0, viTriItNhat = 0.
    // 3. Duyet i tu 1 den ketQua.soLuongMuc - 1 de cap nhat chi so lon nhat va nho nhat theo tongTien.
    (void)ketQua;
}
