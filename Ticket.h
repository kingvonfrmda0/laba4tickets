#ifndef TICKET_H
#define TICKET_H

#include <QString>
#include <QFile>
#include <QTextStream>
#include <QDir>

struct Ticket {
    QString fromCity;
    QString toCity;
    QString dateTime;
    QString seat;
    bool hasExtraBaggage;
    bool hasFood;
    bool hasTaxi;
    bool hasVip;

    Ticket(QString from, QString to, QString dt, QString st, bool baggage, bool food, bool taxi, bool vip):
        fromCity(from), toCity(to), dateTime(dt), seat(st), hasExtraBaggage(baggage), hasFood(food), hasTaxi(taxi), hasVip(vip) {}

    void saveToFile() {
        QFile file(QDir::homePath() + "/Desktop/result.txt");
        if (file.open(QIODevice::Append | QIODevice::Text)) {
            QTextStream out(&file);
            out.setEncoding(QStringConverter::Utf8);
            out << "Билет:\n";
            out << "Откуда: "       << fromCity << "\n";
            out << "Куда: "         << toCity << "\n";
            out << "Дата и время: " << dateTime << "\n";
            out << "Место: "        << seat << "\n";
            out << "Доп. багаж: "   << (hasExtraBaggage ? "Да" : "Нет") << "\n";
            out << "Услуги: ";
            if (!hasFood && !hasTaxi && !hasVip) {
                out << "нет";
            } else {
                if (hasFood) out << "Питание ";
                if (hasTaxi) out << "Такси ";
                if (hasVip)  out << "VIP зал";
            }
            out << "\n------------------------\n";
            file.close();
        }
    }
};

#endif