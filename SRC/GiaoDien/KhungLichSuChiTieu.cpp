#include "KhungLichSuChiTieu.h"

#include <QComboBox>
#include <QDate>
#include <QDateEdit>
#include <QDoubleSpinBox>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <cstring>

#include "TienIchHienThi.h"
#include "XuLyLichSuChiTieu.h"

KhungLichSuChiTieu::KhungLichSuChiTieu(DuLieuUngDung* duLieuGoc, QWidget* cha)
    : QFrame(cha), duLieu(duLieuGoc), maDangSua(-1) {
    setObjectName(QStringLiteral("khungLichSu"));
    setFrameShape(QFrame::StyledPanel);

    QVBoxLayout* boCucChinh = new QVBoxLayout(this);
    boCucChinh->setContentsMargins(18, 16, 18, 18);
    boCucChinh->setSpacing(12);

    QLabel* tieuDe = new QLabel(QStringLiteral("3. LỊCH SỬ CHI TIÊU & GIAO DỊCH"), this);
    tieuDe->setObjectName(QStringLiteral("tieuDeKhuVuc"));
    boCucChinh->addWidget(tieuDe);

    // Nhom nhap / sua giao dich
    QGroupBox* nhomNhap = new QGroupBox(QStringLiteral("Thêm / Sửa giao dịch"), this);
    QGridLayout* luoiNhap = new QGridLayout(nhomNhap);
    luoiNhap->setHorizontalSpacing(10);
    luoiNhap->setVerticalSpacing(8);

    oLoaiNhap = new QComboBox(nhomNhap);
    oLoaiNhap->addItem(QStringLiteral("Chi tiêu"), LOAICHI);
    oLoaiNhap->addItem(QStringLiteral("Thu nhập"), LOAITHU);

    oDanhMucNhap = new QComboBox(nhomNhap);
    oDanhMucNhap->setEditable(true);
    oDanhMucNhap->setPlaceholderText(QStringLiteral("Chọn hoặc nhập danh mục"));

    oSoTienNhap = new QDoubleSpinBox(nhomNhap);
    oSoTienNhap->setRange(0.0, 1e12);
    oSoTienNhap->setDecimals(0);
    oSoTienNhap->setSingleStep(10000.0);
    oSoTienNhap->setSuffix(QStringLiteral(" VND"));

    oNgayNhap = new QDateEdit(QDate::currentDate(), nhomNhap);
    oNgayNhap->setDisplayFormat(QStringLiteral("dd/MM/yyyy"));
    oNgayNhap->setCalendarPopup(true);

    oGhiChuNhap = new QLineEdit(nhomNhap);
    oGhiChuNhap->setPlaceholderText(QStringLiteral("Ghi chú ngắn (không chứa dấu |)"));

    nutLuuGiaoDich = new QPushButton(QStringLiteral("Thêm giao dịch"), nhomNhap);
    nutHuySua = new QPushButton(QStringLiteral("Hủy sửa"), nhomNhap);
    nutHuySua->setEnabled(false);

    luoiNhap->addWidget(new QLabel(QStringLiteral("Loại:"), nhomNhap), 0, 0);
    luoiNhap->addWidget(oLoaiNhap, 0, 1);
    luoiNhap->addWidget(new QLabel(QStringLiteral("Danh mục:"), nhomNhap), 0, 2);
    luoiNhap->addWidget(oDanhMucNhap, 0, 3);
    luoiNhap->addWidget(new QLabel(QStringLiteral("Số tiền (VND):"), nhomNhap), 0, 4);
    luoiNhap->addWidget(oSoTienNhap, 0, 5);

    luoiNhap->addWidget(new QLabel(QStringLiteral("Ngày:"), nhomNhap), 1, 0);
    luoiNhap->addWidget(oNgayNhap, 1, 1);
    luoiNhap->addWidget(new QLabel(QStringLiteral("Ghi chú:"), nhomNhap), 1, 2);
    luoiNhap->addWidget(oGhiChuNhap, 1, 3, 1, 1);
    luoiNhap->addWidget(nutLuuGiaoDich, 1, 4);
    luoiNhap->addWidget(nutHuySua, 1, 5);
    boCucChinh->addWidget(nhomNhap);

    // Thanh tim kiem va loc
    QHBoxLayout* hangLoc = new QHBoxLayout();
    hangLoc->setSpacing(8);

    oTuKhoaLoc = new QLineEdit(this);
    oTuKhoaLoc->setPlaceholderText(QStringLiteral("Tìm theo từ khóa ghi chú / danh mục..."));

    oLoaiLoc = new QComboBox(this);
    oLoaiLoc->addItem(QStringLiteral("Tất cả loại"), -1);
    oLoaiLoc->addItem(QStringLiteral("Chi tiêu"), LOAICHI);
    oLoaiLoc->addItem(QStringLiteral("Thu nhập"), LOAITHU);

    oDanhMucLoc = new QComboBox(this);
    oDanhMucLoc->addItem(QStringLiteral("Tất cả danh mục"), QStringLiteral(""));

    oThangLoc = new QSpinBox(this);
    oThangLoc->setRange(0, 12);
    oThangLoc->setSpecialValueText(QStringLiteral("Tất cả tháng"));
    oThangLoc->setPrefix(QStringLiteral("Tháng "));
    oThangLoc->setValue(0);

    oNamLoc = new QSpinBox(this);
    oNamLoc->setRange(0, 2035);
    oNamLoc->setSpecialValueText(QStringLiteral("Tất cả năm"));
    oNamLoc->setPrefix(QStringLiteral("Năm "));
    oNamLoc->setValue(0);

    oSapXep = new QComboBox(this);
    oSapXep->addItem(QStringLiteral("Mới nhất trước"), 0);
    oSapXep->addItem(QStringLiteral("Cũ nhất trước"), 1);
    oSapXep->addItem(QStringLiteral("Số tiền giảm dần"), 2);
    oSapXep->addItem(QStringLiteral("Số tiền tăng dần"), 3);

    nutLoc = new QPushButton(QStringLiteral("Lọc"), this);

    hangLoc->addWidget(oTuKhoaLoc, 3);
    hangLoc->addWidget(oLoaiLoc, 1);
    hangLoc->addWidget(oDanhMucLoc, 1);
    hangLoc->addWidget(oThangLoc, 1);
    hangLoc->addWidget(oNamLoc, 1);
    hangLoc->addWidget(oSapXep, 1);
    hangLoc->addWidget(nutLoc);
    boCucChinh->addLayout(hangLoc);

    // Bang lich su giao dich
    bangLichSu = new QTableWidget(0, 6, this);
    bangLichSu->setHorizontalHeaderLabels({
        QStringLiteral("Mã"),
        QStringLiteral("Ngày"),
        QStringLiteral("Loại"),
        QStringLiteral("Danh mục"),
        QStringLiteral("Số tiền"),
        QStringLiteral("Ghi chú")
    });
    bangLichSu->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    bangLichSu->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    bangLichSu->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    bangLichSu->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    bangLichSu->setEditTriggers(QAbstractItemView::NoEditTriggers);
    bangLichSu->setSelectionBehavior(QAbstractItemView::SelectRows);
    bangLichSu->setSelectionMode(QAbstractItemView::SingleSelection);
    bangLichSu->setAlternatingRowColors(true);
    bangLichSu->setMinimumHeight(230);
    boCucChinh->addWidget(bangLichSu);

    // Nut sua / xoa dong chon
    QHBoxLayout* hangNutDong = new QHBoxLayout();
    hangNutDong->addStretch();
    nutSuaDong = new QPushButton(QStringLiteral("Sửa dòng đang chọn"), this);
    nutXoaDong = new QPushButton(QStringLiteral("Xóa dòng đang chọn"), this);
    hangNutDong->addWidget(nutSuaDong);
    hangNutDong->addWidget(nutXoaDong);
    boCucChinh->addLayout(hangNutDong);

    connect(oLoaiNhap, &QComboBox::currentIndexChanged, this, &KhungLichSuChiTieu::napDanhSachDanhMucForm);
    connect(nutLuuGiaoDich, &QPushButton::clicked, this, &KhungLichSuChiTieu::xuLyLuuGiaoDich);
    connect(nutHuySua, &QPushButton::clicked, this, &KhungLichSuChiTieu::xuLyHuySua);
    connect(nutSuaDong, &QPushButton::clicked, this, &KhungLichSuChiTieu::xuLyChonSua);
    connect(nutXoaDong, &QPushButton::clicked, this, &KhungLichSuChiTieu::xuLyXoa);
    connect(nutLoc, &QPushButton::clicked, this, &KhungLichSuChiTieu::taiBangLichSu);
    connect(oLoaiLoc, &QComboBox::currentIndexChanged, this, &KhungLichSuChiTieu::taiBangLichSu);
    connect(oDanhMucLoc, &QComboBox::currentIndexChanged, this, &KhungLichSuChiTieu::taiBangLichSu);
    connect(oThangLoc, &QSpinBox::valueChanged, this, &KhungLichSuChiTieu::taiBangLichSu);
    connect(oNamLoc, &QSpinBox::valueChanged, this, &KhungLichSuChiTieu::taiBangLichSu);
    connect(oSapXep, &QComboBox::currentIndexChanged, this, &KhungLichSuChiTieu::taiBangLichSu);
}

