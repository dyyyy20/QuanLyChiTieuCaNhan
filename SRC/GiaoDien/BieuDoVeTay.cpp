#include "BieuDoVeTay.h"

#include <QColor>
#include <QFont>
#include <QPaintEvent>
#include <QPainter>
#include <QRectF>
#include <QString>
#include <algorithm>
#include <cmath>
#include <cstring>

#include "TienIchHienThi.h"

BieuDoVeTay::BieuDoVeTay(KieuBieuDo kieu, QWidget* cha)
    : QWidget(cha), kieuBieuDo(kieu), cheDoToi(0) {
    std::memset(&duLieuTron, 0, sizeof(duLieuTron));
    duLieuTron.viTriNhieuNhat = -1;
    duLieuTron.viTriItNhat = -1;

    std::memset(&duLieuCot, 0, sizeof(duLieuCot));
    for (int i = 0; i < 12; ++i) {
        duLieuCot.danhSachThang[i].thang = i + 1;
    }

    std::memset(&caiDatHienTai, 0, sizeof(caiDatHienTai));
    std::strcpy(caiDatHienTai.donViTienTe, "VND");
    caiDatHienTai.tyGiaUsd = 25000.0;

    setMinimumHeight(260);
    setMinimumWidth(340);
}

void BieuDoVeTay::capNhatDuLieuTron(const KetQuaThongKe& ketQua, const CaiDatCaNhan& caiDat) {
    duLieuTron = ketQua;
    caiDatHienTai = caiDat;
    update();
}

void BieuDoVeTay::capNhatDuLieuCot(const BangSoSanhNam& bang, const CaiDatCaNhan& caiDat) {
    duLieuCot = bang;
    caiDatHienTai = caiDat;
    update();
}

void BieuDoVeTay::datCheDoToi(int cheDo) {
    cheDoToi = cheDo;
    update();
}

void BieuDoVeTay::paintEvent(QPaintEvent* suKien) {
    (void)suKien;
    QPainter butVe(this);
    butVe.setRenderHint(QPainter::Antialiasing, true);

    const QColor mauNen = cheDoToi ? QColor(36, 42, 54) : QColor(255, 255, 255);
    const QColor mauVien = cheDoToi ? QColor(82, 94, 118) : QColor(200, 212, 224);

    butVe.setBrush(mauNen);
    butVe.setPen(QPen(mauVien, 1));
    butVe.drawRoundedRect(rect().adjusted(1, 1, -1, -1), 10, 10);

    if (kieuBieuDo == BieuDoTron) {
        veBieuDoTron(butVe);
    } else {
        veBieuDoCot(butVe);
    }
}

