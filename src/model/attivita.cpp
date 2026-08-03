#include "attivita.h"

Attivita::Attivita(QString titolo, QString descrizione, QDate data, Categoria categoria)
    : m_id(QUuid::createUuid())
    , m_titolo(std::move(titolo))
    , m_descrizione(std::move(descrizione))
    , m_data(data)
    , m_categoria(std::move(categoria))
{
}