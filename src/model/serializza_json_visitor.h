#ifndef SERIALIZZA_JSON_VISITOR_H
#define SERIALIZZA_JSON_VISITOR_H

#include <QJsonObject>
#include "attivita_visitor.h"

class Attivita;
class Evento;
class Scadenza;
class Promemoria;

/**
 * @brief Visitor const che serializza un'attivita in QJsonObject.
 *
 * Vive nel model perche usa solo QtCore/QJson
 * Il campo "tipo" scritto nel JSON serve unicamente da tag per la
 * ricostruzione dell'oggetto in fase di caricamento (creaAttivitaDaJson in agenda_model.cpp)
 */
class SerializzaJsonVisitor : public AttivitaVisitorConst {
public:
    void visita(const Evento& e) override;
    void visita(const Scadenza& s) override;
    void visita(const Promemoria& p) override;

    QJsonObject risultato() const { return m_json; }

private:
    QJsonObject campiComuni(const Attivita& a, const QString& tipoClasse) const;
    QJsonObject m_json;
};

#endif