#ifndef AGGIORNA_DA_FORM_VISITOR_H
#define AGGIORNA_DA_FORM_VISITOR_H

#include "attivita.h"
#include "attivita_visitor.h"
#include "form_widgets.h"

class AggiornaDaFormVisitor : public AttivitaVisitor {
public:
    explicit AggiornaDaFormVisitor(const FormWidgets& campi) : m_campi(campi) {}

    void visita(Evento& e) override;
    void visita(Scadenza& s) override;
    void visita(Promemoria& p) override;

private:
    void aggiornaComuni(Attivita& a, const CampiComuni& c);
    FormWidgets m_campi;
};

#endif