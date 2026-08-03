#ifndef CALENDAR_WIDGET_H
#define CALENDAR_WIDGET_H

#include <QWidget>
#include <QDate>
#include <QMap>
#include <QVector>
#include <QColor>

/**
 * @brief Griglia mensile custom: mostra i giorni del mese con
 * pallini colorati per le categorie delle attivita presenti in quel giorno.
 *
 * Disaccoppiato da AgendaModel: riceve solo i dati gia'
 * pronti da disegnare tramite setIndicatori(). Il controller fa da
 * tramite tra model e questo widget, cosi' la view resta riusabile e testabile
 */
class CalendarWidget : public QWidget
{
    Q_OBJECT
public:
    explicit CalendarWidget(QWidget* parent = nullptr);

    void impostaMeseVisualizzato(const QDate& primoGiornoDelMese);
    QDate meseVisualizzato() const;

    // Per ogni giorno con attivita, l'elenco dei colori (categorie) da mostrare come pallini
    void setIndicatori(const QMap<QDate, QVector<QColor>>& indicatoriPerGiorno);

public slots:
    void vaiAlMesePrecedente();
    void vaiAlMeseSuccessivo();

signals:
    void giornoCliccato(const QDate& giorno);
    void meseCambiato(const QDate& primoGiornoDelMese);

protected:
    void paintEvent(QPaintEvent* evento) override;
    void mousePressEvent(QMouseEvent* evento) override;
    void resizeEvent(QResizeEvent* evento) override;

private:
    QRect rettangoloCella(const QDate& giorno) const;
    QDate meseCorrente;
    QMap<QDate, QVector<QColor>> indicatori;
};

#endif