#include "KhungThongKeChiTieu.h"

#include <QComboBox>
#include <QDate>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>

#include "BieuDoVeTay.h"
#include "TienIchHienThi.h"
#include "XuLyThongKeChiTieu.h"

KhungThongKeChiTieu::KhungThongKeChiTieu(DuLieuUngDung* duLieuGoc, QWidget* cha)
    : QFrame(cha), duLieu(duLieuGoc) {
    setObjectName(QStringLiteral("khungThongKe"));
    setFrameShape(QFrame::StyledPanel);

    QVBoxLayout* boCucChinh = new QVBoxLayout(this);
    boCucChinh->setContentsMargins(18, 16, 18, 18);
    boCucChinh->setSpacing(12);

    // Hang tieu de va bo loc
    QHBoxLayout* hangLoc = new QHBoxLayout();
    QLabel* tieuDe = new QLabel(QStringLiteral("2. THỐNG KÊ CHI TIÊU THEO DANH MỤC"), this);
    tieuDe->setObjectName(QStringLiteral("tieuDeKhuVuc"));

    oChonLoai = new QComboBox(this);
    oChonLoai->addItem(QStringLiteral("Chi tiêu"), LOAICHI);
    oChonLoai->addItem(QStringLiteral("Thu nhập"), LOAITHU);

    const QDate homNay = QDate::currentDate();
    oChonThang = new QSpinBox(this);
    oChonThang->setRange(0, 12);
    oChonThang->setSpecialValueText(QStringLiteral("Tất cả tháng"));
    oChonThang->setPrefix(QStringLiteral("Tháng "));
    oChonThang->setValue(homNay.month());

    oChonNam = new QSpinBox(this);
    oChonNam->setRange(0, 2035);
    oChonNam->setSpecialValueText(QStringLiteral("Tất cả năm"));
    oChonNam->setPrefix(QStringLiteral("Năm "));
    oChonNam->setValue(homNay.year());

    nutThongKe = new QPushButton(QStringLiteral("Thống kê"), this);

    hangLoc->addWidget(tieuDe);
    hangLoc->addStretch();
    hangLoc->addWidget(oChonLoai);
    hangLoc->addWidget(oChonThang);
    hangLoc->addWidget(oChonNam);
    hangLoc->addWidget(nutThongKe);
    boCucChinh->addLayout(hangLoc);

    // Noi dung chinh: Trai = bieu do tron, Phai = bang chi tiet
    QHBoxLayout* hangNoiDung = new QHBoxLayout();
    hangNoiDung->setSpacing(16);

    bieuDoTron = new BieuDoVeTay(BieuDoVeTay::BieuDoTron, this);
    bieuDoTron->setMinimumWidth(420);
    bieuDoTron->setMinimumHeight(260);

    QVBoxLayout* cotPhai = new QVBoxLayout();
    bangThongKe = new QTableWidget(0, 4, this);
    bangThongKe->setHorizontalHeaderLabels({
        QStringLiteral("Danh mục"),
        QStringLiteral("Số GD"),
        QStringLiteral("Số tiền"),
        QStringLiteral("Tỉ lệ %")
    });
    bangThongKe->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    bangThongKe->setEditTriggers(QAbstractItemView::NoEditTriggers);
    bangThongKe->setSelectionBehavior(QAbstractItemView::SelectRows);
    bangThongKe->setAlternatingRowColors(true);
    bangThongKe->setMinimumHeight(210);

    nhanNhieuNhat = new QLabel(QStringLiteral("Nhiều nhất: Chưa có dữ liệu"), this);
    nhanItNhat = new QLabel(QStringLiteral("Ít nhất: Chưa có dữ liệu"), this);

    cotPhai->addWidget(bangThongKe);
    cotPhai->addWidget(nhanNhieuNhat);
    cotPhai->addWidget(nhanItNhat);

    hangNoiDung->addWidget(bieuDoTron, 5);
    hangNoiDung->addLayout(cotPhai, 6);
    boCucChinh->addLayout(hangNoiDung);

    connect(nutThongKe, &QPushButton::clicked, this, &KhungThongKeChiTieu::capNhatHienThi);
    connect(oChonLoai, &QComboBox::currentIndexChanged, this, &KhungThongKeChiTieu::capNhatHienThi);
    connect(oChonThang, &QSpinBox::valueChanged, this, &KhungThongKeChiTieu::capNhatHienThi);
    connect(oChonNam, &QSpinBox::valueChanged, this, &KhungThongKeChiTieu::capNhatHienThi);
}

void KhungThongKeChiTieu::capNhatHienThi() {
    if (duLieu == nullptr) {
        return;
    }
    const int loai = oChonLoai->currentData().toInt();
    const int thang = oChonThang->value();
    const int nam = oChonNam->value();

    KetQuaThongKe ketQua = thongKeTheoDanhMuc(duLieu->danhSachGiaoDich, loai, thang, nam);
    sapXepThongKeGiamDan(ketQua);
    timDanhMucNhieuVaItNhat(ketQua);

    bieuDoTron->capNhatDuLieuTron(ketQua, duLieu->caiDat);

    bangThongKe->setRowCount(ketQua.soLuongMuc);
    for (int i = 0; i < ketQua.soLuongMuc; ++i) {
        const MucThongKeDanhMuc& muc = ketQua.danhSachMuc[i];
        bangThongKe->setItem(i, 0, new QTableWidgetItem(QString::fromUtf8(muc.tenDanhMuc)));
        bangThongKe->setItem(i, 1, new QTableWidgetItem(QString::number(muc.soGiaoDich)));
        bangThongKe->setItem(i, 2, new QTableWidgetItem(dinhDangTienTe(muc.tongTien, duLieu->caiDat)));
        bangThongKe->setItem(i, 3, new QTableWidgetItem(QStringLiteral("%1%").arg(muc.phanTram, 0, 'f', 1)));
    }

    if (ketQua.viTriNhieuNhat >= 0 && ketQua.viTriNhieuNhat < ketQua.soLuongMuc) {
        const MucThongKeDanhMuc& nhieu = ketQua.danhSachMuc[ketQua.viTriNhieuNhat];
        nhanNhieuNhat->setText(QStringLiteral("Nhiều nhất: %1 — %2 (%3%)").arg(
            QString::fromUtf8(nhieu.tenDanhMuc),
            dinhDangTienTe(nhieu.tongTien, duLieu->caiDat),
            QString::number(nhieu.phanTram, 'f', 1)
        ));
    } else {
        nhanNhieuNhat->setText(QStringLiteral("Nhiều nhất: Chưa có dữ liệu"));
    }

    if (ketQua.viTriItNhat >= 0 && ketQua.viTriItNhat < ketQua.soLuongMuc) {
        const MucThongKeDanhMuc& it = ketQua.danhSachMuc[ketQua.viTriItNhat];
        nhanItNhat->setText(QStringLiteral("Ít nhất: %1 — %2 (%3%)").arg(
            QString::fromUtf8(it.tenDanhMuc),
            dinhDangTienTe(it.tongTien, duLieu->caiDat),
            QString::number(it.phanTram, 'f', 1)
        ));
    } else {
        nhanItNhat->setText(QStringLiteral("Ít nhất: Chưa có dữ liệu"));
    }
}

void KhungThongKeChiTieu::datCheDoToi(int cheDoToi) {
    bieuDoTron->datCheDoToi(cheDoToi);
}
