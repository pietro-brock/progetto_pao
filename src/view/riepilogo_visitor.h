#ifndef RIEPILOGO_VISITOR_H
#define RIEPILOGO_VISITOR_H

#include <QWidget>
#include <QString>
#include <functional>

#include "attivita.h"
#include "attivita_visitor.h"

class RiepilogoVisitor : public AttivitaVisitorConst {
public:
    explicit RiepilogoVisitor(QWidget* parent = nullptr,
                              std::function<void(const QUuid&)> onInformazioni = {})
        : m_parent(parent)
        , m_onInformazioni(std::move(onInformazioni))
    {}
    void visita(const Evento& e) override;
    void visita(const Scadenza& s) override;
    void visita(const Promemoria& p) override;
    QWidget* risultato() const { return m_widget; }

private:
    QWidget* costruisciContenitoreBase(const Attivita& a, const QString& rigaSecondaria);
    QWidget* m_parent;
    QWidget* m_widget = nullptr;
    std::function<void(const QUuid&)> m_onInformazioni;
};
#endif