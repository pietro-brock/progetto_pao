#include "riepilogo_visitor.h"
#include "evento.h"
#include "scadenza.h"
#include "promemoria.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

QWidget* RiepilogoVisitor::costruisciContenitoreBase(const Attivita& a, const QString& rigaSecondaria) {
    auto* card = new QFrame(m_parent);
    card->setFrameShape(QFrame::StyledPanel);
    auto* layout = new QVBoxLayout(card);

    auto* rigaSuperiore = new QHBoxLayout();
    auto* titolo = new QLabel(QString("<b>%1</b>").arg(a.titolo().toHtmlEscaped()));
    auto* badge = new QLabel(a.categoria().nome());
    badge->setStyleSheet(QString("background:%1; color:white; border-radius:8px; padding:2px 8px;")
                              .arg(a.categoria().colore().name()));
    rigaSuperiore->addWidget(titolo);
    rigaSuperiore->addStretch();
    rigaSuperiore->addWidget(badge);
    layout->addLayout(rigaSuperiore);

    layout->addWidget(new QLabel(rigaSecondaria));
    layout->addWidget(new QLabel(a.descrizione()));

    auto* bottoneInfo = new QPushButton("Maggiori info");
    if (m_onInformazioni) {
        QObject::connect(bottoneInfo, &QPushButton::clicked, [id = a.id(), onInformazioni = m_onInformazioni]() {
            onInformazioni(id);
        });
    }
    layout->addWidget(bottoneInfo);

    return card;
}

void RiepilogoVisitor::visita(const Evento& e) {
    QString riga = QString("Orario %1  ·  Luogo %2").arg(e.oraInizio().toString("HH:mm"), e.luogo());
    m_widget = costruisciContenitoreBase(e, riga);
}

void RiepilogoVisitor::visita(const Scadenza& s) {
    QString testoPriorita = (s.priorita() == Priorita::Alta) ? "Alta priorità"
                           : (s.priorita() == Priorita::Media) ? "Media priorità" : "Bassa priorità";
    m_widget = costruisciContenitoreBase(s, QString("Ora Scadenza · %1").arg(testoPriorita));
}

void RiepilogoVisitor::visita(const Promemoria& p) {
    m_widget = costruisciContenitoreBase(p, QString("Notifica Promemoria"));
}