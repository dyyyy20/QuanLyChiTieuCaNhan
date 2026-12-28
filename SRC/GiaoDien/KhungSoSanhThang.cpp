#include "KhungSoSanhThang.h"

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
#include "XuLySoSanhThang.h"

KhungSoSanhThang::KhungSoSanhThang(DuLieuUngDung* duLieuGoc, QWidget* cha)
    : QFrame(cha), duLieu(duLieuGoc) {
    setObjectName(QStringLiteral("khungSoSanh"));
    setFrameShape(QFrame::StyledPanel);

    QVBoxLayout* boCucChinh = new QVBoxLayout(this);
    boCucChinh->setContentsMargins(18, 16, 18, 18);
    boCucChinh->setSpacing(12);

    QLabel* tieuDe = new QLabel(QStringLiteral("4. SO SÁNH THÁNG & BIỂU ĐỒ NĂM"), this);
    tieuDe->setObjectName(QStringLiteral("tieuDeKhuVuc"));
    boCucChinh->addWidget(tieuDe);

    const QDate homNay = QDate::currentDate();
    const QDate thangTruoc = homNay.addMonths(-1);

    // Hang chon hai thang va nam bieu do
    QHBoxLayout* hangChon = new QHBoxLayout();
    hangChon->setSpacing(8);

    oThangMot = new QSpinBox(this);
    oThangMot->setRange(1, 12);
    oThangMot->setPrefix(QStringLiteral("T"));
    oThangMot->setValue(thangTruoc.month());

    oNamMot = new QSpinBox(this);
    oNamMot->setRange(2020, 2035);
    oNamMot->setValue(thangTruoc.year());

    oThangHai = new QSpinBox(this);
    oThangHai->setRange(1, 12);
    oThangHai->setPrefix(QStringLiteral("T"));
    oThangHai->setValue(homNay.month());

    oNamHai = new QSpinBox(this);
    oNamHai->setRange(2020, 2035);
    oNamHai->setValue(homNay.year());

    oNamBieuDo = new QSpinBox(this);
    oNamBieuDo->setRange(2020, 2035);
    oNamBieuDo->setPrefix(QStringLiteral("Biểu đồ năm "));
    oNamBieuDo->setValue(homNay.year());

    nutSoSanh = new QPushButton(QStringLiteral("So sánh"), this);

    hangChon->addWidget(new QLabel(QStringLiteral("Tháng 1:"), this));
    hangChon->addWidget(oThangMot);
    hangChon->addWidget(oNamMot);
    hangChon->addWidget(new QLabel(QStringLiteral("so với Tháng 2:"), this));
    hangChon->addWidget(oThangHai);
    hangChon->addWidget(oNamHai);
    hangChon->addStretch();
    hangChon->addWidget(oNamBieuDo);
    hangChon->addWidget(nutSoSanh);
    boCucChinh->addLayout(hangChon);

    // Tom tat chenh lech
    QHBoxLayout* hangTomTat = new QHBoxLayout();
    nhanTomTatChi = new QLabel(QStringLiteral("Chênh lệch chi tiêu: 0 VND (0.0%)"), this);
    nhanThangCaoNhat = new QLabel(QStringLiteral("Tháng chi nhiều nhất năm: Chưa có dữ liệu"), this);
    hangTomTat->addWidget(nhanTomTatChi);
    hangTomTat->addStretch();
    hangTomTat->addWidget(nhanThangCaoNhat);
    boCucChinh->addLayout(hangTomTat);

    // Noi dung chinh: Trai = bieu do cot 12 thang, Phai = bang so sanh danh muc
    QHBoxLayout* hangNoiDung = new QHBoxLayout();
    hangNoiDung->setSpacing(16);

    bieuDoCot = new BieuDoVeTay(BieuDoVeTay::BieuDoCotNam, this);
    bieuDoCot->setMinimumWidth(460);
    bieuDoCot->setMinimumHeight(260);

    bangSoSanh = new QTableWidget(0, 4, this);
    bangSoSanh->setHorizontalHeaderLabels({
        QStringLiteral("Danh mục"),
        QStringLiteral("Tháng 1"),
        QStringLiteral("Tháng 2"),
        QStringLiteral("Chênh lệch")
    });
    bangSoSanh->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    bangSoSanh->setEditTriggers(QAbstractItemView::NoEditTriggers);
    bangSoSanh->setSelectionBehavior(QAbstractItemView::SelectRows);
    bangSoSanh->setAlternatingRowColors(true);
    bangSoSanh->setMinimumHeight(240);

    hangNoiDung->addWidget(bieuDoCot, 6);
    hangNoiDung->addWidget(bangSoSanh, 5);
    boCucChinh->addLayout(hangNoiDung);

    connect(nutSoSanh, &QPushButton::clicked, this, &KhungSoSanhThang::capNhatHienThi);
    connect(oThangMot, &QSpinBox::valueChanged, this, &KhungSoSanhThang::capNhatHienThi);
    connect(oNamMot, &QSpinBox::valueChanged, this, &KhungSoSanhThang::capNhatHienThi);
    connect(oThangHai, &QSpinBox::valueChanged, this, &KhungSoSanhThang::capNhatHienThi);
    connect(oNamHai, &QSpinBox::valueChanged, this, &KhungSoSanhThang::capNhatHienThi);
    connect(oNamBieuDo, &QSpinBox::valueChanged, this, &KhungSoSanhThang::capNhatHienThi);
}

