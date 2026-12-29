#include "XuLyThongKeChiTieu.h"

#include <cstring>

// THANH VIEN 2 - MUC 2: THONG KE CHI TIEU

KetQuaThongKe thongKeTheoDanhMuc(const DanhSachGiaoDich& ds, int loaiGiaoDich, int thang, int nam) {
    KetQuaThongKe ketQua;
    std::memset(&ketQua, 0, sizeof(ketQua));
    ketQua.viTriNhieuNhat = -1;
    ketQua.viTriItNhat = -1;

    for (int i = 0; i < ds.soLuong; ++i) {
        const GiaoDich& gd = ds.danhSach[i];

        // Loc theo loai, thang, nam (0 = tat ca)
        if (gd.loaiGiaoDich != loaiGiaoDich) continue;
        if (thang != 0 && gd.ngayThucHien.thang != thang) continue;
        if (nam != 0 && gd.ngayThucHien.nam != nam) continue;

        // Tim danh muc da co trong ket qua chua
        int viTri = -1;
        for (int j = 0; j < ketQua.soLuongMuc; ++j) {
            if (std::strcmp(ketQua.danhSachMuc[j].tenDanhMuc, gd.danhMuc) == 0) {
                viTri = j;
                break;
            }
        }

        // Chua co thi them muc moi
        if (viTri == -1) {
            if (ketQua.soLuongMuc >= TOIDADANHMUC) continue;
            viTri = ketQua.soLuongMuc++;
            std::strncpy(ketQua.danhSachMuc[viTri].tenDanhMuc, gd.danhMuc, DODAIDANHMUC - 1);
            ketQua.danhSachMuc[viTri].tenDanhMuc[DODAIDANHMUC - 1] = '\0';
        }

        ketQua.danhSachMuc[viTri].tongTien += gd.soTien;
        ketQua.danhSachMuc[viTri].soGiaoDich++;
        ketQua.tongTienTatCa += gd.soTien;
    }

    // Tinh phan tram
    if (ketQua.tongTienTatCa > 0) {
        for (int j = 0; j < ketQua.soLuongMuc; ++j) {
            ketQua.danhSachMuc[j].phanTram = ketQua.danhSachMuc[j].tongTien / ketQua.tongTienTatCa * 100.0;
        }
    }
    return ketQua;
}

// Selection sort: moi vong dua muc lon nhat con lai len dau
void sapXepThongKeGiamDan(KetQuaThongKe& ketQua) {
    for (int i = 0; i < ketQua.soLuongMuc - 1; ++i) {
        int lonNhat = i;
        for (int j = i + 1; j < ketQua.soLuongMuc; ++j) {
            if (ketQua.danhSachMuc[j].tongTien > ketQua.danhSachMuc[lonNhat].tongTien) {
                lonNhat = j;
            }
        }
        if (lonNhat != i) {
            MucThongKeDanhMuc tam = ketQua.danhSachMuc[i];
            ketQua.danhSachMuc[i] = ketQua.danhSachMuc[lonNhat];
            ketQua.danhSachMuc[lonNhat] = tam;
        }
    }
}

void timDanhMucNhieuVaItNhat(KetQuaThongKe& ketQua) {
    if (ketQua.soLuongMuc <= 0) {
        ketQua.viTriNhieuNhat = -1;
        ketQua.viTriItNhat = -1;
        return;
    }

    ketQua.viTriNhieuNhat = 0;
    ketQua.viTriItNhat = 0;
    for (int i = 1; i < ketQua.soLuongMuc; ++i) {
        if (ketQua.danhSachMuc[i].tongTien > ketQua.danhSachMuc[ketQua.viTriNhieuNhat].tongTien) {
            ketQua.viTriNhieuNhat = i;
        }
        if (ketQua.danhSachMuc[i].tongTien < ketQua.danhSachMuc[ketQua.viTriItNhat].tongTien) {
            ketQua.viTriItNhat = i;
        }
    }
}
