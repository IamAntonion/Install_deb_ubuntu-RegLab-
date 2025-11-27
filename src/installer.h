#ifndef INSTALLER_H
#define INSTALLER_H

#include <QObject>
#include <QProcess>

class installer : public QObject
{
    Q_OBJECT
public:
    explicit installer(QObject *parent = nullptr);

    void install(const QString deb_path);
    static QString extract(const QString &res_path);

signals:
    void install_started();
    void install_finished(int err_code, QProcess::ExitStatus exitStatus, const QString &data, const QString &err);

private:
    QScopedPointer<QProcess> process;
    // QProcess* process;
};

#endif // INSTALLER_H
