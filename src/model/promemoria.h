#ifndef PROMEMORIA_H
#define PROMEMORIA_H

#include <QString>
#include <QDate>
#include <QVector>

#include "attivita.h"

class Promemoria : public Attivita {
public:
    Promemoria(QString titolo, QString descrizione, QDate data, Categoria categoria,
               int notificaAnticipoMinuti = 0);

    int notificaAnticipoMinuti() const { return m_notificaAnticipo; }
    QVector<QDate> prossimeOccorrenze(QDate da, QDate a) const;
    void accetta(AttivitaVisitor& visitor) override { visitor.visita(*this); }
    void accetta(AttivitaVisitorConst& visitor) const override { visitor.visita(*this); }
private:
    int m_notificaAnticipo;
};
#endif