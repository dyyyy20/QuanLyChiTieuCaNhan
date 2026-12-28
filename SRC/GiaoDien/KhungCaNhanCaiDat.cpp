#include "KhungCaNhanCaiDat.h"

#include <QComboBox>
#include <QDoubleSpinBox>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QRadioButton>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <cstring>

#include "TienIchHienThi.h"
#include "XuLyCaNhanCaiDat.h"

KhungCaNhanCaiDat::KhungCaNhanCaiDat(DuLieuUngDung* duLieuGoc, const QString& duongDanDuLieu, QWidget* cha)
    : QFrame(cha), duLieu(duLieuGoc), thuMucDuLieu(duongDanDuLieu) {
    setObjectName(QStringLiteral("khungCaNhan"));
    setFrameShape(QFrame::StyledPanel);

    QVBoxLayout* boCucChinh = new QVBoxLayout(this);
    boCucChinh->setContentsMargins(18, 16, 18, 18);
    boCucChinh->setSpacing(12);

    QLabel* tieuDe = new QLabel(QStringLiteral("5. CÁ NHÂN, CÀI ĐẶT & LƯU TRỮ DỮ LIỆU"), this);
    tieuDe->setObjectName(QStringLiteral("tieuDeKhuVuc"));
    boCucChinh->addWidget(tieuDe);

    QHBoxLayout* hangChinh = new QHBoxLayout();
    hangChinh->setSpacing(16);

    // Cot trai: Thong tin ca nhan & Cai dat
    QGroupBox* nhomCaiDat = new QGroupBox(QStringLiteral("Thông tin cá nhân & hiển thị"), this);
    QGridLayout* luoiCaiDat = new QGridLayout(nhomCaiDat);
    luoiCaiDat->setVerticalSpacing(10);
    luoiCaiDat->setHorizontalSpacing(10);

    oTenNguoiDung = new QLineEdit(nhomCaiDat);
    oTenNguoiDung->setPlaceholderText(QStringLiteral("Nhập tên của bạn"));

    oHanMucThang = new QDoubleSpinBox(nhomCaiDat);
    oHanMucThang->setRange(0.0, 1e12);
    oHanMucThang->setDecimals(0);
    oHanMucThang->setSingleStep(500000.0);
    oHanMucThang->setSuffix(QStringLiteral(" VND"));

    oDonViTienTe = new QComboBox(nhomCaiDat);
    oDonViTienTe->addItem(QStringLiteral("VND"), QStringLiteral("VND"));
    oDonViTienTe->addItem(QStringLiteral("USD"), QStringLiteral("USD"));

    oTyGiaUsd = new QDoubleSpinBox(nhomCaiDat);
    oTyGiaUsd->setRange(1.0, 1000000.0);
    oTyGiaUsd->setDecimals(0);
    oTyGiaUsd->setValue(25000.0);
    oTyGiaUsd->setSuffix(QStringLiteral(" VND/USD"));

    QHBoxLayout* hangGiaoDien = new QHBoxLayout();
    nutSang = new QRadioButton(QStringLiteral("Sáng"), nhomCaiDat);
    nutToi = new QRadioButton(QStringLiteral("Tối"), nhomCaiDat);
    nutSang->setChecked(true);
    hangGiaoDien->addWidget(nutSang);
    hangGiaoDien->addWidget(nutToi);
    hangGiaoDien->addStretch();

    nutLuuCaiDat = new QPushButton(QStringLiteral("Lưu cài đặt"), nhomCaiDat);

    luoiCaiDat->addWidget(new QLabel(QStringLiteral("Tên người dùng:"), nhomCaiDat), 0, 0);
    luoiCaiDat->addWidget(oTenNguoiDung, 0, 1);
    luoiCaiDat->addWidget(new QLabel(QStringLiteral("Hạn mức tháng:"), nhomCaiDat), 1, 0);
    luoiCaiDat->addWidget(oHanMucThang, 1, 1);
    luoiCaiDat->addWidget(new QLabel(QStringLiteral("Đơn vị tiền tệ:"), nhomCaiDat), 2, 0);
    luoiCaiDat->addWidget(oDonViTienTe, 2, 1);
    luoiCaiDat->addWidget(new QLabel(QStringLiteral("Tỷ giá USD:"), nhomCaiDat), 3, 0);
    luoiCaiDat->addWidget(oTyGiaUsd, 3, 1);
    luoiCaiDat->addWidget(new QLabel(QStringLiteral("Giao diện:"), nhomCaiDat), 4, 0);
    luoiCaiDat->addLayout(hangGiaoDien, 4, 1);
    luoiCaiDat->addWidget(nutLuuCaiDat, 5, 0, 1, 2);

    // Cot phai: Quan ly danh muc
    QGroupBox* nhomDanhMuc = new QGroupBox(QStringLiteral("Quản lý danh mục Thu / Chi"), this);
    QVBoxLayout* boCucDanhMuc = new QVBoxLayout(nhomDanhMuc);

    QHBoxLayout* hangThemDm = new QHBoxLayout();
    oTenDanhMucMoi = new QLineEdit(nhomDanhMuc);
    oTenDanhMucMoi->setPlaceholderText(QStringLiteral("Tên danh mục mới (VD: AnUong)"));
    oLoaiDanhMucMoi = new QComboBox(nhomDanhMuc);
    oLoaiDanhMucMoi->addItem(QStringLiteral("Chi"), LOAICHI);
    oLoaiDanhMucMoi->addItem(QStringLiteral("Thu"), LOAITHU);
    nutThemDanhMuc = new QPushButton(QStringLiteral("Thêm"), nhomDanhMuc);

    hangThemDm->addWidget(oTenDanhMucMoi, 3);
    hangThemDm->addWidget(oLoaiDanhMucMoi, 1);
    hangThemDm->addWidget(nutThemDanhMuc);
    boCucDanhMuc->addLayout(hangThemDm);

    bangDanhMuc = new QTableWidget(0, 2, nhomDanhMuc);
    bangDanhMuc->setHorizontalHeaderLabels({QStringLiteral("Tên danh mục"), QStringLiteral("Loại")});
    bangDanhMuc->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    bangDanhMuc->setEditTriggers(QAbstractItemView::NoEditTriggers);
    bangDanhMuc->setSelectionBehavior(QAbstractItemView::SelectRows);
    bangDanhMuc->setSelectionMode(QAbstractItemView::SingleSelection);
    bangDanhMuc->setAlternatingRowColors(true);
    bangDanhMuc->setMinimumHeight(150);
    boCucDanhMuc->addWidget(bangDanhMuc);

    nutXoaDanhMuc = new QPushButton(QStringLiteral("Xóa danh mục đang chọn"), nhomDanhMuc);
    boCucDanhMuc->addWidget(nutXoaDanhMuc);

    hangChinh->addWidget(nhomCaiDat, 1);
    hangChinh->addWidget(nhomDanhMuc, 1);
    boCucChinh->addLayout(hangChinh);

    // Hang nut quan ly tep du lieu
    QHBoxLayout* hangTep = new QHBoxLayout();
    QLabel* nhanDuongDan = new QLabel(QStringLiteral("Thư mục dữ liệu: %1").arg(thuMucDuLieu), this);
    nutLuuTep = new QPushButton(QStringLiteral("Lưu ra tệp ngay"), this);
    nutNapTep = new QPushButton(QStringLiteral("Nạp lại từ tệp"), this);
    nutDatLai = new QPushButton(QStringLiteral("Đặt lại mặc định"), this);

    hangTep->addWidget(nhanDuongDan);
    hangTep->addStretch();
    hangTep->addWidget(nutLuuTep);
    hangTep->addWidget(nutNapTep);
    hangTep->addWidget(nutDatLai);
    boCucChinh->addLayout(hangTep);

    connect(nutLuuCaiDat, &QPushButton::clicked, this, &KhungCaNhanCaiDat::xuLyLuuCaiDat);
    connect(nutThemDanhMuc, &QPushButton::clicked, this, &KhungCaNhanCaiDat::xuLyThemDanhMuc);
    connect(nutXoaDanhMuc, &QPushButton::clicked, this, &KhungCaNhanCaiDat::xuLyXoaDanhMuc);
    connect(nutLuuTep, &QPushButton::clicked, this, &KhungCaNhanCaiDat::xuLyLuuTep);
    connect(nutNapTep, &QPushButton::clicked, this, &KhungCaNhanCaiDat::xuLyNapTep);
    connect(nutDatLai, &QPushButton::clicked, this, &KhungCaNhanCaiDat::xuLyDatLaiMacDinh);
    connect(nutSang, &QRadioButton::toggled, this, [this](bool daChon) {
        if (daChon && duLieu != nullptr) {
            emit cheDoToiDaDoi(0);
        }
    });
    connect(nutToi, &QRadioButton::toggled, this, [this](bool daChon) {
        if (daChon && duLieu != nullptr) {
            emit cheDoToiDaDoi(1);
        }
    });
}

