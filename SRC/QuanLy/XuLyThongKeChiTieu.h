#pragma once

#include "DuLieuChung.h"

// Hop dong ham Muc 2: Thong ke chi tieu (Thanh vien 2)

// Gom nhom cac giao dich theo danh muc trong thang/nam (0 = tat ca) va loaiGiaoDich (LOAICHI / LOAITHU)
KetQuaThongKe thongKeTheoDanhMuc(const DanhSachGiaoDich& ds, int loaiGiaoDich, int thang, int nam);

// Sap xep mang ketQua.danhSachMuc giam dan theo tongTien
void sapXepThongKeGiamDan(KetQuaThongKe& ketQua);

// Tim va cap nhat ketQua.viTriNhieuNhat va ketQua.viTriItNhat (-1 neu khong co muc nao)
void timDanhMucNhieuVaItNhat(KetQuaThongKe& ketQua);
