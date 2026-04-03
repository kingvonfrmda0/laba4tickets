#include "TicketWindow.h"
#include "Ticket.h"

TicketWindow::TicketWindow(QWidget *parent):
    QWidget(parent)
{
    setWindowTitle("Билет - Вариант 3");
    resize(380, 420);

    fromEdit = new QLineEdit();
    toEdit = new QLineEdit();
    dateTimeEdit = new QLineEdit();
    seatEdit = new QLineEdit();

    fromEdit->setPlaceholderText("Москва");
    toEdit->setPlaceholderText("Minsk");
    dateTimeEdit->setPlaceholderText("11.11.2026/12:00");
    seatEdit->setPlaceholderText("12F");

    baggageYesBtn = new QRadioButton("Да");
    baggageNoBtn = new QRadioButton("Нет");
    baggageYesBtn->setChecked(true);

    QHBoxLayout *baggageLayout = new QHBoxLayout();
    baggageLayout->addWidget(baggageYesBtn);
    baggageLayout->addWidget(baggageNoBtn);
    baggageLayout->addStretch();

    foodCheck = new QCheckBox("Питание");
    taxiCheck = new QCheckBox("Такси");
    vipCheck  = new QCheckBox("VIP зал");

    QPushButton *resetButton = new QPushButton("Сброс");
    QPushButton *saveButton  = new QPushButton("Сохранить");
    resetButton->setStyleSheet("background-color: #e74c3c; color: white; font-weight: bold;");
    saveButton->setStyleSheet("background-color: #2ecc71; color: white; font-weight: bold;");

    QHBoxLayout *buttonsLayout = new QHBoxLayout();
    buttonsLayout->addWidget(resetButton);
    buttonsLayout->addWidget(saveButton);

    QGridLayout *mainLayout = new QGridLayout();
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(10);

    mainLayout->addWidget(new QLabel("Откуда"), 0, 0);
    mainLayout->addWidget(fromEdit, 0, 1);
    mainLayout->addWidget(new QLabel("Куда"), 1, 0);
    mainLayout->addWidget(toEdit, 1, 1);
    mainLayout->addWidget(new QLabel("Дата и время"), 2, 0);
    mainLayout->addWidget(dateTimeEdit, 2, 1);
    mainLayout->addWidget(new QLabel("Место"), 3, 0);
    mainLayout->addWidget(seatEdit, 3, 1);
    mainLayout->addWidget(new QLabel("Доп. багаж"), 4, 0);
    mainLayout->addLayout(baggageLayout, 4, 1);
    mainLayout->addWidget(new QLabel("Услуги"), 5, 0, Qt::AlignTop);
    mainLayout->addWidget(foodCheck, 5, 1);
    mainLayout->addWidget(taxiCheck, 6, 1);
    mainLayout->addWidget(vipCheck, 7, 1);
    mainLayout->addLayout(buttonsLayout, 9, 0, 1, 2);

    setLayout(mainLayout);

    connect(resetButton, &QPushButton::clicked, this, &TicketWindow::resetForm);
    connect(saveButton,  &QPushButton::clicked, this, &TicketWindow::saveTicket);
}

QString TicketWindow::validateFields() {
    QRegularExpression cityRx("^([A-ZА-ЯЁ][a-zа-яё]+)([-\\s][A-ZА-ЯЁ][a-zа-яё]+)*$");
    if (!cityRx.match(fromEdit->text()).hasMatch()) return "Ошибка в поле 'Откуда'";
    if (!cityRx.match(toEdit->text()).hasMatch()) return "Ошибка в поле 'Куда'";

    QRegularExpression dtRx("^(0[1-9]|[12][0-9]|3[01])\\.(0[1-9]|1[012])\\.[0-9]{4}/([01][0-9]|2[0-3]):([0-5][0-9])$");
    if (!dtRx.match(dateTimeEdit->text()).hasMatch()) return "Ошибка в поле 'Дата и время'";

    QRegularExpression seatRx("^([1-5][A-D]|([6-9]|[12][0-9]|30)[A-F])$");
    if (!seatRx.match(seatEdit->text()).hasMatch()) return "Ошибка в поле 'Место'";

    return "";
}

void TicketWindow::resetForm() {
    fromEdit->clear(); toEdit->clear(); dateTimeEdit->clear(); seatEdit->clear();
    baggageYesBtn->setChecked(true); foodCheck->setChecked(false);
    taxiCheck->setChecked(false); vipCheck->setChecked(false);
}

void TicketWindow::saveTicket() {
    QString error = validateFields();
    if (!error.isEmpty()) { QMessageBox::warning(this, "Ошибка", error); return; }

    Ticket t(fromEdit->text(), toEdit->text(), dateTimeEdit->text(), seatEdit->text(),
             baggageYesBtn->isChecked(), foodCheck->isChecked(), taxiCheck->isChecked(), vipCheck->isChecked());
    t.saveToFile();
    QMessageBox::information(this, "Успех", "Сохранено в result.txt");
    resetForm();
}