#ifndef FORM_MODIFICA_VISITOR_H
#define FORM_MODIFICA_VISITOR_H

#include <QWidget>
#include <QFormLayout>

#include "attivita.h"
#include "attivita_visitor.h"
#include "form_widgets.h"

class FormModificaVisitor : public AttivitaVisitor {
public:
    explicit FormModificaVisitor(QWidget* parent = nullptr) : m_parent(parent) {}

    void visita(Evento& e) override;
    void visita(Scadenza& s) override;
    void visita(Promemoria& p) override;

    QWidget* risultato() const { return m_widget; }
    const FormWidgets& campi() const { return m_campi; } // valido solo dopo accetta()

private:
    CampiComuni aggiungiCampiComuni(QFormLayout* layout, const Attivita& a);
    QWidget* m_parent;
    QWidget* m_widget = nullptr;
    FormWidgets m_campi;
};

#endif