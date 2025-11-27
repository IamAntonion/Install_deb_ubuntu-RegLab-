#ifndef WIDGET_CHEMODANOV_H
#define WIDGET_CHEMODANOV_H

#include <QMainWindow>
#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>

#include "installer.h"

class widget_chemodanov : public QMainWindow
{
    Q_OBJECT

public:
    widget_chemodanov(QWidget *parent = nullptr);
    ~widget_chemodanov();

private slots:
    void on_bt_next_clicked();
    void on_bt_back_clicked();
    void on_installer_started();
    void on_installer_finished(int err_code, QProcess::ExitStatus exitStatus, const QString &data, const QString &err);

private:
    QFrame *frame;
    QLabel *label;
    QPushButton *bt_next;
    QPushButton *bt_back;
    QComboBox *cb;

    QScopedPointer<installer> inst;
};
#endif // WIDGET_CHEMODANOV_H
