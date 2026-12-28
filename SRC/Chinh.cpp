#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QString>

#include "CuaSoChinh.h"

int main(int argc, char* argv[]) {
    QApplication ungDung(argc, argv);

    const QString thuMucDuLieu = QCoreApplication::applicationDirPath() + QStringLiteral("/DuLieu");
    QDir().mkpath(thuMucDuLieu);

    CuaSoChinh cuaSo(thuMucDuLieu);
    cuaSo.show();

    return ungDung.exec();
}
