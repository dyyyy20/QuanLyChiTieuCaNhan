# Tài Liệu Quy Ước Đặt Tên & Thư Viện Dự Án

> **Dự án:** Quản lý chi tiêu cá nhân (C++ thuần & `struct` + giao diện Qt 6 Widgets)  
> **Quy mô:** Nhóm 5 thành viên (tự viết phần lõi) + AI hỗ trợ phần giao diện UI  
> **Mục đích tài liệu:** Tổng hợp bộ quy tắc đặt tên chuẩn và danh mục thư viện để cả 5 thành viên tra cứu thống nhất và **tự do bổ sung** trong quá trình làm việc.

---

## 1. Thông Tin Chung Dự Án & Nguyên Tắc Tách Lớp

Dự án được tách thành 2 nhánh mã nguồn độc lập trong `SRC/` và 1 thư mục chạy thành phẩm `Main/`:

| Thư mục | Vai trò | Người phụ trách | Ràng buộc kỹ thuật |
| :--- | :--- | :--- | :--- |
| `SRC/QuanLy/` | Toàn bộ phần lõi nghiệp vụ & cấu trúc dữ liệu | **5 thành viên tự viết** | C++ cổ điển/học thuật: chỉ dùng `struct`, mảng tĩnh cố định, chuỗi `char[]`, hàm tự do. **Không dùng** `class`, STL container động (`std::vector`, `std::string`, `std::map`...) hay thư viện Qt. |
| `SRC/GiaoDien/` | Giao diện đồ họa 1 cửa sổ cuộn dọc, biểu đồ cột/tròn vẽ bằng `QPainter` | **AI hỗ trợ dựng** | Sử dụng Qt 6 Widgets, gọi các hàm C++ từ `SRC/QuanLy/` và tự chuyển đổi giữa `QString` ↔ `char[]` (UTF-8). |
| `Main/` | Chứa tệp thực thi `QuanLyChiTieu.exe` và thư viện DLL Qt để chạy trực tiếp | Tự sinh khi build | Không sửa tay các tệp `.dll` hay `.exe`. |
| `Main/DuLieu/` | Chứa dữ liệu lưu trữ lâu dài dạng văn bản thuần (`DuLieuGiaoDich.csv`, `DuLieuDanhMuc.txt`, `DuLieuCaiDat.txt`) | Chương trình đọc/ghi (Mục 5) | Mã hóa UTF-8, dùng ký tự ngăn cách `|` để tránh lỗi khi ghi chú có dấu phẩy `,`. |

---

## 2. Bộ Quy Tắc Đặt Tên Chuẩn (Tiếng Việt Liền Nhau Không Dấu)

### 2.1. Nguyên tắc bắt buộc
1. **100% tiếng Việt không dấu**, viết **liền nhau** (không khoảng trắng).
2. **Không dùng dấu gạch dưới `_`** trong tên thư mục, tệp, `struct`, hàm, biến hay hằng số.
3. Phân tách từng từ bằng chữ cái in hoa theo kiểu `PascalCase` hoặc `camelCase`.
4. Chống include trùng trong mọi tệp `.h` bằng **`#pragma once`** (không dùng macro `#ifndef TEN_FILE_H` có dấu gạch dưới).
5. Tên phải ngắn gọn, rõ nghĩa theo đúng chức năng — không viết tắt tùy tiện kiểu `a`, `b`, `tmp1`, `xl`, `gd`.

### 2.2. Bảng quy tắc chi tiết theo từng loại đối tượng

