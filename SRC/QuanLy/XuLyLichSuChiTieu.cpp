#include "XuLyLichSuChiTieu.h"
#include <cctype>
#include <cstring>

// ============================================================
// THANH VIEN 3 - MUC 3: LICH SU CHI TIEU
// ============================================================

// Thay ky tu '|' bang khoang trang de tranh hong dinh dang tep CSV
static void lamSachGhiChu(char ghiChu[]) {
    int i = 0;
    while (i < DODAIGHICHU && ghiChu[i] != '\0') {
        if (ghiChu[i] == '|') {
            ghiChu[i] = ' ';
        }
        i++;
    }
}

// Kiem tra chuoi nguon co chua tuKhoa hay khong (khong phan biet hoa/thuong)
static int chuaTuKhoa(const char* nguon, const char* tuKhoa) {
    if (nguon == nullptr || tuKhoa == nullptr) {
        return 0;
    }

    char nguonThuong[DODAIGHICHU];
    char tuKhoaThuong[DODAIGHICHU];

    // Chuyen chuoi nguon sang chu thuong
    int i = 0;
    while (i < DODAIGHICHU - 1 && nguon[i] != '\0') {
        nguonThuong[i] = (char)tolower((unsigned char)nguon[i]);
        i++;
    }
    nguonThuong[i] = '\0';

    // Chuyen tu khoa sang chu thuong
    int j = 0;
    while (j < DODAIGHICHU - 1 && tuKhoa[j] != '\0') {
        tuKhoaThuong[j] = (char)tolower((unsigned char)tuKhoa[j]);
        j++;
    }
    tuKhoaThuong[j] = '\0';

    if (strstr(nguonThuong, tuKhoaThuong) != nullptr) {
        return 1;
    }
    return 0;
}

// So sanh hai moc ngay: tra ve 1 neu a moi hon b, -1 neu a cu hon b, 0 neu cung ngay
static int soSanhNgay(const NgayThang& a, const NgayThang& b) {
    if (a.nam > b.nam) {
        return 1;
    }
    if (a.nam < b.nam) {
        return -1;
    }

    if (a.thang > b.thang) {
        return 1;
    }
    if (a.thang < b.thang) {
        return -1;
    }

    if (a.ngay > b.ngay) {
        return 1;
    }
    if (a.ngay < b.ngay) {
        return -1;
    }

    return 0;
}

// Kiem tra a dang dung truoc b co can doi cho hay khong (1 = can doi, 0 = giu nguyen)
static int canHoanDoi(const GiaoDich& a, const GiaoDich& b, int kieuSapXep) {
    switch (kieuSapXep) {
        case 0: {
            // Moi nhat truoc: doi cho neu a cu hon b, hoac cung ngay nhung maGiaoDich cua a nho hon
            int kqNgay = soSanhNgay(a.ngayThucHien, b.ngayThucHien);
            if (kqNgay == -1) {
                return 1;
            }
            if (kqNgay == 0 && a.maGiaoDich < b.maGiaoDich) {
                return 1;
            }
            return 0;
        }
        case 1: {
            // Cu nhat truoc: doi cho neu a moi hon b, hoac cung ngay nhung maGiaoDich cua a lon hon
            int kqNgay = soSanhNgay(a.ngayThucHien, b.ngayThucHien);
            if (kqNgay == 1) {
                return 1;
            }
            if (kqNgay == 0 && a.maGiaoDich > b.maGiaoDich) {
                return 1;
            }
            return 0;
        }
        case 2: {
            // So tien giam dan: doi cho neu a it tien hon b, hoac bang tien nhung maGiaoDich cua a nho hon
            if (a.soTien < b.soTien) {
                return 1;
            }
            if (a.soTien == b.soTien && a.maGiaoDich < b.maGiaoDich) {
                return 1;
            }
            return 0;
        }
        case 3: {
            // So tien tang dan: doi cho neu a nhieu tien hon b, hoac bang tien nhung maGiaoDich cua a lon hon
            if (a.soTien > b.soTien) {
                return 1;
            }
            if (a.soTien == b.soTien && a.maGiaoDich > b.maGiaoDich) {
                return 1;
            }
            return 0;
        }
        default:
            return 0;
    }
}

