#include "calendar_widget.h"

#include <QPainter>
#include <QMouseEvent>

namespace {
constexpr int RIGHE_GRIGLIA = 6;
constexpr int COLONNE_GRIGLIA = 7;
constexpr int ALTEZZA_INTESTAZIONE = 30;
}

CalendarWidget::CalendarWidget(QWidget* parent)
    : QWidget(parent)
    , meseCorrente(QDate::currentDate().year(), QDate::currentDate().month(), 1)
{
    setMinimumSize(700, 500);
}

void CalendarWidget::impostaMeseVisualizzato(const QDate& primoGiornoDelMese)
{
    meseCorrente = QDate(primoGiornoDelMese.year(), primoGiornoDelMese.month(), 1);
    update();
    emit meseCambiato(meseCorrente);
}

QDate CalendarWidget::meseVisualizzato() const { return meseCorrente; }

void CalendarWidget::setIndicatori(const QMap<QDate, QVector<QColor>>& indicatoriPerGiorno)
{
    indicatori = indicatoriPerGiorno;
    update();
}

void CalendarWidget::vaiAlMesePrecedente() { impostaMeseVisualizzato(meseCorrente.addMonths(-1)); }
void CalendarWidget::vaiAlMeseSuccessivo() { impostaMeseVisualizzato(meseCorrente.addMonths(1)); }

QRect CalendarWidget::rettangoloCella(const QDate& giorno) const
{
    int primoGiornoSettimana = meseCorrente.dayOfWeek(); // 1=Lun .. 7=Dom
    int offsetGiorni = (giorno.day() - 1) + (primoGiornoSettimana - 1);
    int riga = offsetGiorni / COLONNE_GRIGLIA;
    int colonna = offsetGiorni % COLONNE_GRIGLIA;

    int larghezzaCella = width() / COLONNE_GRIGLIA;
    int altezzaCella = (height() - ALTEZZA_INTESTAZIONE) / RIGHE_GRIGLIA;

    return QRect(colonna * larghezzaCella,
                 ALTEZZA_INTESTAZIONE + riga * altezzaCella,
                 larghezzaCella, altezzaCella);
}

void CalendarWidget::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    static const QStringList nomiGiorni = {"Lun", "Mar", "Mer", "Gio", "Ven", "Sab", "Dom"};
    int larghezzaCella = width() / COLONNE_GRIGLIA;
    painter.setPen(QColor("#888888"));
    for (int i = 0; i < COLONNE_GRIGLIA; ++i) {
        QRect rettangolo(i * larghezzaCella, 0, larghezzaCella, ALTEZZA_INTESTAZIONE);
        painter.drawText(rettangolo, Qt::AlignCenter, nomiGiorni[i]);
    }

    int giorniNelMese = meseCorrente.daysInMonth();
    for (int giorno = 1; giorno <= giorniNelMese; ++giorno) {
        QDate data(meseCorrente.year(), meseCorrente.month(), giorno);
        QRect rettangolo = rettangoloCella(data).adjusted(2, 2, -2, -2);

        painter.setPen(QColor("#dddddd"));
        painter.setBrush(Qt::NoBrush);
        painter.drawRoundedRect(rettangolo, 4, 4);

        painter.setPen(QColor("#333333"));
        painter.drawText(rettangolo.adjusted(6, 4, -4, -4),
                          Qt::AlignTop | Qt::AlignLeft, QString::number(giorno));
        if (indicatori.contains(data)) {
            int raggio = 4;
            int x = rettangolo.left() + 8;
            int y = rettangolo.bottom() - 12;
            painter.setPen(Qt::NoPen);
            for (const QColor& colore : indicatori.value(data)) {
                painter.setBrush(colore);
                painter.drawEllipse(QPoint(x, y), raggio, raggio);
                x += raggio * 2 + 4;
            }
        }
    }
}

void CalendarWidget::mousePressEvent(QMouseEvent* evento)
{
    int giorniNelMese = meseCorrente.daysInMonth();
    for (int giorno = 1; giorno <= giorniNelMese; ++giorno) {
        QDate data(meseCorrente.year(), meseCorrente.month(), giorno);
        if (rettangoloCella(data).contains(evento->pos())) {
            emit giornoCliccato(data);
            return;
        }
    }
}

void CalendarWidget::resizeEvent(QResizeEvent*) { update(); }