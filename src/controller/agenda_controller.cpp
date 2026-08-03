#include "agenda_controller.h"
#include "agenda_model.h"
#include "day_popup.h"
#include "evento.h"
#include "form_modifica_visitor.h"
#include "aggiorna_da_form_visitor.h"
#include "calendar_widget.h"
#include "main_window.h"
#include "riepilogo_visitor.h"
#include "scadenza.h"
#include "promemoria.h"
#include "vista_dettaglio_visitor.h"

#include <QAction>
#include <QColor>
#include <QCursor>
#include <QFileDialog>
#include <QMap>
#include <QMenu>
#include <QMessageBox>
#include <QPushButton>
#include <QTime>
#include <QTimer>
#include <QtGlobal>
#include <algorithm>
#include <memory>

namespace {
QStringList estraiNomiCategorie(const AgendaModel& model)
{
    QStringList risultato;
    for (const Categoria& c : model.categorieUsate())
        risultato.append(c.nome());
    risultato.removeDuplicates();
    std::sort(risultato.begin(), risultato.end(), [](const QString& a, const QString& b) {
        return a.compare(b, Qt::CaseInsensitive) < 0;
    });
    return risultato;
}

bool filtraPerTestoECategoria(const Attivita* attivita,
                               const QString& testo,
                               const QString& categoria)
{
    if (!testo.trimmed().isEmpty()) {
        if (!attivita->titolo().contains(testo, Qt::CaseInsensitive) &&
            !attivita->descrizione().contains(testo, Qt::CaseInsensitive)) {
            return false;
        }
    }
    if (categoria != QStringLiteral("Tutte") &&
        attivita->categoria().nome() != categoria) {
        return false;
    }
    return true;
}
}

AgendaController::AgendaController(AgendaModel& model, MainWindow& finestra, QObject* parent)
    : QObject(parent)
    , m_model(model)
    , m_finestra(finestra)
{
    connect(&m_finestra, &MainWindow::richiestaApriFile,
            this, &AgendaController::suApriFileRichiesto);
    connect(&m_finestra, &MainWindow::richiestaSalvaFile,
            this, &AgendaController::suSalvaFileRichiesto);
    connect(&m_finestra, &MainWindow::richiestaSalvaFileConNome,
            this, &AgendaController::suSalvaFileConNomeRichiesto);
    connect(&m_finestra, &MainWindow::testoRicercaCambiato,
            this, &AgendaController::suTestoRicercaCambiato);
    connect(&m_finestra, &MainWindow::categoriaFiltroSelezionata,
            this, &AgendaController::suCategoriaFiltroSelezionata);
    connect(&m_finestra, &MainWindow::richiestaNuovaAttivitaGenerica,
            this, &AgendaController::suRichiestaNuovaAttivitaGenerica);
    connect(&m_finestra, &MainWindow::richiestaNuovaScadenza,
            this, &AgendaController::suRichiestaNuovaScadenza);
    connect(&m_finestra, &MainWindow::richiestaNuovoPromemoria,
            this, &AgendaController::suRichiestaNuovoPromemoria);
    connect(m_finestra.calendario(), &CalendarWidget::giornoCliccato,
            this, &AgendaController::suGiornoCliccato);
    connect(m_finestra.calendario(), &CalendarWidget::meseCambiato,
            this, &AgendaController::aggiornaIndicatoriCalendario);

    connect(&m_model, &AgendaModel::attivitaAggiunta, this, [this](const QUuid&) {
        aggiornaIndicatoriCalendario();
        m_finestra.impostaCategorieDisponibili(estraiNomiCategorie(m_model));
    });
    connect(&m_model, &AgendaModel::attivitaModificata, this, [this](const QUuid&) {
        aggiornaIndicatoriCalendario();
        m_finestra.impostaCategorieDisponibili(estraiNomiCategorie(m_model));
    });
    connect(&m_model, &AgendaModel::attivitaRimossa, this, [this](const QUuid&) {
        aggiornaIndicatoriCalendario();
        m_finestra.impostaCategorieDisponibili(estraiNomiCategorie(m_model));
    });
    connect(&m_model, &AgendaModel::modelloRicaricato, this, [this]() {
        aggiornaIndicatoriCalendario();
        m_finestra.impostaCategorieDisponibili(estraiNomiCategorie(m_model));
    });

    m_timerPromemoria = new QTimer(this);
    m_timerPromemoria->setInterval(1000);
    connect(m_timerPromemoria, &QTimer::timeout, this, &AgendaController::controllaPromemoriaOggi);
    m_timerPromemoria->start();

    m_finestra.impostaCategorieDisponibili(estraiNomiCategorie(m_model));
    aggiornaIndicatoriCalendario();
    controllaPromemoriaOggi();
}

