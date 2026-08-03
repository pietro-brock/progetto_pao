#ifndef VISTA_DETTAGLIO_VISITOR_H
#define VISTA_DETTAGLIO_VISITOR_H

#include <functional>
#include <QWidget>
#include <QVBoxLayout>

#include "attivita.h"
#include "attivita_visitor.h"

class VistaDettaglioVisitor : public AttivitaVisitorConst {
public:
    explicit VistaDettaglioVisitor(QWidget* parent = nullptr,
                                   std::function<void()> onChiudi = {},
                                   std::function<void()> onRimuovi = {},
                                   std::function<void()> onModifica = {})
        : m_parent(parent)
        , m_onChiudi(std::move(onChiudi))
        , m_onRimuovi(std::move(onRimuovi))
        , m_onModifica(std::move(onModifica)) {}

    void visita(const Evento& e) override;
    void visita(const Scadenza& s) override;
    void visita(const Promemoria& p) override;

    QWidget* risultato() const { return m_widget; }

private:
    QVBoxLayout* iniziaLayoutComune(const Attivita& a, QWidget** widgetOut);
    QWidget* m_parent;
    std::function<void()> m_onChiudi;
    std::function<void()> m_onRimuovi;
    std::function<void()> m_onModifica;
    QWidget* m_widget = nullptr;
};

#endif