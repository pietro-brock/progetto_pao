#include "evento.h"

Evento::Evento(QString titolo, QString descrizione, QDate data, Categoria categoria,
               QTime oraInizio, QString luogo, bool entrataLibera)
    : Attivita(std::move(titolo), std::move(descrizione), data, std::move(categoria))
    , m_oraInizio(oraInizio)
    , m_luogo(std::move(luogo))
    , m_entrataLibera(entrataLibera)
{
}