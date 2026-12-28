#pragma once

#include <QByteArray>
#include <QFrame>
#include <QLocale>
#include <QString>
#include <QWidget>
#include <cstring>

#include "DuLieuChung.h"
#include "XuLyCaNhanCaiDat.h"

inline void saoChepQStringSangChar(const QString& nguon, char dich[], int kichThuoc) {
    if (dich == nullptr || kichThuoc <= 0) {
        return;
    }
    const QByteArray mangByte = nguon.trimmed().toUtf8();
    const int soByte = qMin(static_cast<int>(mangByte.size()), kichThuoc - 1);
    if (soByte > 0) {
        std::memcpy(dich, mangByte.constData(), static_cast<size_t>(soByte));
    }
    dich[soByte] = '\0';
}

inline QString layDonViHienThi(const CaiDatCaNhan& caiDat) {
    const QString donVi = QString::fromUtf8(caiDat.donViTienTe).trimmed();
    return donVi.isEmpty() ? QStringLiteral("VND") : donVi;
}

inline QString dinhDangTienTe(double soTienVnd, const CaiDatCaNhan& caiDat) {
    const double giaTri = quyDoiTienHienThi(soTienVnd, caiDat);
    const QString donVi = layDonViHienThi(caiDat);
    const QLocale dinhDang(QLocale::English, QLocale::UnitedStates);
    if (donVi.compare(QStringLiteral("USD"), Qt::CaseInsensitive) == 0) {
        return QStringLiteral("%1 USD").arg(dinhDang.toString(giaTri, 'f', 2));
    }
    return QStringLiteral("%1 %2").arg(dinhDang.toString(giaTri, 'f', 0), donVi);
}

inline QFrame* taoDuongKeNgang(QWidget* cha) {
    QFrame* duongKe = new QFrame(cha);
    duongKe->setObjectName(QStringLiteral("duongKeNgang"));
    duongKe->setFrameShape(QFrame::HLine);
    duongKe->setFrameShadow(QFrame::Plain);
    duongKe->setFixedHeight(2);
    return duongKe;
}