void KhungLichSuChiTieu::capNhatHienThi() {
    napDanhSachDanhMucForm();
    napDanhSachDanhMucLoc();
    taiBangLichSu();
}

void KhungLichSuChiTieu::napDanhSachDanhMucForm() {
    if (duLieu == nullptr) {
        return;
    }
    const QString giaTriCu = oDanhMucNhap->currentText();
    const int loaiDangChon = oLoaiNhap->currentData().toInt();

    oDanhMucNhap->blockSignals(true);
    oDanhMucNhap->clear();
    for (int i = 0; i < duLieu->danhSachDanhMuc.soLuong; ++i) {
        const DanhMuc& dm = duLieu->danhSachDanhMuc.danhSach[i];
        if (dm.loaiDanhMuc == loaiDangChon) {
            oDanhMucNhap->addItem(QString::fromUtf8(dm.tenDanhMuc));
        }
    }
    if (!giaTriCu.isEmpty()) {
        oDanhMucNhap->setCurrentText(giaTriCu);
    }
    oDanhMucNhap->blockSignals(false);
}

void KhungLichSuChiTieu::napDanhSachDanhMucLoc() {
    if (duLieu == nullptr) {
        return;
    }
    const QString giaTriCu = oDanhMucLoc->currentData().toString();
    oDanhMucLoc->blockSignals(true);
    oDanhMucLoc->clear();
    oDanhMucLoc->addItem(QStringLiteral("Tất cả danh mục"), QStringLiteral(""));
    for (int i = 0; i < duLieu->danhSachDanhMuc.soLuong; ++i) {
        const QString ten = QString::fromUtf8(duLieu->danhSachDanhMuc.danhSach[i].tenDanhMuc);
        if (oDanhMucLoc->findData(ten) < 0) {
            oDanhMucLoc->addItem(ten, ten);
        }
    }
    const int viTri = oDanhMucLoc->findData(giaTriCu);
    oDanhMucLoc->setCurrentIndex(viTri >= 0 ? viTri : 0);
    oDanhMucLoc->blockSignals(false);
}

