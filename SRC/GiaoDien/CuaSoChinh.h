#pragma once

#include <QMainWindow>
#include <QString>

#include "DuLieuChung.h"

class KhungCaNhanCaiDat;
class KhungLichSuChiTieu;
class KhungSoSanhThang;
class KhungThongKeChiTieu;
class KhungTongQuan;
class QCloseEvent;
class QLabel;
class QScrollArea;
class QWidget;

class CuaSoChinh : public QMainWindow {
    Q_OBJECT

public:
    explicit CuaSoChinh(const QString& duongDanDuLieu, QWidget* cha = nullptr);

protected:
    void closeEvent(QCloseEvent* suKien) override;

private:
    void dungGiaoDien();
    void apDungBangMau(int cheDoToi);
    void lamMoiToanBo();
    void cuonToiKhung(QWidget* khung);

    DuLieuUngDung duLieu;
    QString thuMucDuLieu;

    QLabel* nhanLoiChao;
    QScrollArea* vungCuon;
    KhungTongQuan* khungTongQuan;
    KhungThongKeChiTieu* khungThongKe;
    KhungLichSuChiTieu* khungLichSu;
    KhungSoSanhThang* khungSoSanh;
    KhungCaNhanCaiDat* khungCaNhan;
};
