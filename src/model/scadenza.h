#ifndef SCADENZA_H
#define SCADENZA_H

#include <QString>
#include <QDate>

#include "attivita.h"

enum class Priorita { Bassa, Media, Alta };

class Scadenza : public Attivita {
public:
    Scadenza(QString titolo, QString descrizione, QDate data, Categoria categoria,
              Priorita priorita, QString assegnatario = QString());
    Priorita priorita() const { return m_priorita; }
    void setPriorita(Priorita p) { m_priorita = p; }
    bool completata() const { return m_completata; }
    void setCompletata(bool c) { m_completata = c; }
    const QString& assegnatario() const { return m_assegnatario; }
    void setAssegnatario(const QString& a) { m_assegnatario = a; }
    int giorniRimanenti() const;
    void accetta(AttivitaVisitor& visitor) override { visitor.visita(*this); }
    void accetta(AttivitaVisitorConst& visitor) const override { visitor.visita(*this); }
private:
    Priorita m_priorita;
    bool m_completata = false;
    QString m_assegnatario;
};
#endif