| Đối tượng | Kiểu viết | Tiền tố quy định | Ví dụ chuẩn |
| :--- | :--- | :--- | :--- |
| **Thư mục** | `PascalCase` | Không | `QuanLy`, `GiaoDien`, `DuLieu`, `Main`, `Build` |
| **Tệp phần lõi (Core)** | `PascalCase` | `XuLy...` *(trừ `DuLieuChung.h`)* | `XuLyTongQuan.h`, `XuLyTongQuan.cpp`, `XuLyLichSuChiTieu.cpp` |
| **Tệp phần giao diện (UI)** | `PascalCase` | `Khung...`, `CuaSo...`, `BieuDo...` | `CuaSoChinh.h`, `BieuDoVeTay.cpp`, `KhungTongQuan.h` |
| **Tên `struct`** | `PascalCase` (Danh từ) | Không | `NgayThang`, `GiaoDich`, `DanhMuc`, `CaiDatCaNhan`, `DuLieuUngDung` |
| **Trường của `struct`** | `camelCase` | Không | `maGiaoDich`, `loaiGiaoDich`, `soTien`, `tenDanhMuc`, `hanMucThang`, `ghiChu` |
| **Tên hàm** | `camelCase` (Động từ đứng đầu) | Không | `tinhTongThu`, `themGiaoDich`, `suaGiaoDich`, `xoaGiaoDich`, `luuToanBoDuLieu` |
| **Biến cục bộ & tham số** | `camelCase` | Không | `chiSo`, `tongChi`, `thangHienTai`, `ketQua`, `boLoc` |
| **Hằng số (`const int`)** | `CHUHOALIEN` (In hoa liền) | `TOIDA...`, `DODAI...`, `LOAI...` | `TOIDAGIAODICH`, `TOIDADANHMUC`, `DODAIGHICHU`, `LOAICHI`, `LOAITHU` |
| **Bảo vệ header** | Chỉ thị tiền xử lý | `#pragma once` | `#pragma once` *(đặt ở dòng đầu tiên của tệp `.h`)* |

### 2.3. Bảng đối chiếu ví dụ ĐÚNG vs SAI

| Loại | Ví dụ ĐÚNG | Ví dụ SAI (Tránh dùng) | Lý do sai |
| :--- | :--- | :--- | :--- |
| Thư mục | `QuanLy`, `GiaoDien` | `quan_ly`, `Quản Lý`, `core` | Có `_`, có dấu/khoảng trắng, tiếng Anh |
| Tệp mã nguồn | `XuLyThongKeChiTieu.cpp` | `xu_ly_thong_ke.cpp`, `stats.cpp` | Có `_`, không theo `PascalCase`, tiếng Anh |
| Tên `struct` | `GiaoDich`, `KetQuaThongKe` | `giao_dich`, `giaoDich`, `Transaction` | Có `_`, không viết hoa chữ đầu, tiếng Anh |
| Trường `struct` | `soTien`, `ngayThucHien` | `so_tien`, `SoTien`, `m_soTien` | Có `_`, viết hoa chữ đầu kiểu `struct` |
| Tên hàm | `timViTriTheoMa`, `kiemTraNgayHopLe` | `TimViTri`, `tim_vi_tri`, `findById` | Chưa `camelCase`, có `_`, tiếng Anh |
| Biến & tham số | `soLuong`, `tenCanXoa`, `phanTram` | `so_luong`, `n1`, `tmp`, `x` | Có `_`, tên vô nghĩa |
| Hằng số | `TOIDAGIAODICH`, `LOAITHU` | `MAX_GIAO_DICH`, `TOI_DA_GD` | Có `_`, dùng tiếng Anh |
| Bảo vệ header | `#pragma once` | `#ifndef XU_LY_TONG_QUAN_H` | Macro có dấu `_` |

### 2.4. Quy tắc khi thành viên tự viết thêm hàm phụ trợ nội bộ
Khi làm việc trong tệp `.cpp` của riêng mình, nếu cần chia nhỏ thuật toán thành các hàm phụ (ví dụ: kiểm tra năm nhuận, đổi chữ hoa sang thường, kiểm tra trùng tên...), hãy tuân thủ:
1. Vẫn đặt tên theo chuẩn **`camelCase` tiếng Việt liền nhau không dấu**, bắt đầu bằng động từ (ví dụ: `laNamNhuan`, `doiSangChuThuong`, `saoChepChuoiAnToan`).
2. Thêm từ khóa **`static`** ở đầu hàm nếu hàm đó **chỉ dùng nội bộ trong 1 tệp `.cpp`** — cách này giúp tránh xung đột tên hàm giữa 5 thành viên khi biên dịch chung.
   ```cpp
   // Vi du ham phu noi bo trong XuLyLichSuChiTieu.cpp
   static int laNamNhuan(int nam) {
       return ((nam % 4 == 0 && nam % 100 != 0) || (nam % 400 == 0)) ? 1 : 0;
   }
   ```
3. Nếu hàm phụ cần chia sẻ cho thành viên khác dùng chung, hãy khai báo vào tệp `.h` tương ứng và ghi chú lại ở **Mục 4.2** bên dưới.

