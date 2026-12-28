#include "CuaSoChinh.h"

#include <QCloseEvent>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QScrollArea>
#include <QScrollBar>
#include <QVBoxLayout>
#include <QWidget>
#include <cstring>

#include "KhungCaNhanCaiDat.h"
#include "KhungLichSuChiTieu.h"
#include "KhungSoSanhThang.h"
#include "KhungThongKeChiTieu.h"
#include "KhungTongQuan.h"
#include "TienIchHienThi.h"
#include "XuLyCaNhanCaiDat.h"

CuaSoChinh::CuaSoChinh(const QString& duongDanDuLieu, QWidget* cha)
    : QMainWindow(cha), thuMucDuLieu(duongDanDuLieu) {
    std::memset(&duLieu, 0, sizeof(duLieu));
    std::strcpy(duLieu.caiDat.donViTienTe, "VND");
    duLieu.caiDat.tyGiaUsd = 25000.0;
    duLieu.danhSachGiaoDich.maTiepTheo = 1;

    // Goi ham doc du lieu cua Thanh vien 5 (neu chua co tep thi tu khoi tao mac dinh)
    docToanBoDuLieu(duLieu, thuMucDuLieu.toUtf8().constData());

    setWindowTitle(QStringLiteral("Quản Lý Chi Tiêu Cá Nhân (C++ & Qt Widgets)"));
    resize(1180, 820);
    setMinimumSize(940, 620);

    dungGiaoDien();
    apDungBangMau(duLieu.caiDat.cheDoToi);
    lamMoiToanBo();
}

void CuaSoChinh::dungGiaoDien() {
    QWidget* vungTrungTam = new QWidget(this);
    QVBoxLayout* boCucGoc = new QVBoxLayout(vungTrungTam);
    boCucGoc->setContentsMargins(0, 0, 0, 0);
    boCucGoc->setSpacing(0);

    // Thanh tieu de co dinh o tren cung + nut cuon nhanh toi 5 khu vuc
    QFrame* thanhDauTrang = new QFrame(vungTrungTam);
    thanhDauTrang->setObjectName(QStringLiteral("thanhDauTrang"));
    thanhDauTrang->setFixedHeight(58);

    QHBoxLayout* boCucDau = new QHBoxLayout(thanhDauTrang);
    boCucDau->setContentsMargins(18, 8, 18, 8);
    boCucDau->setSpacing(8);

    QLabel* nhanTieuDeApp = new QLabel(QStringLiteral("QUẢN LÝ CHI TIÊU CÁ NHÂN"), thanhDauTrang);
    nhanTieuDeApp->setObjectName(QStringLiteral("nhanTieuDeApp"));

    nhanLoiChao = new QLabel(QStringLiteral("Xin chào!"), thanhDauTrang);
    nhanLoiChao->setObjectName(QStringLiteral("nhanLoiChao"));

    QPushButton* nutDenMot = new QPushButton(QStringLiteral("1. Tổng quan"), thanhDauTrang);
    QPushButton* nutDenHai = new QPushButton(QStringLiteral("2. Thống kê"), thanhDauTrang);
    QPushButton* nutDenBa = new QPushButton(QStringLiteral("3. Lịch sử"), thanhDauTrang);
    QPushButton* nutDenBon = new QPushButton(QStringLiteral("4. So sánh"), thanhDauTrang);
    QPushButton* nutDenNam = new QPushButton(QStringLiteral("5. Cá nhân"), thanhDauTrang);

    boCucDau->addWidget(nhanTieuDeApp);
    boCucDau->addSpacing(10);
    boCucDau->addWidget(nhanLoiChao);
    boCucDau->addStretch();
    boCucDau->addWidget(nutDenMot);
    boCucDau->addWidget(nutDenHai);
    boCucDau->addWidget(nutDenBa);
    boCucDau->addWidget(nutDenBon);
    boCucDau->addWidget(nutDenNam);

    boCucGoc->addWidget(thanhDauTrang);
    boCucGoc->addWidget(taoDuongKeNgang(vungTrungTam));

    // Vung cuon doc chua 5 khu vuc xep noi tiep nhau
    vungCuon = new QScrollArea(vungTrungTam);
    vungCuon->setWidgetResizable(true);
    vungCuon->setFrameShape(QFrame::NoFrame);

    QWidget* noiDungCuon = new QWidget(vungCuon);
    noiDungCuon->setObjectName(QStringLiteral("noiDungCuon"));
    QVBoxLayout* boCucCuon = new QVBoxLayout(noiDungCuon);
    boCucCuon->setContentsMargins(16, 16, 16, 24);
    boCucCuon->setSpacing(14);

    khungTongQuan = new KhungTongQuan(&duLieu, noiDungCuon);
    khungThongKe = new KhungThongKeChiTieu(&duLieu, noiDungCuon);
    khungLichSu = new KhungLichSuChiTieu(&duLieu, noiDungCuon);
    khungSoSanh = new KhungSoSanhThang(&duLieu, noiDungCuon);
    khungCaNhan = new KhungCaNhanCaiDat(&duLieu, thuMucDuLieu, noiDungCuon);

    boCucCuon->addWidget(khungTongQuan);
    boCucCuon->addWidget(taoDuongKeNgang(noiDungCuon));
    boCucCuon->addWidget(khungThongKe);
    boCucCuon->addWidget(taoDuongKeNgang(noiDungCuon));
    boCucCuon->addWidget(khungLichSu);
    boCucCuon->addWidget(taoDuongKeNgang(noiDungCuon));
    boCucCuon->addWidget(khungSoSanh);
    boCucCuon->addWidget(taoDuongKeNgang(noiDungCuon));
    boCucCuon->addWidget(khungCaNhan);
    boCucCuon->addStretch();

    vungCuon->setWidget(noiDungCuon);
    boCucGoc->addWidget(vungCuon);
    setCentralWidget(vungTrungTam);

    // Dieu huong cuon nhanh
    connect(nutDenMot, &QPushButton::clicked, this, [this]() { cuonToiKhung(khungTongQuan); });
    connect(nutDenHai, &QPushButton::clicked, this, [this]() { cuonToiKhung(khungThongKe); });
    connect(nutDenBa, &QPushButton::clicked, this, [this]() { cuonToiKhung(khungLichSu); });
    connect(nutDenBon, &QPushButton::clicked, this, [this]() { cuonToiKhung(khungSoSanh); });
    connect(nutDenNam, &QPushButton::clicked, this, [this]() { cuonToiKhung(khungCaNhan); });

    // Dong bo du lieu giua 5 khu vuc
    connect(khungLichSu, &KhungLichSuChiTieu::duLieuDaThayDoi, this, &CuaSoChinh::lamMoiToanBo);
    connect(khungCaNhan, &KhungCaNhanCaiDat::duLieuDaThayDoi, this, &CuaSoChinh::lamMoiToanBo);
    connect(khungCaNhan, &KhungCaNhanCaiDat::cheDoToiDaDoi, this, &CuaSoChinh::apDungBangMau);
}