void KhungCaNhanCaiDat::capNhatHienThi() {
    if (duLieu == nullptr) {
        return;
    }

    oTenNguoiDung->setText(QString::fromUtf8(duLieu->caiDat.tenNguoiDung));
    oHanMucThang->setValue(duLieu->caiDat.hanMucThang);

    const QString donVi = layDonViHienThi(duLieu->caiDat);
    const int viTriDonVi = oDonViTienTe->findData(donVi.toUpper());
    oDonViTienTe->setCurrentIndex(viTriDonVi >= 0 ? viTriDonVi : 0);

    oTyGiaUsd->setValue(duLieu->caiDat.tyGiaUsd > 0.0 ? duLieu->caiDat.tyGiaUsd : 25000.0);

    nutSang->blockSignals(true);
    nutToi->blockSignals(true);
    if (duLieu->caiDat.cheDoToi == 1) {
        nutToi->setChecked(true);
    } else {
        nutSang->setChecked(true);
    }
    nutSang->blockSignals(false);
    nutToi->blockSignals(false);

    bangDanhMuc->setRowCount(duLieu->danhSachDanhMuc.soLuong);
    for (int i = 0; i < duLieu->danhSachDanhMuc.soLuong; ++i) {
        const DanhMuc& dm = duLieu->danhSachDanhMuc.danhSach[i];
        bangDanhMuc->setItem(i, 0, new QTableWidgetItem(QString::fromUtf8(dm.tenDanhMuc)));
        QTableWidgetItem* oLoai = new QTableWidgetItem(dm.loaiDanhMuc == LOAITHU ? QStringLiteral("Thu") : QStringLiteral("Chi"));
        oLoai->setData(Qt::UserRole, dm.loaiDanhMuc);
        bangDanhMuc->setItem(i, 1, oLoai);
    }
}

