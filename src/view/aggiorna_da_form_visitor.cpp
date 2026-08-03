#include "aggiorna_da_form_visitor.h"
#include "evento.h"
#include "scadenza.h"
#include "promemoria.h"

#include <QColor>
#include <QDateEdit>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QTimeEdit>
#include <QVariant>

void AggiornaDaFormVisitor::aggiornaComuni(Attivita& a, const CampiComuni& c) {
    a.setTitolo(c.titolo->text());
    a.setDescrizione(c.descrizione->toPlainText());
    a.setData(c.data->date());
    a.setCategoria(Categoria(c.categoriaNome->currentText(), qvariant_cast<QColor>(c.categoriaColore->currentData())));
}

void AggiornaDaFormVisitor::visita(Evento& e) {
    if (auto* w = dynamic_cast<EventoFormWidgets*>(m_campi.get())) {
        aggiornaComuni(e, w->comuni);
        e.setOraInizio(w->oraInizio->time());
        e.setLuogo(w->luogo->text());
        e.setEntrataLibera(w->entrataLibera->isChecked());
    }
}

void AggiornaDaFormVisitor::visita(Scadenza& s) {
    if (auto* w = dynamic_cast<ScadenzaFormWidgets*>(m_campi.get())) {
        aggiornaComuni(s, w->comuni);
        s.setPriorita(static_cast<Priorita>(w->priorita->currentIndex()));
        s.setCompletata(w->completata->isChecked());
        if (w->comuni.assegnatario)
            s.setAssegnatario(w->comuni.assegnatario->text());
    }
}

void AggiornaDaFormVisitor::visita(Promemoria& p) {
    if (auto* w = dynamic_cast<PromemoriaFormWidgets*>(m_campi.get())) {
        aggiornaComuni(p, w->comuni);
    }
}