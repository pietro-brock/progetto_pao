#include "scadenza.h"
#include <QDate>
#include <utility>

Scadenza::Scadenza(QString titolo, QString descrizione, QDate data, Categoria categoria,
                     Priorita priorita, QString assegnatario)
    : Attivita(std::move(titolo), std::move(descrizione), data, std::move(categoria))
    , m_priorita(priorita)
    , m_assegnatario(std::move(assegnatario))
{
}

int Scadenza::giorniRimanenti() const
{
    return QDate::currentDate().daysTo(m_data);
}