void BieuDoVeTay::veBieuDoTron(QPainter& butVe) {
    const QColor mauChu = cheDoToi ? QColor(232, 238, 246) : QColor(35, 45, 58);
    const QColor mauChuPhu = cheDoToi ? QColor(168, 178, 194) : QColor(100, 115, 130);

    const QColor bangMau[] = {
        QColor(52, 152, 219),
        QColor(46, 204, 113),
        QColor(231, 76, 60),
        QColor(241, 196, 15),
        QColor(155, 89, 182),
        QColor(230, 126, 34),
        QColor(26, 188, 156),
        QColor(52, 73, 94),
        QColor(232, 67, 147),
        QColor(127, 140, 141)
    };
    const int soMau = static_cast<int>(sizeof(bangMau) / sizeof(bangMau[0]));

    const int le = 18;
    const int kichThuocVong = qMax(120, qMin(width() - 180, height() - le * 2 - 20));
    const QRectF khungVong(le, (height() - kichThuocVong) / 2.0, kichThuocVong, kichThuocVong);

    if (duLieuTron.soLuongMuc <= 0 || duLieuTron.tongTienTatCa <= 0.0) {
        butVe.setBrush(cheDoToi ? QColor(58, 66, 82) : QColor(230, 236, 242));
        butVe.setPen(Qt::NoPen);
        butVe.drawEllipse(khungVong);

        butVe.setPen(mauChuPhu);
        QFont phong = butVe.font();
        phong.setPointSize(9);
        butVe.setFont(phong);
        butVe.drawText(rect(), Qt::AlignCenter, QStringLiteral("Chưa có dữ liệu thống kê"));
        return;
    }

    double gocBatDau = 90.0 * 16.0;
    for (int i = 0; i < duLieuTron.soLuongMuc; ++i) {
        const MucThongKeDanhMuc& muc = duLieuTron.danhSachMuc[i];
        const double tiLe = muc.tongTien / duLieuTron.tongTienTatCa;
        const double gocQuet = -tiLe * 360.0 * 16.0;
        if (std::fabs(gocQuet) < 0.5) {
            continue;
        }
        butVe.setBrush(bangMau[i % soMau]);
        butVe.setPen(QPen(cheDoToi ? QColor(36, 42, 54) : Qt::white, 1.5));
        butVe.drawPie(khungVong, qRound(gocBatDau), qRound(gocQuet));
        gocBatDau += gocQuet;
    }

    // Ve lo tron o giua tao kieu donut gon gang
    const double tyLeLo = 0.48;
    const double kichThuocLo = kichThuocVong * tyLeLo;
    const QRectF khungLo(
        khungVong.center().x() - kichThuocLo / 2.0,
        khungVong.center().y() - kichThuocLo / 2.0,
        kichThuocLo,
        kichThuocLo
    );
    butVe.setBrush(cheDoToi ? QColor(36, 42, 54) : Qt::white);
    butVe.setPen(Qt::NoPen);
    butVe.drawEllipse(khungLo);

    butVe.setPen(mauChu);
    QFont phongGiua = butVe.font();
    phongGiua.setPointSize(8);
    phongGiua.setBold(true);
    butVe.setFont(phongGiua);
    butVe.drawText(khungLo, Qt::AlignCenter, QStringLiteral("Tổng\n%1").arg(dinhDangTienTe(duLieuTron.tongTienTatCa, caiDatHienTai)));

    // Ve chu thich ben phai
    const int xChuThich = static_cast<int>(khungVong.right()) + 20;
    int yChuThich = 22;
    QFont phongChuThich = butVe.font();
    phongChuThich.setPointSize(9);
    phongChuThich.setBold(false);
    butVe.setFont(phongChuThich);

    const int soDongToiDa = qMin(duLieuTron.soLuongMuc, 10);
    for (int i = 0; i < soDongToiDa; ++i) {
        if (yChuThich + 20 > height() - 10) {
            break;
        }
        const MucThongKeDanhMuc& muc = duLieuTron.danhSachMuc[i];
        butVe.setBrush(bangMau[i % soMau]);
        butVe.setPen(Qt::NoPen);
        butVe.drawRoundedRect(xChuThich, yChuThich + 2, 12, 12, 3, 3);

        butVe.setPen(mauChu);
        const QString ten = QString::fromUtf8(muc.tenDanhMuc);
        const QString dong = QStringLiteral("%1 (%2%)").arg(ten).arg(muc.phanTram, 0, 'f', 1);
        butVe.drawText(xChuThich + 18, yChuThich, qMax(80, width() - xChuThich - 26), 18, Qt::AlignVCenter | Qt::AlignLeft, dong);
        yChuThich += 22;
    }
}

