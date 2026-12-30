#include "XuLySoSanhThang.h"

#include <cstring>

// ============================================================
// THANH VIEN 4 - MUC 4: SO SANH THANG
// Chi viet code C++ thuan (struct, mang tinh, char[]).
// Khong include Qt hoac STL container dong trong tep nay.
// ============================================================

// Tim danh muc trong bang chi tiet, chua co thi them moi.
// Tra ve chi so, hoac -1 neu mang da day.
static int timHoacThemDanhMuc(KetQuaSoSanhHaiThang& kq, const char* ten) {
    const int sucChua = static_cast<int>(sizeof(kq.chiTietDanhMuc) / sizeof(kq.chiTietDanhMuc[0]));
    const size_t doDaiToiDa = sizeof(kq.chiTietDanhMuc[0].tenDanhMuc) - 1;

    for (int i = 0; i < kq.soLuongDanhMuc; ++i) {
        if (std::strncmp(kq.chiTietDanhMuc[i].tenDanhMuc, ten, doDaiToiDa) == 0) {
            return i;
        }
    }
    if (kq.soLuongDanhMuc >= sucChua) {
        return -1;
    }
    // ketQua da duoc memset 0 nen chuoi luon co ky tu ket thuc
    std::strncpy(kq.chiTietDanhMuc[kq.soLuongDanhMuc].tenDanhMuc, ten, doDaiToiDa);
    return kq.soLuongDanhMuc++;
}

KetQuaSoSanhHaiThang soSanhHaiThang(const DanhSachGiaoDich& ds, int thangMot, int namMot, int thangHai, int namHai) {
    KetQuaSoSanhHaiThang ketQua;
    std::memset(&ketQua, 0, sizeof(ketQua));
    ketQua.thangMot = thangMot;
    ketQua.namMot = namMot;
    ketQua.thangHai = thangHai;
    ketQua.namHai = namHai;

    for (int i = 0; i < ds.soLuong; ++i) {
        const auto& gd = ds.danhSach[i];
        const bool thuocThangMot = gd.ngayThucHien.thang == thangMot && gd.ngayThucHien.nam == namMot;
        const bool thuocThangHai = gd.ngayThucHien.thang == thangHai && gd.ngayThucHien.nam == namHai;
        if (!thuocThangMot && !thuocThangHai) {
            continue;
        }

        const bool laChi = gd.loaiGiaoDich == LOAICHI;

        // Hai if rieng: neu chon trung mot thang thi ca hai cot deu dung
        if (thuocThangMot) {
            if (laChi) ketQua.tongChiThangMot += gd.soTien;
            else       ketQua.tongThuThangMot += gd.soTien;
        }
        if (thuocThangHai) {
            if (laChi) ketQua.tongChiThangHai += gd.soTien;
            else       ketQua.tongThuThangHai += gd.soTien;
        }

        if (laChi) {
            const int viTri = timHoacThemDanhMuc(ketQua, gd.danhMuc);
            if (viTri >= 0) {
                if (thuocThangMot) ketQua.chiTietDanhMuc[viTri].tienThangMot += gd.soTien;
                if (thuocThangHai) ketQua.chiTietDanhMuc[viTri].tienThangHai += gd.soTien;
            }
        }
    }

    for (int i = 0; i < ketQua.soLuongDanhMuc; ++i) {
        ketQua.chiTietDanhMuc[i].chenhLech =
            ketQua.chiTietDanhMuc[i].tienThangHai - ketQua.chiTietDanhMuc[i].tienThangMot;
    }

    ketQua.chenhLechChi = ketQua.tongChiThangHai - ketQua.tongChiThangMot;
    if (ketQua.tongChiThangMot > 0) {
        ketQua.phanTramThayDoiChi = (ketQua.chenhLechChi / ketQua.tongChiThangMot) * 100.0;
    }
    return ketQua;
}

BangSoSanhNam thongKeMuoiHaiThang(const DanhSachGiaoDich& ds, int nam) {
    BangSoSanhNam bang;
    std::memset(&bang, 0, sizeof(bang));
    bang.nam = nam;
    for (int i = 0; i < 12; ++i) {
        bang.danhSachThang[i].thang = i + 1;
    }

    for (int i = 0; i < ds.soLuong; ++i) {
        const auto& gd = ds.danhSach[i];
        const int thang = gd.ngayThucHien.thang;
        if (gd.ngayThucHien.nam != nam || thang < 1 || thang > 12) {
            continue;
        }
        if (gd.loaiGiaoDich == LOAICHI) bang.danhSachThang[thang - 1].tongChi += gd.soTien;
        else                    bang.danhSachThang[thang - 1].tongThu += gd.soTien;
    }
    return bang;
}

int timThangChiNhieuNhat(const BangSoSanhNam& bang) {
    int thangMax = 0;
    double chiMax = 0;
    for (int i = 0; i < 12; ++i) {
        if (bang.danhSachThang[i].tongChi > chiMax) {
            chiMax = bang.danhSachThang[i].tongChi;
            thangMax = bang.danhSachThang[i].thang;
        }
    }
    return thangMax;
}