---

## 3. Thư Viện Chuẩn & Header Dùng Trong Dự Án

### 3.1. Thư viện C/C++ chuẩn khuyến nghị cho phần lõi (`SRC/QuanLy/`)

| Thư viện | Mục đích chính | Các hàm / kiểu thường dùng | Ví dụ ngắn gọn | Lưu ý an toàn |
| :--- | :--- | :--- | :--- | :--- |
| `<cstring>` | Xử lý chuỗi kiểu C (`char[]`) | `strlen`, `strcpy`, `strncpy`, `strcmp`, `strstr`, `strchr` | `strncpy(dich, nguon, kichThuoc - 1); dich[kichThuoc - 1] = '\0';` | Luôn gán `'\0'` ở ký tự cuối sau `strncpy` để tránh tràn chuỗi hoặc rác bộ nhớ. |
| `<cstdio>` | Đọc/ghi tệp và định dạng chuỗi theo phong cách C | `fopen`, `fclose`, `fgets`, `fprintf`, `sscanf`, `snprintf` | `snprintf(duongDan, sizeof(duongDan), "%s/DuLieuCaiDat.txt", thuMuc);` | Ưu tiên `snprintf` thay `sprintf`, `fgets` thay `gets`; luôn kiểm tra `file != NULL` trước khi đọc/ghi. |
| `<fstream>` | Đọc/ghi tệp văn bản theo phong cách C++ cơ bản | `std::ifstream`, `std::ofstream`, `getline` (bản cho `char[]`) | `std::ifstream tep(duongDan); tep.getline(dong, sizeof(dong));` | Đóng tệp (`tep.close()`) hoặc để ra khỏi phạm vi hàm; kiểm tra `tep.is_open()` trước khi thao tác. |
| `<cctype>` | Kiểm tra và biến đổi ký tự (hỗ trợ tìm kiếm không phân biệt hoa/thường) | `tolower`, `toupper`, `isdigit`, `isspace`, `isalpha` | `char c = (char)tolower((unsigned char)kyTu);` | Luôn ép kiểu sang `(unsigned char)` trước khi truyền vào `tolower`/`toupper` để tránh lỗi với ký tự UTF-8 tiếng Việt. |
| `<cmath>` | Phép toán số học, làm tròn, trị tuyệt đối cho số thực | `fabs`, `round`, `floor`, `ceil`, `fmax`, `fmin` | `if (fabs(tongTien) < 1e-9) { /* coi nhu bang 0 */ }` | Không chia cho `0` khi tính `phanTram` (luôn kiểm tra mẫu số `> 0` trước khi chia). |
| `<cstdlib>` | Chuyển đổi chuỗi sang số, hàm tiện ích cơ bản | `atoi`, `atof`, `strtod`, `strtol`, `abs` | `double giaTri = strtod(chuoiSo, NULL);` | Khi đọc số từ tệp văn bản, nên bỏ ký tự xuống dòng `\r` hoặc `\n` ở cuối dòng trước khi chuyển đổi. |
| `<ctime>` | Lấy ngày/tháng/năm hiện tại của hệ thống (nếu cần) | `time_t`, `time`, `localtime`, `struct tm` | `time_t bayGio = time(NULL); tm* tg = localtime(&bayGio);` | Nhớ cộng thêm `1` vào `tg->tm_mon` (vì chạy từ `0..11`) và cộng `1900` vào `tg->tm_year`. |

> **Lưu ý riêng về định dạng tệp `.csv` / `.txt` trong `Main/DuLieu/`:**  
> Dùng ký tự ngăn cách **`|`** (dấu sổ đứng). Khi người dùng nhập ghi chú có ký tự `|`, nên thay thế bằng `/` hoặc khoảng trắng trước khi lưu để không làm lệch cột khi đọc lại bằng `sscanf` hoặc tách chuỗi.

### 3.2. Thư viện KHÔNG được dùng trong `SRC/QuanLy/`
Để giữ đúng chuẩn học thuật C++ cổ điển và tách biệt hoàn toàn giữa lõi và giao diện:
- **Không** `#include` bất kỳ thư viện Qt nào trong `SRC/QuanLy/` (ví dụ: `<QString>`, `<QWidget>`, `<QVector>`, `<QFile>`, `<QDate>`...).
- **Không** dùng các kiểu container động / chuỗi động của STL trong `SRC/QuanLy/` (ví dụ: `<vector>`, `<string>`, `<map>`, `<set>`, `<list>`, `<unordered_map>`...).
- **Không** dùng `class` với OOP phức tạp trong dữ liệu cốt lõi — toàn bộ dữ liệu dùng `struct` thuần và mảng tĩnh.