void AgendaController::suGiornoCliccato(const QDate& giorno)
{
    mostraPopupPerGiorno(giorno);
}

void AgendaController::suApriFileRichiesto()
{
    QString percorso = QFileDialog::getOpenFileName(&m_finestra,
                                                   "Apri file agenda",
                                                   QString(),
                                                   "JSON files (*.json);;Tutti i file (*.*)");
    if (percorso.isEmpty())
        return;

    if (!m_model.caricaDaFileJson(percorso)) {
        m_finestra.mostraMessaggioErrore(m_model.ultimoErrore());
        return;
    }

    m_percorsoFileCorrente = percorso;
}

void AgendaController::suSalvaFileRichiesto()
{
    if (m_percorsoFileCorrente.isEmpty()) {
        suSalvaFileConNomeRichiesto();
        return;
    }

    if (!m_model.salvaSuFileJson(m_percorsoFileCorrente)) {
        m_finestra.mostraMessaggioErrore(m_model.ultimoErrore());
    }
}

void AgendaController::suSalvaFileConNomeRichiesto()
{
    QString percorso = QFileDialog::getSaveFileName(&m_finestra,
                                                   "Salva file agenda",
                                                   QString(),
                                                   "JSON files (*.json);;Tutti i file (*.*)");
    if (percorso.isEmpty())
        return;

    if (!percorso.endsWith(".json", Qt::CaseInsensitive))
        percorso += ".json";

    if (!m_model.salvaSuFileJson(percorso)) {
        m_finestra.mostraMessaggioErrore(m_model.ultimoErrore());
        return;
    }

    m_percorsoFileCorrente = percorso;
}

void AgendaController::suTestoRicercaCambiato(const QString& testo)
{
    m_testoRicercaCorrente = testo;
    aggiornaIndicatoriCalendario();
}

void AgendaController::suCategoriaFiltroSelezionata(const QString& nomeCategoria)
{
    m_categoriaFiltroCorrente = nomeCategoria;
    aggiornaIndicatoriCalendario();
}

void AgendaController::suRichiestaNuovaAttivitaGenerica()
{
    mostraFormPerNuovoEvento(QDate::currentDate());
}

void AgendaController::suRichiestaNuovaScadenza()
{
    mostraFormPerNuovaScadenza(QDate::currentDate());
}

void AgendaController::suRichiestaNuovoPromemoria()
{
    mostraFormPerNuovoPromemoria(QDate::currentDate());
}

void AgendaController::suRichiestaDettaglioDaPopup(const QUuid& idAttivita)
{
    if (m_popupCorrente) {
        m_popupCorrente->close();
        m_popupCorrente = nullptr;
    }
    mostraDettaglioPer(idAttivita);
}

void AgendaController::suRichiestaCancellazione(const QUuid& idAttivita)
{
    if (!m_model.rimuoviAttivita(idAttivita)) {
        m_finestra.mostraMessaggioErrore("Impossibile eliminare l'attivita selezionata.");
    } else {
        m_finestra.tornaAllaVistaCalendario();
    }
}

QVector<Attivita*> AgendaController::attivitaFiltrate() const
{
    QVector<Attivita*> risultato;
    for (const Attivita* attivita : m_model.tutte()) {
        if (filtraPerTestoECategoria(attivita, m_testoRicercaCorrente, m_categoriaFiltroCorrente)) {
            risultato.append(const_cast<Attivita*>(attivita));
        }
    }
    return risultato;
}