void KhungCaNhanCaiDat::xuLyLuuCaiDat() {
    if (duLieu == nullptr) {
        return;
    }
    CaiDatCaNhan moi;
    std::memset(&moi, 0, sizeof(moi));
    saoChepQStringSangChar(oTenNguoiDung->text(), moi.tenNguoiDung, DODAITEN);
    moi.hanMucThang = oHanMucThang->value();
    saoChepQStringSangChar(oDonViTienTe->currentData().toString(), moi.donViTienTe, DODAIDONVI);
    moi.tyGiaUsd = oTyGiaUsd->value();
    moi.cheDoToi = nutToi->isChecked() ? 1 : 0;

    if (capNhatCaiDatCaNhan(duLieu->caiDat, moi) == 1) {
        emit cheDoToiDaDoi(duLieu->caiDat.cheDoToi);
        emit duLieuDaThayDoi();
        QMessageBox::information(this, QStringLiteral("Thành công"), QStringLiteral("Đã cập nhật cài đặt cá nhân."));
    } else {
        QMessageBox::information(
            this,
            QStringLiteral("Chưa lưu được"),
            QStringLiteral("Vui lòng kiểm tra thông tin nhập hoặc hàm capNhatCaiDatCaNhan() trong XuLyCaNhanCaiDat.cpp.")
        );
    }
}