void KhungLichSuChiTieu::xuLyLuuGiaoDich() {
    if (duLieu == nullptr) {
        return;
    }

    GiaoDich gd;
    std::memset(&gd, 0, sizeof(gd));
    gd.loaiGiaoDich = oLoaiNhap->currentData().toInt();
    gd.soTien = oSoTienNhap->value();

    const QDate ngayChon = oNgayNhap->date();
    gd.ngayThucHien.ngay = ngayChon.day();
    gd.ngayThucHien.thang = ngayChon.month();
    gd.ngayThucHien.nam = ngayChon.year();

    saoChepQStringSangChar(oDanhMucNhap->currentText(), gd.danhMuc, DODAIDANHMUC);
    QString ghiChu = oGhiChuNhap->text().trimmed();
    ghiChu.replace(QLatin1Char('|'), QLatin1Char('/'));
    saoChepQStringSangChar(ghiChu, gd.ghiChu, DODAIGHICHU);

    if (maDangSua < 0) {
        if (themGiaoDich(duLieu->danhSachGiaoDich, gd) == 1) {
            oSoTienNhap->setValue(0.0);
            oGhiChuNhap->clear();
            emit duLieuDaThayDoi();
        } else {
            QMessageBox::information(
                this,
                QStringLiteral("Không thể thêm giao dịch"),
                QStringLiteral("Chưa thêm được giao dịch. Vui lòng kiểm tra số tiền (> 0), ngày hợp lệ, hoặc thành viên 3 đã cài đặt hàm themGiaoDich() trong XuLyLichSuChiTieu.cpp chưa.")
            );
        }
    } else {
        if (suaGiaoDich(duLieu->danhSachGiaoDich, maDangSua, gd) == 1) {
            xuLyHuySua();
            emit duLieuDaThayDoi();
        } else {
            QMessageBox::information(
                this,
                QStringLiteral("Không thể sửa giao dịch"),
                QStringLiteral("Chưa cập nhật được giao dịch. Vui lòng kiểm tra dữ liệu nhập hoặc hàm suaGiaoDich() trong XuLyLichSuChiTieu.cpp.")
            );
        }
    }
}