void CuaSoChinh::apDungBangMau(int cheDoToi) {
    QString kieuDang;
    if (cheDoToi == 1) {
        kieuDang = QStringLiteral(R"(
            QMainWindow, QWidget#noiDungCuon { background-color: #161b24; color: #e8eef6; font-family: "Segoe UI"; font-size: 10pt; }
            QFrame#thanhDauTrang { background-color: #111620; }
            QLabel#nhanTieuDeApp { color: #8ec5ff; font-size: 12pt; font-weight: bold; }
            QLabel#nhanLoiChao { color: #b8c4d6; font-size: 9.5pt; }
            QLabel#tieuDeKhuVuc { color: #f0f4fa; font-size: 11.5pt; font-weight: bold; }
            QLabel#nhanTieuDeThe { color: #c4d0e0; font-size: 9pt; }
            QLabel#nhanGiaTriThe { color: #ffffff; font-size: 13pt; font-weight: bold; }
            QLabel#nhanCanhBao { color: #ffd166; font-weight: bold; }
            QFrame#duongKeNgang { background-color: #46536b; border: none; }

            QFrame#khungTongQuan { background-color: #1e2d40; border: 1px solid #355070; border-radius: 10px; }
            QFrame#khungThongKe  { background-color: #1d322a; border: 1px solid #32594a; border-radius: 10px; }
            QFrame#khungLichSu   { background-color: #352e1e; border: 1px solid #635432; border-radius: 10px; }
            QFrame#khungSoSanh   { background-color: #2c243c; border: 1px solid #524170; border-radius: 10px; }
            QFrame#khungCaNhan   { background-color: #36222c; border: 1px solid #663d50; border-radius: 10px; }

            QFrame#theTongThu  { background-color: #1f4037; border: 1px solid #2f6f58; border-radius: 8px; }
            QFrame#theTongChi  { background-color: #4a252a; border: 1px solid #7d3840; border-radius: 8px; }
            QFrame#theSoDu     { background-color: #213754; border: 1px solid #355b8a; border-radius: 8px; }
            QFrame#theLonNhat  { background-color: #423320; border: 1px solid #755830; border-radius: 8px; }

            QLabel { color: #e8eef6; }
            QGroupBox { color: #e8eef6; font-weight: bold; border: 1px solid #4c5973; border-radius: 8px; margin-top: 8px; padding-top: 10px; }
            QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 4px; }
            QLineEdit, QComboBox, QSpinBox, QDoubleSpinBox, QDateEdit {
                background-color: #242c3a; color: #f0f4fa; border: 1px solid #4d5c78; border-radius: 5px; padding: 4px 6px;
            }
            QPushButton {
                background-color: #2f4363; color: #f4f7fb; border: 1px solid #4a6691; border-radius: 5px; padding: 5px 12px; font-weight: 500;
            }
            QPushButton:hover { background-color: #3b547c; }
            QPushButton:disabled { background-color: #282f3c; color: #7e889b; }
            QTableWidget {
                background-color: #1e2430; alternate-background-color: #252d3b; color: #e8eef6;
                gridline-color: #3a4559; border: 1px solid #46536b; border-radius: 6px;
            }
            QHeaderView::section { background-color: #2b3446; color: #e8eef6; border: 1px solid #3e4a61; padding: 4px; font-weight: bold; }
            QProgressBar { background-color: #262e3d; color: #ffffff; border: 1px solid #4d5c78; border-radius: 5px; text-align: center; }
        )");
    } else {
        kieuDang = QStringLiteral(R"(
            QMainWindow, QWidget#noiDungCuon { background-color: #f4f6f9; color: #1f2937; font-family: "Segoe UI"; font-size: 10pt; }
            QFrame#thanhDauTrang { background-color: #1f3b5c; }
            QLabel#nhanTieuDeApp { color: #ffffff; font-size: 12pt; font-weight: bold; }
            QLabel#nhanLoiChao { color: #dbeafe; font-size: 9.5pt; }
            QLabel#tieuDeKhuVuc { color: #162436; font-size: 11.5pt; font-weight: bold; }
            QLabel#nhanTieuDeThe { color: #475569; font-size: 9pt; font-weight: 600; }
            QLabel#nhanGiaTriThe { color: #0f172a; font-size: 13pt; font-weight: bold; }
            QLabel#nhanCanhBao { color: #b91c1c; font-weight: bold; }
            QFrame#duongKeNgang { background-color: #cbd5e1; border: none; }

            QFrame#khungTongQuan { background-color: #e8f3ff; border: 1px solid #b6d6fa; border-radius: 10px; }
            QFrame#khungThongKe  { background-color: #e8f8ef; border: 1px solid #b5e2c8; border-radius: 10px; }
            QFrame#khungLichSu   { background-color: #fff8e6; border: 1px solid #f0d799; border-radius: 10px; }
            QFrame#khungSoSanh   { background-color: #f3ecff; border: 1px solid #d1bdf5; border-radius: 10px; }
            QFrame#khungCaNhan   { background-color: #fceef3; border: 1px solid #eabfd0; border-radius: 10px; }

            QFrame#theTongThu  { background-color: #dcfce7; border: 1px solid #86efac; border-radius: 8px; }
            QFrame#theTongChi  { background-color: #fee2e2; border: 1px solid #fca5a5; border-radius: 8px; }
            QFrame#theSoDu     { background-color: #dbeafe; border: 1px solid #93c5fd; border-radius: 8px; }
            QFrame#theLonNhat  { background-color: #fef3c7; border: 1px solid #fcd34d; border-radius: 8px; }

            QGroupBox { font-weight: bold; border: 1px solid #cbd5e1; border-radius: 8px; margin-top: 8px; padding-top: 10px; }
            QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 4px; }
            QLineEdit, QComboBox, QSpinBox, QDoubleSpinBox, QDateEdit {
                background-color: #ffffff; color: #1e293b; border: 1px solid #cbd5e1; border-radius: 5px; padding: 4px 6px;
            }
            QPushButton {
                background-color: #2563eb; color: #ffffff; border: none; border-radius: 5px; padding: 6px 12px; font-weight: 500;
            }
            QPushButton:hover { background-color: #1d4ed8; }
            QPushButton:disabled { background-color: #cbd5e1; color: #64748b; }
            QTableWidget {
                background-color: #ffffff; alternate-background-color: #f8fafc; color: #1e293b;
                gridline-color: #e2e8f0; border: 1px solid #cbd5e1; border-radius: 6px;
            }
            QHeaderView::section { background-color: #e2e8f0; color: #0f172a; border: 1px solid #cbd5e1; padding: 4px; font-weight: bold; }
            QProgressBar { background-color: #ffffff; color: #0f172a; border: 1px solid #cbd5e1; border-radius: 5px; text-align: center; }
        )");
    }

    setStyleSheet(kieuDang);
    khungThongKe->datCheDoToi(cheDoToi);
    khungSoSanh->datCheDoToi(cheDoToi);
}

void CuaSoChinh::lamMoiToanBo() {
    const QString ten = QString::fromUtf8(duLieu.caiDat.tenNguoiDung).trimmed();
    nhanLoiChao->setText(ten.isEmpty() ? QStringLiteral("Xin chào!") : QStringLiteral("Xin chào: %1").arg(ten));

    khungTongQuan->capNhatHienThi();
    khungThongKe->capNhatHienThi();
    khungLichSu->capNhatHienThi();
    khungSoSanh->capNhatHienThi();
    khungCaNhan->capNhatHienThi();
}

void CuaSoChinh::cuonToiKhung(QWidget* khung) {
    if (vungCuon == nullptr || khung == nullptr) {
        return;
    }
    const int viTriY = qMax(0, khung->y() - 12);
    vungCuon->verticalScrollBar()->setValue(viTriY);
}

void CuaSoChinh::closeEvent(QCloseEvent* suKien) {
    luuToanBoDuLieu(duLieu, thuMucDuLieu.toUtf8().constData());
    QMainWindow::closeEvent(suKien);
}
