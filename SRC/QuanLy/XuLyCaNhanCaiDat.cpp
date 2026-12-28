#include "XuLyCaNhanCaiDat.h"

// ============================================================
// THANH VIEN 5 - MUC 5: CA NHAN, CAI DAT & DOC/GHI TEP
// Chi viet code C++ thuan (struct, mang tinh, char[]).
// Khong include Qt hoac STL container dong trong tep nay.
// ============================================================

void khoiTaoMacDinh(DuLieuUngDung& duLieu) {
    // TODO (TV5):
    // 1. Xoa sach danhSachGiaoDich (soLuong = 0, maTiepTheo = 1).
    // 2. Khoi tao caiDat mac dinh:
    //    - tenNguoiDung: "NguoiDung"
    //    - hanMucThang: 5000000.0 (5 trieu VND)
    //    - donViTienTe: "VND"
    //    - tyGiaUsd: 25000.0
    //    - cheDoToi: 0 (Sang)
    // 3. Khoi tao danhSachDanhMuc mac dinh (vi du: AnUong, DiChuyen, MuaSam, HocTap, GiaiTri, HoaDon cho LOAICHI;
    //    Luong, Thuong cho LOAITHU).
    (void)duLieu;
}

int capNhatCaiDatCaNhan(CaiDatCaNhan& caiDat, const CaiDatCaNhan& moi) {
    // TODO (TV5):
    // 1. Kiem tra moi.hanMucThang >= 0, moi.tyGiaUsd > 0, moi.cheDoToi la 0 hoac 1.
    // 2. Kiem tra tenNguoiDung khong rong, donViTienTe la "VND" hoac "USD".
    // 3. Sao chep an toan cac truong tu moi sang caiDat (luon ket thuc '\0').
    // 4. Tra ve 1 neu thanh cong, 0 neu khong hop le.
    (void)caiDat;
    (void)moi;
    return 0;
}

int themDanhMuc(DanhSachDanhMuc& ds, const char tenMoi[], int loaiDanhMuc) {
    // TODO (TV5):
    // 1. Kiem tra ds.soLuong < TOIDADANHMUC, tenMoi khong rong, loaiDanhMuc hop le (LOAICHI/LOAITHU).
    // 2. Kiem tra khong trung ten trong cung loaiDanhMuc (dung strcmp).
    // 3. Sao chep tenMoi vao ds.danhSach[ds.soLuong].tenDanhMuc, gan loaiDanhMuc, tang ds.soLuong.
    // 4. Tra ve 1 neu thanh cong, 0 neu that bai.
    (void)ds;
    (void)tenMoi;
    (void)loaiDanhMuc;
    return 0;
}

int xoaDanhMuc(DanhSachDanhMuc& ds, const char tenCanXoa[], int loaiDanhMuc) {
    // TODO (TV5):
    // 1. Tim danh muc khop ca tenCanXoa va loaiDanhMuc.
    // 2. Neu khong tim thay tra ve 0.
    // 3. Dich trai cac phan tu phia sau, giam ds.soLuong di 1 va tra ve 1.
    (void)ds;
    (void)tenCanXoa;
    (void)loaiDanhMuc;
    return 0;
}

double quyDoiTienHienThi(double soTienVnd, const CaiDatCaNhan& caiDat) {
    // TODO (TV5):
    // Neu strcmp(caiDat.donViTienTe, "USD") == 0 va caiDat.tyGiaUsd > 0:
    //     tra ve soTienVnd / caiDat.tyGiaUsd;
    // Nguoc lai tra ve soTienVnd.
    (void)caiDat;
    return soTienVnd;
}

int luuToanBoDuLieu(const DuLieuUngDung& duLieu, const char thuMucDuLieu[]) {
    // TODO (TV5):
    // Dung fstream hoac stdio.h (fopen/fprintf/fclose) ghi 3 tep trong thuMucDuLieu:
    // 1. DuLieuGiaoDich.csv: moi dong "maGiaoDich|loaiGiaoDich|soTien|danhMuc|ngay|thang|nam|ghiChu"
    // 2. DuLieuDanhMuc.txt:  moi dong "loaiDanhMuc|tenDanhMuc"
    // 3. DuLieuCaiDat.txt:   5 dong theo thu tu: tenNguoiDung, hanMucThang, donViTienTe, tyGiaUsd, cheDoToi
    // Tra ve 1 neu luu thanh cong tat ca, 0 neu co loi mo tep.
    (void)duLieu;
    (void)thuMucDuLieu;
    return 0;
}

int docToanBoDuLieu(DuLieuUngDung& duLieu, const char thuMucDuLieu[]) {
    // TODO (TV5):
    // 1. Mo va doc 3 tep trong thuMucDuLieu (cung dinh dang voi luuToanBoDuLieu).
    // 2. Cap nhat ds.maTiepTheo = maGiaoDich lon nhat + 1 (toi thieu 1).
    // 3. Neu chua ton tai tep (chay lan dau), goi khoiTaoMacDinh(duLieu).
    // 4. Tra ve 1 neu doc thanh cong, 0 neu that bai.
    (void)duLieu;
    (void)thuMucDuLieu;
    return 0;
}

void datLaiDuLieuMacDinh(DuLieuUngDung& duLieu, const char thuMucDuLieu[]) {
    // TODO (TV5):
    // Goi khoiTaoMacDinh(duLieu) roi goi luuToanBoDuLieu(duLieu, thuMucDuLieu).
    (void)duLieu;
    (void)thuMucDuLieu;
}