int kiemTraNgayHopLe(const NgayThang& nt) {
    // Kiem tra gioi han nam va thang
    if (nt.nam < 1900 || nt.thang < 1 || nt.thang > 12) {
        return 0;
    }

    // Xac dinh so ngay toi da trong thang (tinh ca thang 2 nam nhuan)
    int ngayTrongThang[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if ((nt.nam % 4 == 0 && nt.nam % 100 != 0) || nt.nam % 400 == 0) {
        ngayTrongThang[2] = 29;
    }

    // Kiem tra ngay nam trong khoang hop le
    if (nt.ngay < 1 || nt.ngay > ngayTrongThang[nt.thang]) {
        return 0;
    }

    return 1;
}

int themGiaoDich(DanhSachGiaoDich& ds, const GiaoDich& gdMoi) {
    // Kiem tra suc chua danh sach va tinh hop le cua giao dich moi
    if (ds.soLuong < 0 || ds.soLuong >= TOIDAGIAODICH) {
        return 0;
    }
    if (gdMoi.soTien <= 0 || (gdMoi.loaiGiaoDich != LOAICHI && gdMoi.loaiGiaoDich != LOAITHU)) {
        return 0;
    }
    if (kiemTraNgayHopLe(gdMoi.ngayThucHien) == 0) {
        return 0;
    }

    // Dam bao ma tu tang luon bat dau tu 1
    if (ds.maTiepTheo <= 0) {
        ds.maTiepTheo = 1;
    }

    // Luu giao dich moi, cap ma va lam sach ghi chu truoc khi tang so luong
    ds.danhSach[ds.soLuong] = gdMoi;
    ds.danhSach[ds.soLuong].maGiaoDich = ds.maTiepTheo++;
    lamSachGhiChu(ds.danhSach[ds.soLuong].ghiChu);
    ds.soLuong++;

    return 1;
}

int timViTriTheoMa(const DanhSachGiaoDich& ds, int maGiaoDich) {
    // Duyet mang de tim chi so giao dich co ma trung khop
    for (int i = 0; i < ds.soLuong; i++) {
        if (ds.danhSach[i].maGiaoDich == maGiaoDich) {
            return i;
        }
    }

    return -1;
}

int suaGiaoDich(DanhSachGiaoDich& ds, int maGiaoDich, const GiaoDich& gdCapNhat) {
    // Tim giao dich can sua va kiem tra du lieu cap nhat hop le
    int viTri = timViTriTheoMa(ds, maGiaoDich);
    if (viTri < 0) {
        return 0;
    }
    if (gdCapNhat.soTien <= 0 ||
        kiemTraNgayHopLe(gdCapNhat.ngayThucHien) == 0 ||
        (gdCapNhat.loaiGiaoDich != LOAICHI && gdCapNhat.loaiGiaoDich != LOAITHU)) {
        return 0;
    }

    // Cap nhat thong tin nhung giu nguyen maGiaoDich cu va lam sach ghi chu
    int maCu = ds.danhSach[viTri].maGiaoDich;
    ds.danhSach[viTri] = gdCapNhat;
    ds.danhSach[viTri].maGiaoDich = maCu;
    lamSachGhiChu(ds.danhSach[viTri].ghiChu);

    return 1;
}

int xoaGiaoDich(DanhSachGiaoDich& ds, int maGiaoDich) {
    // Tim vi tri giao dich can xoa
    int viTri = timViTriTheoMa(ds, maGiaoDich);
    if (viTri < 0) {
        return 0;
    }

    // Dich trai cac phan tu phia sau de lap cho trong va giam so luong
    for (int i = viTri; i < ds.soLuong - 1; i++) {
        ds.danhSach[i] = ds.danhSach[i + 1];
    }
    ds.soLuong--;

    return 1;
}

int locVaTimKiemGiaoDich(const DanhSachGiaoDich& ds, const BoLocLichSu& boLoc, GiaoDich ketQua[], int toiDaKetQua) {
    int dem = 0;

    // Duyet danh sach va loai bo cac giao dich khong thoa dieu kien loc
    for (int i = 0; i < ds.soLuong; i++) {
        const GiaoDich& gd = ds.danhSach[i];

        if (boLoc.loaiGiaoDich != -1 && gd.loaiGiaoDich != boLoc.loaiGiaoDich) {
            continue;
        }
        if (boLoc.danhMuc[0] != '\0' && strcmp(boLoc.danhMuc, gd.danhMuc) != 0) {
            continue;
        }
        if (boLoc.thang != 0 && gd.ngayThucHien.thang != boLoc.thang) {
            continue;
        }
        if (boLoc.nam != 0 && gd.ngayThucHien.nam != boLoc.nam) {
            continue;
        }
        if (boLoc.tuKhoa[0] != '\0' &&
            chuaTuKhoa(gd.ghiChu, boLoc.tuKhoa) == 0 &&
            chuaTuKhoa(gd.danhMuc, boLoc.tuKhoa) == 0) {
            continue;
        }

        // Luu giao dich hop le vao mang ket qua trong gioi han cho phep
        if (dem < toiDaKetQua) {
            ketQua[dem++] = gd;
        }
    }

    return dem;
}

void sapXepGiaoDich(GiaoDich mang[], int soLuong, int kieuSapXep) {
    if (soLuong <= 1) {
        return;
    }

    // Sap xep chon (Selection Sort) theo tieu chi kieuSapXep
    for (int i = 0; i < soLuong - 1; i++) {
        int viTriChon = i;

        for (int j = i + 1; j < soLuong; j++) {
            if (canHoanDoi(mang[viTriChon], mang[j], kieuSapXep) == 1) {
                viTriChon = j;
            }
        }

        // Hoan doi phan tu duoc chon ve dung vi tri i
        if (viTriChon != i) {
            GiaoDich tam = mang[i];
            mang[i] = mang[viTriChon];
            mang[viTriChon] = tam;
        }
    }
}