### 3.3. Header nội bộ của dự án (`SRC/QuanLy/`)

| Tệp header | Nội dung | Cách `#include` | Lưu ý |
| :--- | :--- | :--- | :--- |
| `DuLieuChung.h` | Toàn bộ hằng số (`TOIDA...`, `DODAI...`, `LOAI...`) và `struct` dùng chung (`NgayThang`, `GiaoDich`, `DanhMuc`, `CaiDatCaNhan`, `DuLieuUngDung`, các struct kết quả) | `#include "DuLieuChung.h"` | Mọi tệp trong `SRC/QuanLy/` đều chỉ cần include tệp này để dùng chung dữ liệu. Không include ngược các tệp `XuLy*.h` vào đây để tránh vòng lặp. |
| `XuLyTongQuan.h` | Khai báo các hàm Mục 1 (Tổng quan) | `#include "XuLyTongQuan.h"` | Thuộc phạm vi **Thành viên 1**. |
| `XuLyThongKeChiTieu.h` | Khai báo các hàm Mục 2 (Thống kê chi tiêu) | `#include "XuLyThongKeChiTieu.h"` | Thuộc phạm vi **Thành viên 2**. |
| `XuLyLichSuChiTieu.h` | Khai báo các hàm Mục 3 (Lịch sử chi tiêu) | `#include "XuLyLichSuChiTieu.h"` | Thuộc phạm vi **Thành viên 3**. |
| `XuLySoSanhThang.h` | Khai báo các hàm Mục 4 (So sánh tháng) | `#include "XuLySoSanhThang.h"` | Thuộc phạm vi **Thành viên 4**. |
| `XuLyCaNhanCaiDat.h` | Khai báo các hàm Mục 5 (Cá nhân & Cài đặt + Đọc/Ghi tệp) | `#include "XuLyCaNhanCaiDat.h"` | Thuộc phạm vi **Thành viên 5**. |

> **Quy tắc tránh include vòng tròn:** `DuLieuChung.h` không include bất kỳ tệp `XuLy*.h` nào. Nếu tệp `XuLyTongQuan.cpp` cần gọi lại một hàm của `XuLyLichSuChiTieu.h`, hãy `#include "XuLyLichSuChiTieu.h"` ngay trong tệp **`.cpp`** thay vì đưa vào tệp `.h`.

### 3.4. Thư viện Qt 6 Widgets phía giao diện (`SRC/GiaoDien/` — để tham khảo)
Phần này do **AI phụ trách**, liệt kê để các thành viên nắm được tổng quan công nghệ UI (thành viên không cần tự include các thư viện này):

| Module / Lớp Qt 6 | Công dụng trong giao diện |
| :--- | :--- |
| `Qt6::Widgets` | Module chính tạo ứng dụng cửa sổ desktop trên Windows (đã có sẵn trong MSYS2 UCRT64 Qt 6.11.1). |
| `QApplication`, `QMainWindow` | Khởi chạy ứng dụng và tạo 1 cửa sổ duy nhất (`CuaSoChinh`). |
| `QScrollArea`, `QVBoxLayout`, `QHBoxLayout`, `QGridLayout`, `QFrame` | Xếp dọc 5 khu vực trong 1 cửa sổ có thanh cuộn, tô màu nền riêng và ngăn cách bằng đường kẻ ngang. |
| `QLabel`, `QLineEdit`, `QComboBox`, `QSpinBox`, `QDoubleSpinBox`, `QDateEdit`, `QPushButton`, `QRadioButton`, `QProgressBar` | Các thành phần nhập liệu, nút bấm, chọn tháng/năm, đổi Sáng/Tối và thanh tiến trình cảnh báo hạn mức. |
| `QTableWidget` | Hiển thị bảng lịch sử giao dịch (Mục 3), bảng thống kê danh mục (Mục 2) và bảng so sánh 2 tháng (Mục 4). |
| `QMessageBox` | Hiển thị thông báo lỗi nhập liệu, xác nhận xóa hoặc cảnh báo đặt lại dữ liệu. |
| `QPainter` | Tự vẽ **biểu đồ tròn** (Mục 2) và **biểu đồ cột nhóm** (Mục 4) trong widget `BieuDoVeTay` mà không cần cài thêm thư viện biểu đồ ngoài. |

