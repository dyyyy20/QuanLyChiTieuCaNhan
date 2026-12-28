#pragma once

#include "DuLieuChung.h"

// Hop dong ham Muc 4: So sanh thang (Thanh vien 4)

// So sanh tong thu, tong chi va tung danh muc chi tieu giua hai thang bat ky
KetQuaSoSanhHaiThang soSanhHaiThang(const DanhSachGiaoDich& ds, int thangMot, int namMot, int thangHai, int namHai);

// Tong hop tong thu va tong chi cua 12 thang trong mot nam de ve bieu do cot
BangSoSanhNam thongKeMuoiHaiThang(const DanhSachGiaoDich& ds, int nam);

// Tra ve thang (1..12) co tong chi cao nhat trong bang, hoac 0 neu ca nam khong co chi tieu
int timThangChiNhieuNhat(const BangSoSanhNam& bang);
