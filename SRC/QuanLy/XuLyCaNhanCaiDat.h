#pragma once

#include "DuLieuChung.h"

// Hop dong ham Muc 5: Ca nhan & Cai dat + Doc/Ghi tep (Thanh vien 5)

// Khoi tao thong tin ca nhan, danh muc mac dinh va danh sach giao dich rong
void khoiTaoMacDinh(DuLieuUngDung& duLieu);

// Cap nhat cai dat ca nhan. Hop le tra ve 1, khong hop le tra ve 0
int capNhatCaiDatCaNhan(CaiDatCaNhan& caiDat, const CaiDatCaNhan& moi);

// Them danh muc moi (tranh trung ten trong cung loai). Thanh cong tra ve 1, that bai tra ve 0
int themDanhMuc(DanhSachDanhMuc& ds, const char tenMoi[], int loaiDanhMuc);

// Xoa danh muc theo ten va loai. Thanh cong tra ve 1, that bai tra ve 0
int xoaDanhMuc(DanhSachDanhMuc& ds, const char tenCanXoa[], int loaiDanhMuc);

// Quy doi so tien goc VND sang don vi tien te dang chon de hien thi (VND hoac USD)
double quyDoiTienHienThi(double soTienVnd, const CaiDatCaNhan& caiDat);

// Luu 3 tep DuLieuGiaoDich.csv, DuLieuDanhMuc.txt, DuLieuCaiDat.txt vao thuMucDuLieu
// Thanh cong tra ve 1, that bai tra ve 0
int luuToanBoDuLieu(const DuLieuUngDung& duLieu, const char thuMucDuLieu[]);

// Doc 3 tep tu thuMucDuLieu; neu chua co tep thi goi khoiTaoMacDinh
// Thanh cong tra ve 1, that bai tra ve 0
int docToanBoDuLieu(DuLieuUngDung& duLieu, const char thuMucDuLieu[]);

// Xoa sach giao dich, khoi phuc danh muc va cai dat mac dinh, sau do luu lai xuong tep
void datLaiDuLieuMacDinh(DuLieuUngDung& duLieu, const char thuMucDuLieu[]);