void AgendaController::aggiornaIndicatoriCalendario()
{
    QMap<QDate, QVector<QColor>> indicatori;
    for (Attivita* attivita : attivitaFiltrate()) {
        indicatori[attivita->data()].append(attivita->categoria().colore());
    }
    m_finestra.calendario()->setIndicatori(indicatori);
}

void AgendaController::controllaPromemoriaOggi()
{
    const QDate oggi = QDate::currentDate();
    if (m_giornoUltimoControllo != oggi) {
        m_promemoriaNotificatiOggi.clear();
        m_giornoUltimoControllo = oggi;
    }

    for (const Attivita* attivita : m_model.tutte()) {
        const auto* promemoria = dynamic_cast<const Promemoria*>(attivita);
        if (!promemoria || promemoria->data() != oggi || m_promemoriaNotificatiOggi.contains(promemoria->id())) {
            continue;
        }

        m_promemoriaNotificatiOggi.insert(promemoria->id());
        const QString titolo = promemoria->titolo().isEmpty() ? QStringLiteral("Promemoria") : promemoria->titolo();
        const QString messaggio = QStringLiteral("È il giorno del promemoria: %1").arg(titolo);
        QMessageBox::information(&m_finestra, QStringLiteral("Promemoria"), messaggio);
    }
}

void AgendaController::mostraPopupPerGiorno(const QDate& giorno)
{
        if (m_popupCorrente) {
        m_popupCorrente->close();
        m_popupCorrente = nullptr;
        }
        auto* popup = new DayPopup(giorno, &m_finestra);
        connect(popup, &DayPopup::richiestaNuovaAttivita,
            this, &AgendaController::suRichiestaNuovaAttivitaDaPopup);
        connect(popup, &DayPopup::richiestaDettaglio,
            this, &AgendaController::suRichiestaDettaglioDaPopup);
    QVector<Attivita*> attivita = m_model.attivitaPerGiorno(giorno);
    if (attivita.isEmpty()) {
        popup->mostraStatoVuoto();
    } else {
        QVector<QWidget*> cardCorrispondenti;
        for (Attivita* a : attivita) {
            RiepilogoVisitor visitor(&m_finestra, [this](const QUuid& id) {
                suRichiestaDettaglioDaPopup(id);
            });
            a->accetta(visitor);
            cardCorrispondenti.append(visitor.risultato());
        }
        popup->mostraAttivita(attivita, cardCorrispondenti);
    }
    m_popupCorrente = popup;
    popup->exec();
    m_popupCorrente = nullptr;
}

void AgendaController::mostraDettaglioPer(const QUuid& idAttivita)
{
    Attivita* attivita = m_model.attivitaConId(idAttivita);
    if (!attivita)
        return;

    VistaDettaglioVisitor visitor(&m_finestra,
                                  [this]() { m_finestra.tornaAllaVistaCalendario(); },
                                  [this, idAttivita]() { suRichiestaCancellazione(idAttivita); },
                                  [this, idAttivita]() { mostraFormPerModifica(idAttivita); });
    attivita->accetta(visitor);
    m_finestra.mostraNelloStack(visitor.risultato());
}

void AgendaController::suRichiestaNuovaAttivitaDaPopup(const QDate& giorno)
{
    //chiedo il tipo con un QMenu
    QMenu menu(&m_finestra);
    QAction* azioneEvento = menu.addAction("Evento");
    QAction* azioneScadenza = menu.addAction("Scadenza");
    QAction* azionePromemoria = menu.addAction("Promemoria");

    QAction* scelta = menu.exec(QCursor::pos());
    if (scelta == azioneEvento)
        mostraFormPerNuovoEvento(giorno);
    else if (scelta == azioneScadenza)
        mostraFormPerNuovaScadenza(giorno);
    else if (scelta == azionePromemoria)
        mostraFormPerNuovoPromemoria(giorno);
    // scelta == nullptr: utente ha annullato il menu, nessuna azione
}

