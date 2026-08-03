#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <QMainWindow>
#include <QDate>
#include <QUuid>
#include <QString>

class QStackedWidget;
class QComboBox;
class QLineEdit;
class QLabel;
class CalendarWidget;

/**
 * @brief Finestra principale. Contiene la navigazione (QStackedWidget, tra vista calendario, dettaglio e form. 
 * Non contiene logica applicativa:
 * espone solo segnali verso il controller e metodi per essere pilotata da esso.
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

    // Pagine dello stack: il controller aggiunge/rimuove widget "grezzi"
    void mostraNelloStack(QWidget* pagina);
    void tornaAllaVistaCalendario();

    CalendarWidget* calendario() const;

    void impostaCategorieDisponibili(const QStringList& nomiCategorie);
    void mostraMessaggioErrore(const QString& messaggio);

private:
    void creaMenuEScorciatoie(); //scorciatoie da tastiera
    void creaBarraFiltri();

    QStackedWidget* m_stack;
    CalendarWidget* m_calendario;
    QLabel* m_labelMeseAnno;
    QComboBox* m_comboCategoria;
    QLineEdit* m_campoRicerca;

signals:
    void richiestaApriFile();
    void richiestaSalvaFile();
    void richiestaSalvaFileConNome();
    void testoRicercaCambiato(const QString& testo);
    void categoriaFiltroSelezionata(const QString& nomeCategoria);
    void richiestaNuovaAttivitaGenerica(); // dal menu, non da un giorno specifico
    void richiestaNuovaScadenza();
    void richiestaNuovoPromemoria();
};

#endif