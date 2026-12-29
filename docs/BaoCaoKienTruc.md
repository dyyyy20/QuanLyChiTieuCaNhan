# Graph Report - Proj1  (2026-12-29)

## Corpus Check
- Corpus is ~12,288 words - fits in a single context window. You may not need a graph.

## Summary
- 385 nodes · 652 edges · 17 communities (16 shown, 1 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 67 edges (avg confidence: 0.87)
- Token cost: 0 input · 0 output

## Community Hubs (Navigation)
- Thư Viện & Widget Qt Chung
- Khung Giao Diện Lịch Sử
- Cửa Sổ Chính & Khởi Chạy
- Tài Liệu, Build & Git
- Widget Biểu Đồ Vẽ Tay
- Khung Giao Diện Cài Đặt
- Khung Giao Diện Tổng Quan
- Khung Giao Diện So Sánh
- Khung Giao Diện Thống Kê
- Lõi Xử Lý Lịch Sử
- Lõi Thống Kê & Tiền Tệ
- Lõi Cài Đặt & Lưu Tệp
- Lõi Xử Lý Tổng Quan
- Lõi Xử Lý So Sánh Tháng
- Lõi Quản Lý Danh Mục
- Header Khung Cài Đặt

## God Nodes (most connected - your core abstractions)
1. `KhungLichSuChiTieu` - 49 edges
2. `KhungCaNhanCaiDat` - 46 edges
3. `CuaSoChinh` - 29 edges
4. `KhungSoSanhThang` - 25 edges
5. `KhungThongKeChiTieu` - 24 edges
6. `KhungTongQuan` - 23 edges
7. `BieuDoVeTay` - 19 edges
8. `QWidget` - 15 edges
9. `dinhDangTienTe()` - 10 edges
10. `Core Logic Layer (SRC/QuanLy/)` - 8 edges

## Surprising Connections (you probably didn't know these)
- `Team Git Workflow` --semantically_similar_to--> `Method 2: Push Code via Git Bash / Terminal`  [INFERRED] [semantically similar]
  README.md → HuongDanPushProj.pdf
- `GitHub Repo (QuanLyChiTieuCaNhan)` --semantically_similar_to--> `Team GitHub Repo (tranhobo-art/QuanLyChiTieuCaNhan)`  [INFERRED] [semantically similar]
  README.md → HuongDanPushProj.pdf
- `Per-Member git add File Mapping Table` --conceptually_related_to--> `TV1: 1. Tong Quan (XuLyTongQuan)`  [INFERRED]
  HuongDanPushProj.pdf → README.md
- `Per-Member git add File Mapping Table` --conceptually_related_to--> `TV2: 2. Thong Ke Chi Tieu (XuLyThongKeChiTieu)`  [INFERRED]
  HuongDanPushProj.pdf → README.md
- `Per-Member git add File Mapping Table` --conceptually_related_to--> `TV3: 3. Lich Su Chi Tieu (XuLyLichSuChiTieu)`  [INFERRED]
  HuongDanPushProj.pdf → README.md

## Import Cycles
- None detected.

## Hyperedges (group relationships)
- **Five-Member Core Module Partition** — readme_tv1_tongquan, readme_tv2_thongkechitieu, readme_tv3_lichsuchitieu, readme_tv4_sosanhthang, readme_tv5_canhancaidat [EXTRACTED 1.00]
- **QuanLyChiTieu CMake Build Assembly** — cmakelists_quanlychitieu, cmakelists_chinh_cpp, cmakelists_core_layer, cmakelists_ui_layer, cmakelists_qt6widgets [EXTRACTED 1.00]
- **GitHub Onboarding, Push, and Troubleshooting Flow** — huongdanpushproj_buoc0, huongdanpushproj_cach1_vscode, huongdanpushproj_cach2_gitbash, huongdanpushproj_troubleshooting [EXTRACTED 1.00]

## Communities (17 total, 1 thin omitted)

### Community 0 - "Thư Viện & Widget Qt Chung"
Cohesion: 0.08
Nodes (9): BieuDoVeTay::BieuDoVeTay(), QWidget, KhungCaNhanCaiDat::KhungCaNhanCaiDat(), KhungLichSuChiTieu::KhungLichSuChiTieu(), KhungSoSanhThang::KhungSoSanhThang(), KhungThongKeChiTieu::KhungThongKeChiTieu(), KhungTongQuan::KhungTongQuan(), taoTheThongSo() (+1 more)

### Community 1 - "Khung Giao Diện Lịch Sử"
Cohesion: 0.06
Nodes (33): KhungLichSuChiTieu::capNhatHienThi(), KhungLichSuChiTieu::napDanhSachDanhMucForm(), KhungLichSuChiTieu::napDanhSachDanhMucLoc(), KhungLichSuChiTieu::xuLyChonSua(), KhungLichSuChiTieu::xuLyHuySua(), KhungLichSuChiTieu, bangLichSu, duLieu (+25 more)

### Community 2 - "Cửa Sổ Chính & Khởi Chạy"
Cohesion: 0.07
Nodes (22): CuaSoChinh::dungGiaoDien(), CuaSoChinh::lamMoiToanBo(), CuaSoChinh, CuaSoChinh::CuaSoChinh(), duLieu, khungCaNhan, khungLichSu, khungSoSanh (+14 more)

### Community 3 - "Tài Liệu, Build & Git"
Cohesion: 0.07
Nodes (36): SRC/Chinh.cpp Entry Point, SRC/QuanLy Core Source Group, DANH_SACH_NGUON Source List, Main/ Runtime Output Directory, Qt6::Widgets Dependency, QuanLyChiTieu CMake Target, SRC/GiaoDien UI Source Group, UTF-8 & Warning Compiler Flags (+28 more)

### Community 4 - "Widget Biểu Đồ Vẽ Tay"
Cohesion: 0.09
Nodes (8): BieuDoVeTay, caiDatHienTai, cheDoToi, duLieuCot, duLieuTron, kieuBieuDo, public, quyDoiTienHienThi()

### Community 5 - "Khung Giao Diện Cài Đặt"
Cohesion: 0.06
Nodes (19): KhungCaNhanCaiDat, bangDanhMuc, duLieu, nutDatLai, nutLuuCaiDat, nutLuuTep, nutNapTep, nutSang (+11 more)

### Community 6 - "Khung Giao Diện Tổng Quan"
Cohesion: 0.10
Nodes (17): KhungTongQuan, duLieu, nhanCanhBao, nhanChiLonNhat, nhanHanMuc, nhanSoDu, nhanTongChi, nhanTongThu (+9 more)

### Community 7 - "Khung Giao Diện So Sánh"
Cohesion: 0.11
Nodes (18): BieuDoVeTay, KhungSoSanhThang, bangSoSanh, bieuDoCot, duLieu, nhanThangCaoNhat, nhanTomTatChi, nutSoSanh (+10 more)

### Community 8 - "Khung Giao Diện Thống Kê"
Cohesion: 0.12
Nodes (17): BieuDoVeTay, KhungThongKeChiTieu, bangThongKe, bieuDoTron, duLieu, nhanItNhat, nhanNhieuNhat, nutThongKe (+9 more)

### Community 9 - "Lõi Xử Lý Lịch Sử"
Cohesion: 0.21
Nodes (10): KhungLichSuChiTieu::taiBangLichSu(), KhungLichSuChiTieu::xuLyLuuGiaoDich(), KhungLichSuChiTieu::xuLyXoa(), kiemTraNgayHopLe(), locVaTimKiemGiaoDich(), sapXepGiaoDich(), suaGiaoDich(), themGiaoDich() (+2 more)

### Community 10 - "Lõi Thống Kê & Tiền Tệ"
Cohesion: 0.26
Nodes (7): KhungCaNhanCaiDat::capNhatHienThi(), KhungThongKeChiTieu::capNhatHienThi(), dinhDangTienTe(), layDonViHienThi(), sapXepThongKeGiamDan(), thongKeTheoDanhMuc(), timDanhMucNhieuVaItNhat()

### Community 11 - "Lõi Cài Đặt & Lưu Tệp"
Cohesion: 0.24
Nodes (8): KhungCaNhanCaiDat::xuLyDatLaiMacDinh(), KhungCaNhanCaiDat::xuLyLuuTep(), KhungCaNhanCaiDat::xuLyNapTep(), capNhatCaiDatCaNhan(), datLaiDuLieuMacDinh(), docToanBoDuLieu(), khoiTaoMacDinh(), luuToanBoDuLieu()

### Community 12 - "Lõi Xử Lý Tổng Quan"
Cohesion: 0.22
Nodes (5): KhungTongQuan::capNhatHienThi(), timGiaoDichChiLonNhat(), tinhThongTinTongQuan(), tinhTongChi(), tinhTongThu()

### Community 13 - "Lõi Xử Lý So Sánh Tháng"
Cohesion: 0.39
Nodes (4): KhungSoSanhThang::capNhatHienThi(), soSanhHaiThang(), thongKeMuoiHaiThang(), timThangChiNhieuNhat()

### Community 14 - "Lõi Quản Lý Danh Mục"
Cohesion: 0.33
Nodes (6): KhungCaNhanCaiDat::xuLyLuuCaiDat(), KhungCaNhanCaiDat::xuLyThemDanhMuc(), KhungCaNhanCaiDat::xuLyXoaDanhMuc(), saoChepQStringSangChar(), themDanhMuc(), xoaDanhMuc()

### Community 15 - "Header Khung Cài Đặt"
Cohesion: 0.29
Nodes (6): QComboBox, QDoubleSpinBox, QLineEdit, QPushButton, QRadioButton, QTableWidget

## Knowledge Gaps
- **92 isolated node(s):** `public`, `kieuBieuDo`, `duLieuTron`, `duLieuCot`, `caiDatHienTai` (+87 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 172 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **1 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `CuaSoChinh::lamMoiToanBo()` connect `Cửa Sổ Chính & Khởi Chạy` to `Khung Giao Diện Lịch Sử`, `Khung Giao Diện Cài Đặt`, `Khung Giao Diện Tổng Quan`, `Khung Giao Diện So Sánh`, `Khung Giao Diện Thống Kê`?**
  _High betweenness centrality (0.239) - this node is a cross-community bridge._
- **What connects `public`, `kieuBieuDo`, `duLieuTron` to the rest of the system?**
  _92 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Thư Viện & Widget Qt Chung` be split into smaller, more focused modules?**
  _Cohesion score 0.08220211161387632 - nodes in this community are weakly interconnected._
- **Why does `KhungLichSuChiTieu` connect `Khung Giao Diện Lịch Sử` to `Cửa Sổ Chính & Khởi Chạy`, `Lõi Xử Lý Lịch Sử`?**
  _High betweenness centrality (0.173) - this node is a cross-community bridge._
- **Should `Khung Giao Diện Lịch Sử` be split into smaller, more focused modules?**
  _Cohesion score 0.05555555555555555 - nodes in this community are weakly interconnected._
- **Why does `KhungCaNhanCaiDat` connect `Khung Giao Diện Cài Đặt` to `Cửa Sổ Chính & Khởi Chạy`, `Khung Giao Diện Tổng Quan`, `Lõi Thống Kê & Tiền Tệ`, `Lõi Cài Đặt & Lưu Tệp`, `Lõi Quản Lý Danh Mục`, `Header Khung Cài Đặt`?**
  _High betweenness centrality (0.165) - this node is a cross-community bridge._
- **Should `Cửa Sổ Chính & Khởi Chạy` be split into smaller, more focused modules?**
  _Cohesion score 0.07200929152148665 - nodes in this community are weakly interconnected._