void AgendaController::mostraFormPerNuova(const QDate& giorno, std::unique_ptr<Attivita> nuovaAttivita)
{
    if (!nuovaAttivita)
        return;

    nuovaAttivita->setData(giorno);
    m_nuovaAttivitaInAttesa = std::move(nuovaAttivita);       //il controller possiede l'oggetto
    m_attivitaInModifica = m_nuovaAttivitaInAttesa.get();
    m_stiamoCreandoNuovaAttivita = true;

    FormModificaVisitor visitor(&m_finestra);
    m_attivitaInModifica->accetta(visitor);
    m_campiFormCorrente = visitor.campi();
    QWidget* paginaForm = visitor.risultato();
    m_finestra.mostraNelloStack(paginaForm);
    collegaBottoniForm(paginaForm);
}

void AgendaController::mostraFormPerNuovoEvento(const QDate& giorno)
{
    mostraFormPerNuova(giorno,
                       std::make_unique<Evento>("", "", giorno, Categoria(), QTime(9, 0), "non specificato", false));
}

void AgendaController::mostraFormPerNuovaScadenza(const QDate& giorno)
{
    mostraFormPerNuova(giorno,
                       std::make_unique<Scadenza>("", "", giorno, Categoria(), Priorita::Media));
}

void AgendaController::mostraFormPerNuovoPromemoria(const QDate& giorno)
{
    mostraFormPerNuova(giorno,
                       std::make_unique<Promemoria>("", "", giorno, Categoria()));
}

void AgendaController::mostraFormPerModifica(const QUuid& idAttivita)
{
    Attivita* esistente = m_model.attivitaConId(idAttivita);
    if (!esistente)
        return;

    m_nuovaAttivitaInAttesa.reset();
    m_attivitaInModifica = esistente;  //valido finchè il model non lo rimuove
    m_stiamoCreandoNuovaAttivita = false;

    FormModificaVisitor visitor(&m_finestra);
    m_attivitaInModifica->accetta(visitor);
    m_campiFormCorrente = visitor.campi();
    QWidget* paginaForm = visitor.risultato();
    m_finestra.mostraNelloStack(paginaForm);
    collegaBottoniForm(paginaForm);
}

void AgendaController::collegaBottoniForm(QWidget* pagina)
{
    if (!pagina)
        return;

    auto* bottoneSave = pagina->findChild<QPushButton*>("formSaveButton");
    auto* bottoneCancel = pagina->findChild<QPushButton*>("formCancelButton");

    if (bottoneSave)
        connect(bottoneSave, &QPushButton::clicked, this, &AgendaController::suSalvaForm);
    if (bottoneCancel)
        connect(bottoneCancel, &QPushButton::clicked, this, &AgendaController::suAnnullaForm);
}

void AgendaController::suSalvaForm()
{
    if (!m_attivitaInModifica)
        return;

    AggiornaDaFormVisitor visitor(m_campiFormCorrente);
    m_attivitaInModifica->accetta(visitor);

    if (m_stiamoCreandoNuovaAttivita) {
        // trasferisce la proprieta al model: l'attivita entra a far parte della collezione
        m_model.aggiungiAttivita(std::move(m_nuovaAttivitaInAttesa));
    } else {
        m_model.notificaModifica(m_attivitaInModifica->id());
    }

    m_attivitaInModifica = nullptr;
    m_stiamoCreandoNuovaAttivita = false;

    aggiornaIndicatoriCalendario();
    m_finestra.tornaAllaVistaCalendario();
}

void AgendaController::suAnnullaForm()
{
    // Se stavamo creando una nuova attivita' mai aggiunta al model, viene
    // semplicemente distrutta qui (m_nuovaAttivitaInAttesa perde la validita).
    m_nuovaAttivitaInAttesa.reset();
    m_attivitaInModifica = nullptr;
    m_stiamoCreandoNuovaAttivita = false;
    m_finestra.tornaAllaVistaCalendario();
}