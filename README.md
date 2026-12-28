# Quản Lý Chi Tiêu Cá Nhân (C++ & Qt 6 Widgets)

Dự án nhóm **5 thành viên** xây dựng ứng dụng **Quản lý chi tiêu cá nhân** trên Windows, tách biệt hoàn toàn giữa:
- **Phần lõi nghiệp vụ (`SRC/QuanLy/`):** C++ thuần/học thuật (`struct`, mảng tĩnh, chuỗi `char[]`, không dùng Qt hay STL container động) do **5 thành viên tự viết**.
- **Phần giao diện (`SRC/GiaoDien/`):** Qt 6 Widgets 1 cửa sổ cuộn dọc, hỗ trợ **Sáng / Tối** và biểu đồ tròn/cột vẽ bằng `QPainter` thuần.

---

## 1. Phân Công 5 Thành Viên

Mỗi thành viên chỉ cần lập trình đúng 1 tệp `.cpp` của mình trong `SRC/QuanLy/` (theo hướng dẫn `// TODO` có sẵn trong tệp):

| Thành viên | Mục chức năng | Tệp khai báo (`.h`) | Tệp cài đặt (tự viết `.cpp`) |
| :--- | :--- | :--- | :--- |
| **Thành viên 1** | 1. Tổng quan | `SRC/QuanLy/XuLyTongQuan.h` | `SRC/QuanLy/XuLyTongQuan.cpp` |
| **Thành viên 2** | 2. Thống kê chi tiêu | `SRC/QuanLy/XuLyThongKeChiTieu.h` | `SRC/QuanLy/XuLyThongKeChiTieu.cpp` |
| **Thành viên 3** | 3. Lịch sử chi tiêu | `SRC/QuanLy/XuLyLichSuChiTieu.h` | `SRC/QuanLy/XuLyLichSuChiTieu.cpp` |
| **Thành viên 4** | 4. So sánh tháng | `SRC/QuanLy/XuLySoSanhThang.h` | `SRC/QuanLy/XuLySoSanhThang.cpp` |
| **Thành viên 5** | 5. Cá nhân & Cài đặt (kèm đọc/ghi tệp) | `SRC/QuanLy/XuLyCaNhanCaiDat.h` | `SRC/QuanLy/XuLyCaNhanCaiDat.cpp` |

> Xem chi tiết quy tắc đặt tên tiếng Việt liền nhau không dấu và danh mục thư viện tại [TaiLieuQuyUoc.md](TaiLieuQuyUoc.md).

---

## 2. Cấu Trúc Thư Mục

```text
QuanLyChiTieuCaNhan/
├── CMakeLists.txt         # Cấu hình build Qt 6 + C++17
├── BienDich.bat           # Bấm 1 lần để biên dịch & đóng gói DLL vào Main/
├── TaiLieuQuyUoc.md       # Bộ quy tắc đặt tên & danh mục thư viện dùng chung
├── Main/                  # Chứa QuanLyChiTieu.exe sau khi build & DuLieu/
│   └── DuLieu/            # Lưu DuLieuGiaoDich.csv, DuLieuDanhMuc.txt, DuLieuCaiDat.txt
├── SRC/
│   ├── Chinh.cpp          # Điểm khởi chạy ứng dụng Qt
│   ├── QuanLy/            # Phần lõi C++ thuần (5 thành viên phụ trách)
│   └── GiaoDien/          # Phần giao diện Qt 6 Widgets
└── ThuNghiemCu/           # Lưu trữ tệp thử nghiệm ban đầu
```

---

## 3. Cách Tải Về & Chạy Trên Máy Thành Viên

### Yêu cầu môi trường
- **MSYS2 UCRT64** (đã cài `mingw-w64-ucrt-x86_64-qt6-base`, `gcc`, `cmake`, `ninja` tại `C:\msys64\ucrt64\bin`).
- **Git** để đồng bộ mã nguồn.

### Các bước thực hiện
1. Tải mã nguồn về máy:
   ```bash
   git clone https://github.com/tranhobo-art/QuanLyChiTieuCaNhan.git
   cd QuanLyChiTieuCaNhan
   ```
2. **Nhấp đúp** vào tệp `BienDich.bat` (chờ thông báo `BIEN DICH THANH CONG!`).  
   Script sẽ tự động biên dịch và chép đầy đủ DLL Qt + runtime UCRT64 vào thư mục `Main/`.
3. Mở thư mục `Main/` và **nhấp đúp** vào `QuanLyChiTieu.exe` để chạy ứng dụng.

---

## 4. Quy Trình Làm Việc Nhóm Với Git

```bash
# 1. Lấy code mới nhất trước khi làm
git pull origin main

# 2. Chỉ sửa đúng tệp XuLy*.cpp của mình trong SRC/QuanLy/
# 3. Nhấp đúp BienDich.bat để chắc chắn code biên dịch không lỗi

# 4. Đẩy thay đổi của mình lên GitHub
git add SRC/QuanLy/XuLyTenMucCuaBan.cpp
git commit -m "Hoan thanh ham ... cho muc ..."
git push origin main
```

> Lưu ý: Không cần commit thư mục `Build/`, `*.exe`, `*.dll` hay dữ liệu cá nhân trong `Main/DuLieu/` (đã được cấu hình tự động bỏ qua trong `.gitignore`).