void KhungCaNhanCaiDat::xuLyThemDanhMuc() {
    if (duLieu == nullptr) {
        return;
    }
    char tenMoi[DODAIDANHMUC];
    saoChepQStringSangChar(oTenDanhMucMoi->text(), tenMoi, DODAIDANHMUC);
    const int loai = oLoaiDanhMucMoi->currentData().toInt();

    if (themDanhMuc(duLieu->danhSachDanhMuc, tenMoi, loai) == 1) {
        oTenDanhMucMoi->clear();
        emit duLieuDaThayDoi();
    } else {
        QMessageBox::information(
            this,
            QStringLiteral("Không thể thêm danh mục"),
            QStringLiteral("Kiểm tra tên không rỗng / không trùng, hoặc hàm themDanhMuc() trong XuLyCaNhanCaiDat.cpp.")
        );
    }
}

void KhungCaNhanCaiDat::xuLyXoaDanhMuc() {
    if (duLieu == nullptr) {
        return;
    }
    const int dong = bangDanhMuc->currentRow();
    if (dong < 0) {
        QMessageBox::information(this, QStringLiteral("Chưa chọn dòng"), QStringLiteral("Hãy chọn một danh mục để xóa."));
        return;
    }
    char tenCanXoa[DODAIDANHMUC];
    saoChepQStringSangChar(bangDanhMuc->item(dong, 0)->text(), tenCanXoa, DODAIDANHMUC);
    const int loai = bangDanhMuc->item(dong, 1)->data(Qt::UserRole).toInt();

    if (xoaDanhMuc(duLieu->danhSachDanhMuc, tenCanXoa, loai) == 1) {
        emit duLieuDaThayDoi();
    } else {
        QMessageBox::information(
            this,
            QStringLiteral("Không thể xóa danh mục"),
            QStringLiteral("Kiểm tra hàm xoaDanhMuc() trong XuLyCaNhanCaiDat.cpp.")
        );
    }
}

void KhungCaNhanCaiDat::xuLyLuuTep() {
    if (duLieu == nullptr) {
        return;
    }
    if (luuToanBoDuLieu(*duLieu, thuMucDuLieu.toUtf8().constData()) == 1) {
        QMessageBox::information(this, QStringLiteral("Đã lưu"), QStringLiteral("Đã lưu toàn bộ dữ liệu vào %1.").arg(thuMucDuLieu));
    } else {
        QMessageBox::information(
            this,
            QStringLiteral("Chưa lưu được tệp"),
            QStringLiteral("Kiểm tra hàm luuToanBoDuLieu() trong XuLyCaNhanCaiDat.cpp.")
        );
    }
}

void KhungCaNhanCaiDat::xuLyNapTep() {
    if (duLieu == nullptr) {
        return;
    }
    if (docToanBoDuLieu(*duLieu, thuMucDuLieu.toUtf8().constData()) == 1) {
        emit cheDoToiDaDoi(duLieu->caiDat.cheDoToi);
        emit duLieuDaThayDoi();
        QMessageBox::information(this, QStringLiteral("Đã nạp"), QStringLiteral("Đã nạp dữ liệu từ %1.").arg(thuMucDuLieu));
    } else {
        QMessageBox::information(
            this,
            QStringLiteral("Chưa nạp được tệp"),
            QStringLiteral("Kiểm tra hàm docToanBoDuLieu() trong XuLyCaNhanCaiDat.cpp.")
        );
    }
}

void KhungCaNhanCaiDat::xuLyDatLaiMacDinh() {
    if (duLieu == nullptr) {
        return;
    }
    const QMessageBox::StandardButton xacNhan = QMessageBox::question(
        this,
        QStringLiteral("Xác nhận đặt lại"),
        QStringLiteral("Thao tác này sẽ xóa toàn bộ giao dịch và khôi phục cài đặt mặc định. Bạn chắc chắn chứ?")
    );
    if (xacNhan != QMessageBox::Yes) {
        return;
    }
    datLaiDuLieuMacDinh(*duLieu, thuMucDuLieu.toUtf8().constData());
    emit cheDoToiDaDoi(duLieu->caiDat.cheDoToi);
    emit duLieuDaThayDoi();
}
