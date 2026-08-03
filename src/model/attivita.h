#ifndef ATTIVITA_H
#define ATTIVITA_H

#include <QString>
#include <QDate>
#include <QUuid>

#include "categoria.h"
#include "attivita_visitor.h"

class Attivita {
public:
    Attivita(QString titolo, QString descrizione, QDate data, Categoria categoria);
    virtual ~Attivita() = default;

    const QString& titolo() const { return m_titolo; }
    void setTitolo(QString t) { m_titolo = std::move(t); }
    const QString& descrizione() const { return m_descrizione; }
    void setDescrizione(QString d) { m_descrizione = std::move(d); }
    QDate data() const { return m_data; }
    void setData(QDate d) { m_data = d; }
    const Categoria& categoria() const { return m_categoria; }
    void setCategoria(Categoria c) { m_categoria = std::move(c); }
    QUuid id() const { return m_id; }
    // Punto d'ingresso del Visitor: metodo polimorfico
    virtual void accetta(AttivitaVisitor& visitor) = 0;
    virtual void accetta(AttivitaVisitorConst& visitor) const = 0;

protected:
    QUuid m_id;
    QString m_titolo;
    QString m_descrizione;
    QDate m_data;
    Categoria m_categoria;
};

#endif