void BieuDoVeTay::veBieuDoCot(QPainter& butVe) {
    const QColor mauChu = cheDoToi ? QColor(232, 238, 246) : QColor(35, 45, 58);
    const QColor mauChuPhu = cheDoToi ? QColor(168, 178, 194) : QColor(100, 115, 130);
    const QColor mauLuoi = cheDoToi ? QColor(62, 72, 92) : QColor(222, 228, 236);
    const QColor mauThu = QColor(46, 184, 114);
    const QColor mauChi = QColor(231, 96, 82);

    // Chu thich tren cung
    QFont phong = butVe.font();
    phong.setPointSize(9);
    phong.setBold(true);
    butVe.setFont(phong);
    butVe.setPen(mauChu);
    butVe.drawText(16, 8, width() - 180, 22, Qt::AlignVCenter | Qt::AlignLeft,
                   QStringLiteral("Biểu đồ Thu / Chi năm %1").arg(duLieuCot.nam > 0 ? duLieuCot.nam : 2026));

    phong.setBold(false);
    phong.setPointSize(8);
    butVe.setFont(phong);
    const int xChuthich = width() - 140;
    butVe.setBrush(mauThu);
    butVe.setPen(Qt::NoPen);
    butVe.drawRoundedRect(xChuthich, 13, 12, 12, 2, 2);
    butVe.setPen(mauChu);
    butVe.drawText(xChuthich + 16, 10, 45, 18, Qt::AlignVCenter, QStringLiteral("Thu"));

    butVe.setBrush(mauChi);
    butVe.setPen(Qt::NoPen);
    butVe.drawRoundedRect(xChuthich + 60, 13, 12, 12, 2, 2);
    butVe.setPen(mauChu);
    butVe.drawText(xChuthich + 76, 10, 45, 18, Qt::AlignVCenter, QStringLiteral("Chi"));

    const int leTrai = 58;
    const int lePhai = 16;
    const int leTren = 38;
    const int leDuoi = 32;
    const QRectF vungVe(leTrai, leTren, qMax(100, width() - leTrai - lePhai), qMax(80, height() - leTren - leDuoi));

    double giaTriLonNhat = 0.0;
    for (int i = 0; i < 12; ++i) {
        giaTriLonNhat = std::max(giaTriLonNhat, duLieuCot.danhSachThang[i].tongThu);
        giaTriLonNhat = std::max(giaTriLonNhat, duLieuCot.danhSachThang[i].tongChi);
    }

    // Ve duong luoi ngang
    const int soVach = 4;
    for (int i = 0; i <= soVach; ++i) {
        const double y = vungVe.bottom() - (vungVe.height() * i / soVach);
        butVe.setPen(QPen(mauLuoi, 1));
        butVe.drawLine(QPointF(vungVe.left(), y), QPointF(vungVe.right(), y));

        if (giaTriLonNhat > 0.0) {
            const double giaTriVach = quyDoiTienHienThi(giaTriLonNhat * i / soVach, caiDatHienTai);
            QString nhan;
            if (giaTriVach >= 1000000.0) {
                nhan = QStringLiteral("%1M").arg(giaTriVach / 1000000.0, 0, 'f', 1);
            } else if (giaTriVach >= 1000.0) {
                nhan = QStringLiteral("%1K").arg(giaTriVach / 1000.0, 0, 'f', 0);
            } else {
                nhan = QString::number(giaTriVach, 'f', 0);
            }
            butVe.setPen(mauChuPhu);
            butVe.drawText(4, qRound(y) - 9, leTrai - 10, 18, Qt::AlignRight | Qt::AlignVCenter, nhan);
        }
    }

    if (giaTriLonNhat <= 0.0) {
        butVe.setPen(mauChuPhu);
        phong.setPointSize(9);
        butVe.setFont(phong);
        butVe.drawText(vungVe, Qt::AlignCenter, QStringLiteral("Chưa có dữ liệu so sánh năm"));
        return;
    }

    const double rongNhom = vungVe.width() / 12.0;
    const double rongCot = std::max(4.0, (rongNhom - 10.0) / 2.0);
    for (int i = 0; i < 12; ++i) {
        const double xGoc = vungVe.left() + i * rongNhom + (rongNhom - rongCot * 2.0 - 2.0) / 2.0;

        const double caoThu = (duLieuCot.danhSachThang[i].tongThu / giaTriLonNhat) * vungVe.height();
        if (caoThu > 0.0) {
            butVe.setBrush(mauThu);
            butVe.setPen(Qt::NoPen);
            butVe.drawRoundedRect(QRectF(xGoc, vungVe.bottom() - caoThu, rongCot, caoThu), 2, 2);
        }

        const double caoChi = (duLieuCot.danhSachThang[i].tongChi / giaTriLonNhat) * vungVe.height();
        if (caoChi > 0.0) {
            butVe.setBrush(mauChi);
            butVe.setPen(Qt::NoPen);
            butVe.drawRoundedRect(QRectF(xGoc + rongCot + 2.0, vungVe.bottom() - caoChi, rongCot, caoChi), 2, 2);
        }

        butVe.setPen(mauChu);
        butVe.drawText(QRectF(vungVe.left() + i * rongNhom, vungVe.bottom() + 4, rongNhom, 20),
                       Qt::AlignCenter, QStringLiteral("T%1").arg(i + 1));
    }
}
