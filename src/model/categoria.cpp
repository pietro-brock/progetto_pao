#include "categoria.h"

Categoria::Categoria(QString nome, QColor colore)
    : m_nome(std::move(nome)), m_colore(colore)
{
}
const QString& Categoria::nome() const { return m_nome; }
void Categoria::setNome(QString nome) { m_nome = std::move(nome); }
QColor Categoria::colore() const { return m_colore; }
void Categoria::setColore(QColor colore) { m_colore = colore; }
bool Categoria::operator==(const Categoria& altra) const
{
    return m_nome == altra.m_nome && m_colore == altra.m_colore;
}
bool Categoria::operator!=(const Categoria& altra) const
{
    return !(*this == altra);
}