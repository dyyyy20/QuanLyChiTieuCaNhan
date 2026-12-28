#pragma once

// Cac hang so kich thuoc mang tinh dung chung cho toan bo phan loi
const int TOIDAGIAODICH = 1000;
const int TOIDADANHMUC = 30;
const int DODAITEN = 60;
const int DODAIDANHMUC = 50;
const int DODAIGHICHU = 120;
const int DODAIDONVI = 10;

// Hang so loai giao dich / danh muc
const int LOAICHI = 0;
const int LOAITHU = 1;

// Ngay thang nam thuc hien giao dich
struct NgayThang {
    int ngay;
    int thang;
    int nam;
};

// Mot giao dich thu hoac chi
struct GiaoDich {
    int maGiaoDich;                  // Ma duy nhat tu dong tang (1, 2, 3...)
    int loaiGiaoDich;                // LOAICHI (0) hoac LOAITHU (1)
    double soTien;                   // Luon luu theo don vi goc VND (> 0)
    char danhMuc[DODAIDANHMUC];      // Vi du: "AnUong", "DiChuyen", "Luong"
    NgayThang ngayThucHien;          // Ngay/Thang/Nam
    char ghiChu[DODAIGHICHU];        // Mo ta ngan (khong chua ky tu '|')
};

// Danh sach giao dich dung mang tinh
struct DanhSachGiaoDich {
    GiaoDich danhSach[TOIDAGIAODICH];
    int soLuong;
    int maTiepTheo;                  // Ma se cap cho giao dich moi tiep theo
};

// Mot danh muc thu hoac chi
struct DanhMuc {
    char tenDanhMuc[DODAIDANHMUC];
    int loaiDanhMuc;                 // LOAICHI (0) hoac LOAITHU (1)
};

// Danh sach danh muc dung mang tinh
struct DanhSachDanhMuc {
    DanhMuc danhSach[TOIDADANHMUC];
    int soLuong;
};

// Thong tin ca nhan va cai dat (Muc 5)
struct CaiDatCaNhan {
    char tenNguoiDung[DODAITEN];
    double hanMucThang;              // Han muc chi tieu trong 1 thang (VND)
    char donViTienTe[DODAIDONVI];    // "VND" hoac "USD"
    double tyGiaUsd;                 // Mac dinh 25000.0 (1 USD = 25000 VND)
    int cheDoToi;                    // 0 = Sang, 1 = Toi
};

// Gom toan bo du lieu cua chuong trinh vao mot struct trung tam
struct DuLieuUngDung {
    DanhSachGiaoDich danhSachGiaoDich;
    DanhSachDanhMuc danhSachDanhMuc;
    CaiDatCaNhan caiDat;
};

// --- CAC STRUCT KET QUA PHUC VU HIEN THI CHO TUNG MUC ---

// Ket qua cho Muc 1: Tong quan
struct ThongTinTongQuan {
    double tongThu;
    double tongChi;
    double soDu;
    double tongChiThangHienTai;
    double phanTramHanMuc;           // (tongChiThangHienTai / hanMucThang) * 100
    int vuotHanMuc;                  // 1 neu vuot han muc, 0 neu chua vuot
    int tongSoGiaoDich;
    GiaoDich giaoDichChiLonNhat;
    int coGiaoDichChiLonNhat;        // 1 neu tim thay, 0 neu chua co
};

// Ket qua cho Muc 2: Thong ke chi tieu theo danh muc
struct MucThongKeDanhMuc {
    char tenDanhMuc[DODAIDANHMUC];
    double tongTien;
    double phanTram;                 // 0.0 -> 100.0
    int soGiaoDich;
};

struct KetQuaThongKe {
    MucThongKeDanhMuc danhSachMuc[TOIDADANHMUC];
    int soLuongMuc;
    double tongTienTatCa;
    int viTriNhieuNhat;              // Chi so trong danhSachMuc (-1 neu rong)
    int viTriItNhat;                 // Chi so trong danhSachMuc (-1 neu rong)
};

// Bo loc cho Muc 3: Lich su chi tieu
struct BoLocLichSu {
    int loaiGiaoDich;                // -1 = Tat ca, LOAICHI (0), LOAITHU (1)
    char danhMuc[DODAIDANHMUC];      // Chuoi rong "" = Tat ca
    int thang;                       // 0 = Tat ca cac thang, 1..12 = loc theo thang
    int nam;                         // 0 = Tat ca cac nam
    char tuKhoa[DODAIGHICHU];        // Chuoi rong "" = khong tim theo tu khoa
};

// Ket qua cho Muc 4: So sanh thang
struct SoSanhDanhMucThang {
    char tenDanhMuc[DODAIDANHMUC];
    double tienThangMot;
    double tienThangHai;
    double chenhLech;                // tienThangHai - tienThangMot
};

struct KetQuaSoSanhHaiThang {
    int thangMot;
    int namMot;
    int thangHai;
    int namHai;
    double tongThuThangMot;
    double tongChiThangMot;
    double tongThuThangHai;
    double tongChiThangHai;
    double chenhLechChi;             // tongChiThangHai - tongChiThangMot
    double phanTramThayDoiChi;       // % tang/giam so voi thang 1
    SoSanhDanhMucThang chiTietDanhMuc[TOIDADANHMUC];
    int soLuongDanhMuc;
};

struct DuLieuMotThang {
    int thang;                       // 1..12
    double tongThu;
    double tongChi;
};

struct BangSoSanhNam {
    int nam;
    DuLieuMotThang danhSachThang[12];
};
