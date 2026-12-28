#pragma once

#include "DuLieuChung.h"

// Hop dong ham Muc 3: Lich su chi tieu (Thanh vien 3)

// Kiem tra ngay/thang/nam hop le (ke ca nam nhuan). Hop le tra ve 1, sai tra ve 0
int kiemTraNgayHopLe(const NgayThang& nt);

// Them giao dich moi vao danh sach mang tinh. Thanh cong tra ve 1, that bai tra ve 0
int themGiaoDich(DanhSachGiaoDich& ds, const GiaoDich& gdMoi);

// Tim chi so trong mang theo maGiaoDich. Khong tim thay tra ve -1
int timViTriTheoMa(const DanhSachGiaoDich& ds, int maGiaoDich);

// Sua giao dich co maGiaoDich. Thanh cong tra ve 1, that bai tra ve 0
int suaGiaoDich(DanhSachGiaoDich& ds, int maGiaoDich, const GiaoDich& gdCapNhat);

// Xoa giao dich co maGiaoDich (dich trai mang). Thanh cong tra ve 1, that bai tra ve 0
int xoaGiaoDich(DanhSachGiaoDich& ds, int maGiaoDich);

// Loc va tim kiem giao dich dua vao boLoc, ghi vao mang ketQua (toi da toiDaKetQua phan tu)
// Tra ve so luong giao dich khop
int locVaTimKiemGiaoDich(const DanhSachGiaoDich& ds, const BoLocLichSu& boLoc, GiaoDich ketQua[], int toiDaKetQua);

// Sap xep mang giao dich:
// kieuSapXep: 0 = moi nhat truoc, 1 = cu nhat truoc, 2 = so tien giam dan, 3 = so tien tang dan
void sapXepGiaoDich(GiaoDich mang[], int soLuong, int kieuSapXep);
