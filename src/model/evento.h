#ifndef EVENTO_H
#define EVENTO_H

#include <QString>
#include <QDate>
#include <QTime>
#include <utility>

#include "attivita.h"

class Evento : public Attivita {
public:
    Evento(QString titolo, QString descrizione, QDate data, Categoria categoria,
           QTime oraInizio, QString luogo, bool entrataLibera = true);
    QTime oraInizio() const { return m_oraInizio; }
    void setOraInizio(QTime t) { m_oraInizio = t; }
    const QString& luogo() const { return m_luogo; }
    void setLuogo(QString l) { m_luogo = std::move(l); }
    bool entrataLibera() const { return m_entrataLibera; }
    void setEntrataLibera(bool v) { m_entrataLibera = v; }
    void accetta(AttivitaVisitor& visitor) override { visitor.visita(*this); }
    void accetta(AttivitaVisitorConst& visitor) const override { visitor.visita(*this); }

private:
    QTime m_oraInizio;
    QString m_luogo;
    bool m_entrataLibera;
};
#endif