void KhungLichSuChiTieu::xuLyHuySua() {
    maDangSua = -1;
    nutLuuGiaoDich->setText(QStringLiteral("Thêm giao dịch"));
    nutHuySua->setEnabled(false);
    oSoTienNhap->setValue(0.0);
    oGhiChuNhap->clear();
}

void KhungLichSuChiTieu::xuLyChonSua() {
    if (duLieu == nullptr) {
        return;
    }
    const int dong = bangLichSu->currentRow();
    if (dong < 0) {
        QMessageBox::information(this, QStringLiteral("Chưa chọn dòng"), QStringLiteral("Hãy chọn một giao dịch trong bảng trước khi bấm Sửa."));
        return;
    }
    const QTableWidgetItem* oMa = bangLichSu->item(dong, 0);
    if (oMa == nullptr) {
        return;
    }
    const int ma = oMa->text().toInt();
    const int viTri = timViTriTheoMa(duLieu->danhSachGiaoDich, ma);
    if (viTri < 0) {
        QMessageBox::information(this, QStringLiteral("Không tìm thấy"), QStringLiteral("Không tìm thấy mã giao dịch (kiểm tra hàm timViTriTheoMa trong XuLyLichSuChiTieu.cpp)."));
        return;
    }
    const GiaoDich& gd = duLieu->danhSachGiaoDich.danhSach[viTri];
    maDangSua = gd.maGiaoDich;
    const int viTriLoai = oLoaiNhap->findData(gd.loaiGiaoDich);
    if (viTriLoai >= 0) {
        oLoaiNhap->setCurrentIndex(viTriLoai);
    }
    napDanhSachDanhMucForm();
    oDanhMucNhap->setCurrentText(QString::fromUtf8(gd.danhMuc));
    oSoTienNhap->setValue(gd.soTien);
    oNgayNhap->setDate(QDate(gd.ngayThucHien.nam, gd.ngayThucHien.thang, gd.ngayThucHien.ngay));
    oGhiChuNhap->setText(QString::fromUtf8(gd.ghiChu));
    nutLuuGiaoDich->setText(QStringLiteral("Lưu sửa"));
    nutHuySua->setEnabled(true);
}