---

## 4. Bảng Theo Dõi & Bổ Sung Của Các Thành Viên

Trong quá trình lập trình, nếu thành viên nào cần bổ sung thêm thư viện chuẩn, hằng số, `struct` hoặc hàm dùng chung mới, vui lòng thực hiện theo **3 bước**:
1. **Kiểm tra** lại Mục 2 và Mục 3 để chắc chắn tuân thủ quy tắc đặt tên tiếng Việt liền nhau không dấu và không vi phạm ràng buộc C++ thuần trong `SRC/QuanLy/`.
2. **Thống nhất với nhóm** (đặc biệt khi sửa `DuLieuChung.h` hoặc chữ ký hàm trong `XuLy*.h`, vì sẽ ảnh hưởng tới giao diện Qt).
3. **Ghi bổ sung một dòng** vào bảng tương ứng bên dưới để cả nhóm và AI cùng nắm được khi cần cập nhật code hoặc biên dịch.

### 4.1. Danh sách thư viện bổ sung

| STT | Tên thư viện (`<...>`) | Phạm vi áp dụng | Lý do / Mục đích sử dụng | Thành viên đề xuất | Ngày bổ sung | Trạng thái |
| :---: | :--- | :--- | :--- | :--- | :--- | :--- |
| *Mẫu* | `<climits>` | `SRC/QuanLy/XuLy...cpp` | *Dùng hằng `INT_MAX` khi tìm giá trị nhỏ nhất* | *TV2* | *dd/mm/yyyy* | *Ví dụ mẫu (có thể xóa)* |
| 1 | | | | | | |
| 2 | | | | | | |
| 3 | | | | | | |
| 4 | | | | | | |
| 5 | | | | | | |

### 4.2. Danh sách hằng số / `struct` / hàm dùng chung bổ sung

| STT | Loại (`const` / `struct` / Hàm) | Tên định danh (đúng quy tắc) | Tệp chứa | Mô tả ngắn & chữ ký (nếu là hàm) | Thành viên đề xuất | Ngày bổ sung |
| :---: | :--- | :--- | :--- | :--- | :--- | :--- |
| *Mẫu* | `Hàm` | `laNamNhuan` | `XuLyLichSuChiTieu.h` | `int laNamNhuan(int nam);` — Kiểm tra năm nhuận dùng chung cho các mục | *TV3* | *dd/mm/yyyy* |
| 1 | | | | | | |
| 2 | | | | | | |
| 3 | | | | | | |
| 4 | | | | | | |
| 5 | | | | | | |

---

## 5. Tóm Tắt Nhanh Phân Công 5 Thành Viên & Tệp Phụ Trách

| Thành viên | Mục chức năng | Tệp hợp đồng (khai báo hàm) | Tệp cài đặt (tự tay lập trình) |
| :--- | :--- | :--- | :--- |
| **Thành viên 1** | 1. Tổng quan | `SRC/QuanLy/XuLyTongQuan.h` | `SRC/QuanLy/XuLyTongQuan.cpp` |
| **Thành viên 2** | 2. Thống kê chi tiêu | `SRC/QuanLy/XuLyThongKeChiTieu.h` | `SRC/QuanLy/XuLyThongKeChiTieu.cpp` |
| **Thành viên 3** | 3. Lịch sử chi tiêu | `SRC/QuanLy/XuLyLichSuChiTieu.h` | `SRC/QuanLy/XuLyLichSuChiTieu.cpp` |
| **Thành viên 4** | 4. So sánh tháng | `SRC/QuanLy/XuLySoSanhThang.h` | `SRC/QuanLy/XuLySoSanhThang.cpp` |
| **Thành viên 5** | 5. Cá nhân & Cài đặt (kèm đọc/ghi tệp) | `SRC/QuanLy/XuLyCaNhanCaiDat.h` | `SRC/QuanLy/XuLyCaNhanCaiDat.cpp` |

*Chúc cả nhóm phối hợp ăn ý và hoàn thành tốt dự án!*
