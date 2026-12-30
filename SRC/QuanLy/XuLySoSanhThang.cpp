#include "XuLySoSanhThang.h"

#include <cstring>

// ============================================================
// THANH VIEN 4 - MUC 4: SO SANH THANG
// Chi viet code C++ thuan (struct, mang tinh, char[]).
// Khong include Qt hoac STL container dong trong tep nay.
// ============================================================

KetQuaSoSanhHaiThang soSanhHaiThang(const DanhSachGiaoDich& ds, int thangMot, int namMot, int thangHai, int namHai) {
    // TODO (TV4):
    // 1. Khoi tao ketQua, gan thangMot, namMot, thangHai, namHai.
    // 2. Duyet ds.danhSach[0..ds.soLuong-1]:
    //    - Neu trung thangMot/namMot: cong vao tongThuThangMot hoac tongChiThangMot.
    //    - Neu trung thangHai/namHai: cong vao tongThuThangHai hoac tongChiThangHai.
    //    - Voi giao dich LOAICHI cua mot trong hai thang, gom them vao chiTietDanhMuc[]
    //      (cong tienThangMot hoac tienThangHai cho dung tenDanhMuc).
    // 3. Tinh chenhLech = tienThangHai - tienThangMot cho tung danh muc.
    // 4. Tinh chenhLechChi = tongChiThangHai - tongChiThangMot.
    // 5. Tinh phanTramThayDoiChi (neu tongChiThangMot > 0 thi (chenhLechChi / tongChiThangMot) * 100.0).
    // 6. Tra ve ketQua.

    
    (void)ds;

    KetQuaSoSanhHaiThang ketQua;
    std::memset(&ketQua, 0, sizeof(ketQua));
    ketQua.thangMot = thangMot;
    ketQua.namMot = namMot;
    ketQua.thangHai = thangHai;
    ketQua.namHai = namHai;
    return ketQua;
}

BangSoSanhNam thongKeMuoiHaiThang(const DanhSachGiaoDich& ds, int nam) {
    // TODO (TV4):
    // 1. Khoi tao bang.nam = nam va danhSachThang[i].thang = i + 1 (tongThu = 0, tongChi = 0).
    // 2. Duyet ds.danhSach[0..ds.soLuong-1], neu ngayThucHien.nam == nam va thang trong [1..12]:
    //    cong don soTien vao tongThu hoac tongChi cua thang tuong ung (chi so thang - 1).
    // 3. Tra ve bang.
    (void)ds;

    BangSoSanhNam bang;
    std::memset(&bang, 0, sizeof(bang));
    bang.nam = nam;
    for (int i = 0; i < 12; ++i) {
        bang.danhSachThang[i].thang = i + 1;
    }
    return bang;
}

int timThangChiNhieuNhat(const BangSoSanhNam& bang) {
    // TODO (TV4):
    // Tim thang (1..12) co tongChi lon nhat (> 0).
    // Neu tat ca 12 thang deu co tongChi <= 0 thi tra ve 0.
    (void)bang;
    return 0;
}
