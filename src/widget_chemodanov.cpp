#include "widget_chemodanov.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>

widget_chemodanov::widget_chemodanov(QWidget *parent)
    : QMainWindow(parent)
{
    QWidget *wg_title = new QWidget(this);
    wg_title->setMinimumSize(400, 250);
    setCentralWidget(wg_title);

    QVBoxLayout *layout = new QVBoxLayout(wg_title);

    frame = new QFrame(this);
    layout->addWidget(frame);

    QVBoxLayout *frm_layout = new QVBoxLayout(frame);

    label = new QLabel("Чемоданов Антон Вадимович", frame);
    label->setAlignment(Qt::AlignCenter);
    frm_layout->addWidget(label);

    cb = new QComboBox(this);
    cb->hide();
    cb->addItem("wine-stable_2.0.2~zesty_amd64");
    cb->addItem("anydesk_6.3.2-1_amd64");

    QHBoxLayout *bt_layout = new QHBoxLayout();

    bt_back = new QPushButton("Назад", this);
    bt_back->hide();
    bt_layout->addWidget(bt_back);

    connect(
        bt_back,
        &QPushButton::clicked,
        this,
        &widget_chemodanov::on_bt_back_clicked
        );

    bt_layout->addSpacerItem(new QSpacerItem(
        20,
        20,
        QSizePolicy::Expanding,
        QSizePolicy::Minimum
        ));

    bt_next = new QPushButton("Далее", this);
    bt_layout->addWidget(bt_next);

    connect(
        bt_next,
        &QPushButton::clicked,
        this,
        &widget_chemodanov::on_bt_next_clicked
        );

    layout->addLayout(bt_layout);

    inst.reset(new installer);
    connect(inst.data(),
            &installer::install_started,
            this,
            &widget_chemodanov::on_installer_started
            );
    connect(inst.data(),
            &installer::install_finished,
            this,
            &widget_chemodanov::on_installer_finished
            );
}

widget_chemodanov::~widget_chemodanov() {}

void widget_chemodanov::on_bt_next_clicked()
{
    try
    {
        if (!label->isHidden())
        {
            bt_next->setText("Установить");
            bt_back->show();
            label->hide();
            cb->show();

            return;
        }

        QString str_cb = cb->currentText();
        QMessageBox::information(this, "Установка", "Устанавливаем компонент " + str_cb);

        QString res_deb_path = QString(":/%1.deb").arg(str_cb);
        QString deb_path = installer::extract(res_deb_path);

        if (deb_path.isEmpty())
        {
            QMessageBox::critical(
                this,
                "Ошибка",
                QString("Не удалось открыть файл %1.deb").arg(str_cb)
                );
            return;
        }

        inst->install(deb_path);
    }
    catch (const std::invalid_argument &err)
    {
        QMessageBox::critical(
            this,
            "Ошибка",
            err.what()
            );
    }
    catch (...)
    {
        QMessageBox::critical(
            this,
            "Ошибка",
            "Неизвестная ошибка"
            );
    }
}

void widget_chemodanov::on_bt_back_clicked()
{
    if (!label->isHidden()) return;

    bt_next->setText("Далее");
    bt_back->hide();
    cb->hide();
    label->show();
}

void widget_chemodanov::on_installer_started()
{
    QMessageBox::information(
        this,
        "Установка",
        "Начало установки"
        );
}


void widget_chemodanov::on_installer_finished(int err_code, QProcess::ExitStatus exitStatus, const QString &data, const QString &err)
{
    QMessageBox::information(
        this,
        exitStatus == QProcess::ExitStatus::NormalExit ? "Завершен" : "Аварийно остановлен",
        QString("Код:\n%1 \n Вывод:\n%2 \n Ошибка:\n%3").arg(QString::number(err_code)).arg(data).arg(err)
        );
}
