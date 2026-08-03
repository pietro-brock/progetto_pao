#include "promemoria.h"
#include <utility>

Promemoria::Promemoria(QString titolo, QString descrizione, QDate data, Categoria categoria,
                        int notificaAnticipoMinuti)
    : Attivita(std::move(titolo), std::move(descrizione), data, std::move(categoria))
    , m_notificaAnticipo(notificaAnticipoMinuti)
{
}

QVector<QDate> Promemoria::prossimeOccorrenze(QDate da, QDate a) const
{
    QVector<QDate> risultato;
    if (m_data >= da && m_data <= a)
        risultato.append(m_data);
    return risultato;
}