void KhungSoSanhThang::capNhatHienThi() {
    if (duLieu == nullptr) {
        return;
    }

    const KetQuaSoSanhHaiThang kq = soSanhHaiThang(
        duLieu->danhSachGiaoDich,
        oThangMot->value(), oNamMot->value(),
        oThangHai->value(), oNamHai->value()
    );

    const QString dau = (kq.chenhLechChi > 0.0) ? QStringLiteral("+") : QStringLiteral("");
    nhanTomTatChi->setText(QStringLiteral("Tổng chi T%1/%2: %3  |  T%4/%5: %6  |  Chênh lệch: %7%8 (%7%9%)").arg(
        QString::number(kq.thangMot), QString::number(kq.namMot), dinhDangTienTe(kq.tongChiThangMot, duLieu->caiDat),
        QString::number(kq.thangHai), QString::number(kq.namHai), dinhDangTienTe(kq.tongChiThangHai, duLieu->caiDat),
        dau, dinhDangTienTe(kq.chenhLechChi, duLieu->caiDat), QString::number(kq.phanTramThayDoiChi, 'f', 1)
    ));

    bangSoSanh->setHorizontalHeaderLabels({
        QStringLiteral("Danh mục"),
        QStringLiteral("T%1/%2").arg(kq.thangMot).arg(kq.namMot),
        QStringLiteral("T%1/%2").arg(kq.thangHai).arg(kq.namHai),
        QStringLiteral("Chênh lệch")
    });
    bangSoSanh->setRowCount(kq.soLuongDanhMuc);
    for (int i = 0; i < kq.soLuongDanhMuc; ++i) {
        const SoSanhDanhMucThang& dong = kq.chiTietDanhMuc[i];
        const QString dauDong = (dong.chenhLech > 0.0) ? QStringLiteral("+") : QStringLiteral("");
        bangSoSanh->setItem(i, 0, new QTableWidgetItem(QString::fromUtf8(dong.tenDanhMuc)));
        bangSoSanh->setItem(i, 1, new QTableWidgetItem(dinhDangTienTe(dong.tienThangMot, duLieu->caiDat)));
        bangSoSanh->setItem(i, 2, new QTableWidgetItem(dinhDangTienTe(dong.tienThangHai, duLieu->caiDat)));
        bangSoSanh->setItem(i, 3, new QTableWidgetItem(QStringLiteral("%1%2").arg(dauDong, dinhDangTienTe(dong.chenhLech, duLieu->caiDat))));
    }

    const BangSoSanhNam bangNam = thongKeMuoiHaiThang(duLieu->danhSachGiaoDich, oNamBieuDo->value());
    bieuDoCot->capNhatDuLieuCot(bangNam, duLieu->caiDat);

    const int thangCaoNhat = timThangChiNhieuNhat(bangNam);
    if (thangCaoNhat >= 1 && thangCaoNhat <= 12) {
        nhanThangCaoNhat->setText(QStringLiteral("Tháng chi nhiều nhất năm %1: Tháng %2 (%3)").arg(
            QString::number(bangNam.nam),
            QString::number(thangCaoNhat),
            dinhDangTienTe(bangNam.danhSachThang[thangCaoNhat - 1].tongChi, duLieu->caiDat)
        ));
    } else {
        nhanThangCaoNhat->setText(QStringLiteral("Tháng chi nhiều nhất năm %1: Chưa có dữ liệu").arg(bangNam.nam));
    }
}

void KhungSoSanhThang::datCheDoToi(int cheDoToi) {
    bieuDoCot->datCheDoToi(cheDoToi);
}
