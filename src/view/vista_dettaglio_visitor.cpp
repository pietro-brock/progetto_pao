#include "vista_dettaglio_visitor.h"
#include "evento.h"
#include "scadenza.h"
#include "promemoria.h"

#include <QCheckBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QObject>

QVBoxLayout* VistaDettaglioVisitor::iniziaLayoutComune(const Attivita& a, QWidget** widgetOut) {
    auto* pagina = new QWidget(m_parent);
    auto* layout = new QVBoxLayout(pagina);

    auto* titolo = new QLabel(QString("<h2>%1</h2>").arg(a.titolo().toHtmlEscaped()));
    auto* categoria = new QLabel(QString("Categoria: %1").arg(a.categoria().nome()));
    auto* data = new QLabel(QString("Data: %1").arg(a.data().toString("dd/MM/yyyy")));
    auto* descrizione = new QLabel(a.descrizione());
    descrizione->setWordWrap(true);

    layout->addWidget(titolo);
    layout->addWidget(categoria);
    layout->addWidget(data);
    layout->addWidget(descrizione);

    *widgetOut = pagina;
    return layout;
}

void VistaDettaglioVisitor::visita(const Evento& e) {
    QWidget* pagina;
    auto* layout = iniziaLayoutComune(e, &pagina);
    layout->addWidget(new QLabel(QString("Orario: %1").arg(e.oraInizio().toString("HH:mm"))));
    layout->addWidget(new QLabel(QString("Luogo: %1").arg(e.luogo())));
    layout->addWidget(new QLabel(e.entrataLibera() ? "Entrata libera" : "Entrata a pagamento"));
    layout->addStretch();
    if (m_onModifica) {
        auto onModifica = m_onModifica;
        auto* bottoneModifica = new QPushButton("Modifica attivita");
        QObject::connect(bottoneModifica, &QPushButton::clicked, pagina, [onModifica]() {
            if (onModifica) onModifica();
        });
        layout->addWidget(bottoneModifica);
    }
    if (m_onRimuovi) {
        auto onRimuovi = m_onRimuovi;
        auto* bottoneRimuovi = new QPushButton("Rimuovi attivita");
        QObject::connect(bottoneRimuovi, &QPushButton::clicked, pagina, [onRimuovi]() {
            if (onRimuovi) onRimuovi();
        });
        layout->addWidget(bottoneRimuovi);
    }
    if (m_onChiudi) {
        auto onChiudi = m_onChiudi;
        auto* bottoneChiudi = new QPushButton("Torna al calendario");
        QObject::connect(bottoneChiudi, &QPushButton::clicked, pagina, [onChiudi]() {
            if (onChiudi) onChiudi();
        });
        layout->addWidget(bottoneChiudi);
    }
    m_widget = pagina;
}

void VistaDettaglioVisitor::visita(const Scadenza& s) {
    QWidget* pagina;
    auto* layout = iniziaLayoutComune(s, &pagina);

    int giorni = s.giorniRimanenti();
    QString testoCountdown = giorni >= 0
        ? QString("Mancano %1 giorni").arg(giorni)
        : QString("Scaduta da %1 giorni").arg(-giorni);
    layout->addWidget(new QLabel(testoCountdown));

    if (!s.assegnatario().isEmpty()) {
        layout->addWidget(new QLabel(QString("Assegnatario: %1").arg(s.assegnatario())));
    }

    auto* checkCompletata = new QCheckBox("Completata");
    checkCompletata->setChecked(s.completata());
    checkCompletata->setEnabled(false); //sola lettura in vista dettaglio, modificabile solo nel form
    layout->addWidget(checkCompletata);
    layout->addStretch();
    if (m_onModifica) {
        auto onModifica = m_onModifica;
        auto* bottoneModifica = new QPushButton("Modifica attivita");
        QObject::connect(bottoneModifica, &QPushButton::clicked, pagina, [onModifica]() {
            if (onModifica) onModifica();
        });
        layout->addWidget(bottoneModifica);
    }
    if (m_onRimuovi) {
        auto onRimuovi = m_onRimuovi;
        auto* bottoneRimuovi = new QPushButton("Rimuovi attivita");
        QObject::connect(bottoneRimuovi, &QPushButton::clicked, pagina, [onRimuovi]() {
            if (onRimuovi) onRimuovi();
        });
        layout->addWidget(bottoneRimuovi);
    }
    if (m_onChiudi) {
        auto onChiudi = m_onChiudi;
        auto* bottoneChiudi = new QPushButton("Torna al calendario");
        QObject::connect(bottoneChiudi, &QPushButton::clicked, pagina, [onChiudi]() {
            if (onChiudi) onChiudi();
        });
        layout->addWidget(bottoneChiudi);
    }
    m_widget = pagina;
}

void VistaDettaglioVisitor::visita(const Promemoria& p) {
    QWidget* pagina;
    auto* layout = iniziaLayoutComune(p, &pagina);
    if (p.notificaAnticipoMinuti() > 0)
        layout->addWidget(new QLabel(QString("Notifica %1 minuti prima").arg(p.notificaAnticipoMinuti())));
    layout->addStretch();
    if (m_onModifica) {
        auto onModifica = m_onModifica;
        auto* bottoneModifica = new QPushButton("Modifica attivita");
        QObject::connect(bottoneModifica, &QPushButton::clicked, pagina, [onModifica]() {
            if (onModifica) onModifica();
        });
        layout->addWidget(bottoneModifica);
    }
    if (m_onRimuovi) {
        auto onRimuovi = m_onRimuovi;
        auto* bottoneRimuovi = new QPushButton("Rimuovi attivita");
        QObject::connect(bottoneRimuovi, &QPushButton::clicked, pagina, [onRimuovi]() {
            if (onRimuovi) onRimuovi();
        });
        layout->addWidget(bottoneRimuovi);
    }
    if (m_onChiudi) {
        auto onChiudi = m_onChiudi;
        auto* bottoneChiudi = new QPushButton("Torna al calendario");
        QObject::connect(bottoneChiudi, &QPushButton::clicked, pagina, [onChiudi]() {
            if (onChiudi) onChiudi();
        });
        layout->addWidget(bottoneChiudi);
    }
    m_widget = pagina;
}