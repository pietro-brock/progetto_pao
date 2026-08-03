#ifndef AGENDA_CONTROLLER_H
#define AGENDA_CONTROLLER_H

#include <QObject>
#include <QDate>
#include <QFileDialog>
#include <QMessageBox>
#include <QUuid>
#include <QVector>
#include <QString>
#include <QSet>
#include <memory>

#include "attivita.h"
#include "form_widgets.h"

class AgendaModel;
class MainWindow;
class DayPopup;

//Orchestratore tra AgendaModel e MainWindow 
 
class AgendaController : public QObject
{
    Q_OBJECT
public:
    AgendaController(AgendaModel& model, MainWindow& finestra, QObject* parent = nullptr);

private slots:
    // Dalla MainWindow / CalendarWidget
    void suGiornoCliccato(const QDate& giorno);
    void suApriFileRichiesto();
    void suSalvaFileRichiesto();
    void suSalvaFileConNomeRichiesto();
    void suTestoRicercaCambiato(const QString& testo);
    void suCategoriaFiltroSelezionata(const QString& nomeCategoria);
    void suRichiestaNuovaAttivitaGenerica();
    void suRichiestaNuovaScadenza();
    void suRichiestaNuovoPromemoria();
    void controllaPromemoriaOggi();
    // Dal DayPopup
    void suRichiestaNuovaAttivitaDaPopup(const QDate& giorno);
    void suRichiestaDettaglioDaPopup(const QUuid& idAttivita);
    // Dal form (bottoni Salva/Annulla dentro lo stack)
    void suSalvaForm();
    void suAnnullaForm();
    void suRichiestaCancellazione(const QUuid& idAttivita);

private:
    void mostraPopupPerGiorno(const QDate& giorno);
    void mostraDettaglioPer(const QUuid& idAttivita);
    void collegaBottoniForm(QWidget* pagina);
    QVector<Attivita*> attivitaFiltrate() const;
    std::unique_ptr<Attivita> m_nuovaAttivitaInAttesa;
    void mostraFormPerNuova(const QDate& giorno, std::unique_ptr<Attivita> nuovaAttivita);
    void mostraFormPerNuovoEvento(const QDate& giorno);
    void mostraFormPerNuovaScadenza(const QDate& giorno);
    void mostraFormPerNuovoPromemoria(const QDate& giorno);
    void mostraFormPerModifica(const QUuid& idAttivita);
    void aggiornaIndicatoriCalendario();

    AgendaModel& m_model;
    MainWindow& m_finestra;
    DayPopup* m_popupCorrente = nullptr;
    QString m_percorsoFileCorrente;
    QString m_testoRicercaCorrente;
    QString m_categoriaFiltroCorrente = QStringLiteral("Tutte");
    // Stato del form attualmente aperto nello stack (nullptr se nessuno)
    Attivita* m_attivitaInModifica = nullptr;
    bool m_stiamoCreandoNuovaAttivita = false; // per sapere se "Annulla" deve scartare l'oggetto
    FormWidgets m_campiFormCorrente;
    QTimer* m_timerPromemoria = nullptr;
    QSet<QUuid> m_promemoriaNotificatiOggi;
    QDate m_giornoUltimoControllo;
};

#endif