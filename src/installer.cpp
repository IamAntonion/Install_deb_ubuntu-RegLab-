#include "installer.h"

#include <QFile>
#include <QDir>
#include <QFileInfo>
#include <QDebug>
#include <QResource>

installer::installer(QObject *parent)
    : QObject{parent}
{
    process.reset(new QProcess(this));
    connect(process.data(),
            static_cast<void(QProcess::*)(int, QProcess::ExitStatus)>(&QProcess::finished),
            this,
            [this](int exitCode, QProcess::ExitStatus exitStatus)
            {
                emit install_finished(
                    exitCode,
                    exitStatus,
                    QString::fromUtf8(process->readAllStandardOutput()),
                    QString::fromUtf8(process->readAllStandardError())
                    );
            });
}

QString installer::extract(const QString &res_path)
{
    QResource r(res_path);

    QFile file(res_path);
    if (!file.open(QIODevice::ReadOnly))
    {
        throw std::invalid_argument("Failed to open resource");
    }

    QString name = QFileInfo(res_path).fileName();
    QString out_path = QDir::temp().filePath(name);

    QFile out(out_path);
    if (!out.open(QIODevice::WriteOnly))
    {
        throw std::invalid_argument("Failed to write");
    }

    out.write(file.readAll());
    out.close();
    file.close();

    return out_path;
}

void installer::install(const QString deb_path)
{
    emit install_started();

    QStringList args;
    args << "dpkg" << "-i" << deb_path;

    process->start("pkexec", args);
}
