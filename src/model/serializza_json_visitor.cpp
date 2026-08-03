#include "serializza_json_visitor.h"
#include "attivita.h"
#include "evento.h"
#include "scadenza.h"
#include "promemoria.h"

#include <typeinfo>

QJsonObject SerializzaJsonVisitor::campiComuni(const Attivita& a, const QString& tipoClasse) const
{
    QJsonObject obj;
    obj["tipo"] = tipoClasse;
    obj["id"] = a.id().toString();
    obj["titolo"] = a.titolo();
    obj["descrizione"] = a.descrizione();
    obj["data"] = a.data().toString(Qt::ISODate);
    obj["categoriaNome"] = a.categoria().nome();
    obj["categoriaColore"] = a.categoria().colore().name();
    return obj;
}

void SerializzaJsonVisitor::visita(const Evento& e)
{
    QJsonObject obj = campiComuni(e, QString::fromLatin1(typeid(e).name()));
    obj["oraInizio"] = e.oraInizio().toString("HH:mm");
    obj["luogo"] = e.luogo();
    obj["entrataLibera"] = e.entrataLibera();
    m_json = obj;
}

void SerializzaJsonVisitor::visita(const Scadenza& s)
{
    QJsonObject obj = campiComuni(s, QString::fromLatin1(typeid(s).name()));
    obj["priorita"] = static_cast<int>(s.priorita());
    obj["completata"] = s.completata();
    obj["assegnatario"] = s.assegnatario();
    m_json = obj;
}

void SerializzaJsonVisitor::visita(const Promemoria& p)
{
    QJsonObject obj = campiComuni(p, QString::fromLatin1(typeid(p).name()));
    obj["notificaAnticipoMinuti"] = p.notificaAnticipoMinuti();
    m_json = obj;
}