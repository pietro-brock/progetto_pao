#ifndef AGENDA_MODEL_H
#define AGENDA_MODEL_H

#include <QObject>
#include <QDate>
#include <QString>
#include <QUuid>
#include <QVector>
#include <memory>
#include <vector>

#include "attivita.h"
#include "categoria.h"

//Contenitore della collezione di attivita, con ricerca e persistenza.

class AgendaModel : public QObject
{
    Q_OBJECT
public:
    explicit AgendaModel(QObject* parent = nullptr);
    //gestione collezione
    void aggiungiAttivita(std::unique_ptr<Attivita> attivita);
    bool rimuoviAttivita(const QUuid& id);
    Attivita* attivitaConId(const QUuid& id) const;
    //Notifica esplicita di modifica in-place (usata dopo un AggiornaDaFormVisitor)
    void notificaModifica(const QUuid& id);
    //Interrogazioni
    QVector<Attivita*> attivitaPerGiorno(const QDate& giorno) const;
    QVector<Attivita*> cerca(const QString& testo) const;          // ricerca parziale case-insensitive
    QVector<Attivita*> filtraPerCategoria(const Categoria& categoria) const;
    QVector<Categoria> categorieUsate() const;                     // per popolare il combo filtro
    QVector<const Attivita*> tutte() const;

    //Persistenza (formato JSON, path scelto da finestra di dialogo)
    bool salvaSuFileJson(const QString& percorso) const;
    bool caricaDaFileJson(const QString& percorso);

    QString ultimoErrore() const;

signals:
    void attivitaAggiunta(const QUuid& id);
    void attivitaRimossa(const QUuid& id);
    void attivitaModificata(const QUuid& id);
    void modelloRicaricato(); //dopo un caricaDaFileJson riuscito

private:
    std::vector<std::unique_ptr<Attivita>> m_attivita;
    mutable QString m_ultimoErrore;
};

#endif