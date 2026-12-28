#pragma once

#include "DuLieuChung.h"

// Hop dong ham Muc 1: Tong quan (Thanh vien 1)

// Tinh tong so tien thu trong thang/nam (thang == 0 hoac nam == 0 thi tinh toan bo)
double tinhTongThu(const DanhSachGiaoDich& ds, int thang, int nam);

// Tinh tong so tien chi trong thang/nam (thang == 0 hoac nam == 0 thi tinh toan bo)
double tinhTongChi(const DanhSachGiaoDich& ds, int thang, int nam);

// Tim giao dich chi co so tien lon nhat trong thang/nam
// Tra ve 1 neu tim thay (ghi vao ketQua), tra ve 0 neu khong co giao dich chi nao
int timGiaoDichChiLonNhat(const DanhSachGiaoDich& ds, int thang, int nam, GiaoDich& ketQua);

// Tong hop day du thong tin hien thi cho khung Tong quan
ThongTinTongQuan tinhThongTinTongQuan(const DuLieuUngDung& duLieu, int thangHienTai, int namHienTai);