void KhungLichSuChiTieu::xuLyXoa() {
    if (duLieu == nullptr) {
        return;
    }
    const int dong = bangLichSu->currentRow();
    if (dong < 0) {
        QMessageBox::information(this, QStringLiteral("Chưa chọn dòng"), QStringLiteral("Hãy chọn một giao dịch trong bảng trước khi bấm Xóa."));
        return;
    }
    const QTableWidgetItem* oMa = bangLichSu->item(dong, 0);
    if (oMa == nullptr) {
        return;
    }
    const int ma = oMa->text().toInt();
    const QMessageBox::StandardButton xacNhan = QMessageBox::question(
        this,
        QStringLiteral("Xác nhận xóa"),
        QStringLiteral("Bạn có chắc muốn xóa giao dịch mã %1?").arg(ma)
    );
    if (xacNhan != QMessageBox::Yes) {
        return;
    }
    if (xoaGiaoDich(duLieu->danhSachGiaoDich, ma) == 1) {
        if (maDangSua == ma) {
            xuLyHuySua();
        }
        emit duLieuDaThayDoi();
    } else {
        QMessageBox::information(
            this,
            QStringLiteral("Không thể xóa"),
            QStringLiteral("Chưa xóa được giao dịch (kiểm tra hàm xoaGiaoDich trong XuLyLichSuChiTieu.cpp).")
        );
    }
}

void KhungLichSuChiTieu::taiBangLichSu() {
    if (duLieu == nullptr) {
        return;
    }

    BoLocLichSu boLoc;
    std::memset(&boLoc, 0, sizeof(boLoc));
    boLoc.loaiGiaoDich = oLoaiLoc->currentData().toInt();
    saoChepQStringSangChar(oDanhMucLoc->currentData().toString(), boLoc.danhMuc, DODAIDANHMUC);
    boLoc.thang = oThangLoc->value();
    boLoc.nam = oNamLoc->value();
    saoChepQStringSangChar(oTuKhoaLoc->text(), boLoc.tuKhoa, DODAIGHICHU);

    GiaoDich mangKetQua[TOIDAGIAODICH];
    const int soKetQua = locVaTimKiemGiaoDich(duLieu->danhSachGiaoDich, boLoc, mangKetQua, TOIDAGIAODICH);
    if (soKetQua > 0) {
        sapXepGiaoDich(mangKetQua, soKetQua, oSapXep->currentData().toInt());
    }

    bangLichSu->setRowCount(soKetQua);
    for (int i = 0; i < soKetQua; ++i) {
        const GiaoDich& gd = mangKetQua[i];
        const QString chuoiNgay = QStringLiteral("%1/%2/%3")
            .arg(gd.ngayThucHien.ngay, 2, 10, QLatin1Char('0'))
            .arg(gd.ngayThucHien.thang, 2, 10, QLatin1Char('0'))
            .arg(gd.ngayThucHien.nam, 4, 10, QLatin1Char('0'));
        const QString chuoiLoai = (gd.loaiGiaoDich == LOAITHU) ? QStringLiteral("Thu") : QStringLiteral("Chi");

        bangLichSu->setItem(i, 0, new QTableWidgetItem(QString::number(gd.maGiaoDich)));
        bangLichSu->setItem(i, 1, new QTableWidgetItem(chuoiNgay));
        bangLichSu->setItem(i, 2, new QTableWidgetItem(chuoiLoai));
        bangLichSu->setItem(i, 3, new QTableWidgetItem(QString::fromUtf8(gd.danhMuc)));
        bangLichSu->setItem(i, 4, new QTableWidgetItem(dinhDangTienTe(gd.soTien, duLieu->caiDat)));
        bangLichSu->setItem(i, 5, new QTableWidgetItem(QString::fromUtf8(gd.ghiChu)));
    }
}
