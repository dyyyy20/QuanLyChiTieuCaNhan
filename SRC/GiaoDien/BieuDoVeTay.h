#pragma once

#include <QWidget>

#include "DuLieuChung.h"

class BieuDoVeTay : public QWidget {
    Q_OBJECT

public:
    enum KieuBieuDo {
        BieuDoTron = 0,
        BieuDoCotNam = 1
    };

    explicit BieuDoVeTay(KieuBieuDo kieu, QWidget* cha = nullptr);

    void capNhatDuLieuTron(const KetQuaThongKe& ketQua, const CaiDatCaNhan& caiDat);
    void capNhatDuLieuCot(const BangSoSanhNam& bang, const CaiDatCaNhan& caiDat);
    void datCheDoToi(int cheDo);

protected:
    void paintEvent(QPaintEvent* suKien) override;

private:
    void veBieuDoTron(QPainter& butVe);
    void veBieuDoCot(QPainter& butVe);

    KieuBieuDo kieuBieuDo;
    KetQuaThongKe duLieuTron;
    BangSoSanhNam duLieuCot;
    CaiDatCaNhan caiDatHienTai;
    int cheDoToi;
};
