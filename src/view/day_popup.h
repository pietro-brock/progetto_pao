#ifndef DAY_POPUP_H
#define DAY_POPUP_H

#include <QDialog>
#include <QDate>
#include <QUuid>
#include <QVector>

class Attivita;
class QVBoxLayout;

/**
 * @brief Piccola modale, Elenca le attivita del giorno oppure,
 * se non ce ne sono, mostra un bottone per crearne una nuova.
 *
 */
class DayPopup : public QDialog
{
    Q_OBJECT
public:
    explicit DayPopup(const QDate& giorno, QWidget* parent = nullptr);

    // Popola il popup con le card gia' costruite dal controller (via RiepilogoVisitor)
    void mostraAttivita(const QVector<Attivita*>& attivita,
                         const QVector<QWidget*>& cardCorrispondenti);
    void mostraStatoVuoto(); // mostra solo il bottone "Aggiungi attivita"

signals:
    void richiestaNuovaAttivita(const QDate& giorno);
    void richiestaDettaglio(const QUuid& idAttivita);

private:
    void pulisciContenuto();

    QDate m_giorno;
    QVBoxLayout* m_layoutContenuto;
};

#endif