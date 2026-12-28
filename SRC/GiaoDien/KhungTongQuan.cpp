#include "KhungTongQuan.h"

#include <QDate>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QProgressBar>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>

#include "TienIchHienThi.h"
#include "XuLyTongQuan.h"

static QFrame* taoTheThongSo(const QString& tieuDe, QLabel*& nhanGiaTri, const QString& tenThe, QWidget* cha) {
    QFrame* the = new QFrame(cha);
    the->setObjectName(tenThe);
    the->setFrameShape(QFrame::StyledPanel);

    QVBoxLayout* boCuc = new QVBoxLayout(the);
    boCuc->setContentsMargins(14, 12, 14, 12);
    boCuc->setSpacing(6);

    QLabel* nhanTieuDe = new QLabel(tieuDe, the);
    nhanTieuDe->setObjectName(QStringLiteral("nhanTieuDeThe"));
    nhanGiaTri = new QLabel(QStringLiteral("0 VND"), the);
    nhanGiaTri->setObjectName(QStringLiteral("nhanGiaTriThe"));
    nhanGiaTri->setWordWrap(true);

    boCuc->addWidget(nhanTieuDe);
    boCuc->addWidget(nhanGiaTri);
    return the;
}

KhungTongQuan::KhungTongQuan(DuLieuUngDung* duLieuGoc, QWidget* cha)
    : QFrame(cha), duLieu(duLieuGoc) {
    setObjectName(QStringLiteral("khungTongQuan"));
    setFrameShape(QFrame::StyledPanel);

    QVBoxLayout* boCucChinh = new QVBoxLayout(this);
    boCucChinh->setContentsMargins(18, 16, 18, 18);
    boCucChinh->setSpacing(12);

    // Hang tieu de va bo chon thang/nam
    QHBoxLayout* hangTieuDe = new QHBoxLayout();
    QLabel* tieuDe = new QLabel(QStringLiteral("1. TỔNG QUAN TÀI CHÍNH"), this);
    tieuDe->setObjectName(QStringLiteral("tieuDeKhuVuc"));

    const QDate homNay = QDate::currentDate();
    oChonThang = new QSpinBox(this);
    oChonThang->setRange(1, 12);
    oChonThang->setValue(homNay.month());
    oChonThang->setPrefix(QStringLiteral("Tháng "));

    oChonNam = new QSpinBox(this);
    oChonNam->setRange(2020, 2035);
    oChonNam->setValue(homNay.year());
    oChonNam->setPrefix(QStringLiteral("Năm "));

    nutLamMoi = new QPushButton(QStringLiteral("Làm mới"), this);

    hangTieuDe->addWidget(tieuDe);
    hangTieuDe->addStretch();
    hangTieuDe->addWidget(oChonThang);
    hangTieuDe->addWidget(oChonNam);
    hangTieuDe->addWidget(nutLamMoi);
    boCucChinh->addLayout(hangTieuDe);

    // 4 the thong so
    QGridLayout* luoiThe = new QGridLayout();
    luoiThe->setSpacing(12);
    luoiThe->addWidget(taoTheThongSo(QStringLiteral("Tổng thu"), nhanTongThu, QStringLiteral("theTongThu"), this), 0, 0);
    luoiThe->addWidget(taoTheThongSo(QStringLiteral("Tổng chi"), nhanTongChi, QStringLiteral("theTongChi"), this), 0, 1);
    luoiThe->addWidget(taoTheThongSo(QStringLiteral("Số dư còn lại"), nhanSoDu, QStringLiteral("theSoDu"), this), 0, 2);
    luoiThe->addWidget(taoTheThongSo(QStringLiteral("Khoản chi lớn nhất"), nhanChiLonNhat, QStringLiteral("theLonNhat"), this), 0, 3);
    boCucChinh->addLayout(luoiThe);

    // Thanh tien trinh han muc thang
    QHBoxLayout* hangHanMuc = new QHBoxLayout();
    nhanHanMuc = new QLabel(QStringLiteral("Hạn mức chi tiêu tháng: 0%"), this);
    nhanCanhBao = new QLabel(QStringLiteral(""), this);
    nhanCanhBao->setObjectName(QStringLiteral("nhanCanhBao"));
    hangHanMuc->addWidget(nhanHanMuc);
    hangHanMuc->addStretch();
    hangHanMuc->addWidget(nhanCanhBao);
    boCucChinh->addLayout(hangHanMuc);

    thanhHanMuc = new QProgressBar(this);
    thanhHanMuc->setRange(0, 100);
    thanhHanMuc->setValue(0);
    thanhHanMuc->setTextVisible(true);
    thanhHanMuc->setMinimumHeight(22);
    boCucChinh->addWidget(thanhHanMuc);

    connect(oChonThang, &QSpinBox::valueChanged, this, &KhungTongQuan::capNhatHienThi);
    connect(oChonNam, &QSpinBox::valueChanged, this, &KhungTongQuan::capNhatHienThi);
    connect(nutLamMoi, &QPushButton::clicked, this, &KhungTongQuan::capNhatHienThi);
}

void KhungTongQuan::capNhatHienThi() {
    if (duLieu == nullptr) {
        return;
    }
    const ThongTinTongQuan tt = tinhThongTinTongQuan(*duLieu, oChonThang->value(), oChonNam->value());
    nhanTongThu->setText(dinhDangTienTe(tt.tongThu, duLieu->caiDat));
    nhanTongChi->setText(dinhDangTienTe(tt.tongChi, duLieu->caiDat));
    nhanSoDu->setText(dinhDangTienTe(tt.soDu, duLieu->caiDat));

    if (tt.coGiaoDichChiLonNhat == 1) {
        const QString tenDm = QString::fromUtf8(tt.giaoDichChiLonNhat.danhMuc);
        nhanChiLonNhat->setText(QStringLiteral("%1 (%2)").arg(
            dinhDangTienTe(tt.giaoDichChiLonNhat.soTien, duLieu->caiDat),
            tenDm
        ));
    } else {
        nhanChiLonNhat->setText(QStringLiteral("Chưa có dữ liệu"));
    }

    const int giaTriThanh = qBound(0, static_cast<int>(tt.phanTramHanMuc + 0.5), 100);
    thanhHanMuc->setValue(giaTriThanh);
    thanhHanMuc->setFormat(QStringLiteral("%1%").arg(tt.phanTramHanMuc, 0, 'f', 1));

    nhanHanMuc->setText(QStringLiteral("Hạn mức tháng: %1 / %2 (Số GD: %3)").arg(
        dinhDangTienTe(tt.tongChiThangHienTai, duLieu->caiDat),
        dinhDangTienTe(duLieu->caiDat.hanMucThang, duLieu->caiDat),
        QString::number(tt.tongSoGiaoDich)
    ));

    if (tt.vuotHanMuc == 1) {
        nhanCanhBao->setText(QStringLiteral("CẢNH BÁO: Đã vượt hạn mức tháng!"));
        thanhHanMuc->setStyleSheet(QStringLiteral("QProgressBar::chunk { background-color: #d94343; border-radius: 4px; }"));
    } else {
        nhanCanhBao->setText(QStringLiteral("Trong hạn mức an toàn"));
        thanhHanMuc->setStyleSheet(QStringLiteral("QProgressBar::chunk { background-color: #2f9e66; border-radius: 4px; }"));
    }
}
