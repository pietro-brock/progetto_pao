#include "day_popup.h"
#include "attivita.h"

#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QLocale>

DayPopup::DayPopup(const QDate& giorno, QWidget* parent)
    : QDialog(parent)
    , m_giorno(giorno)
{
    QLocale locale(QLocale::Italian);
    setWindowTitle(locale.toString(giorno, "dddd d MMMM yyyy"));
    this->setWindowFlags(Qt::Dialog | Qt::WindowTitleHint | Qt::CustomizeWindowHint | Qt::WindowCloseButtonHint);
    auto* layoutPrincipale = new QVBoxLayout(this);
    auto* titolo = new QLabel(locale.toString(giorno, "dddd d MMMM yyyy"));
    titolo->setStyleSheet("font-weight: bold; font-size: 14px;");
    layoutPrincipale->addWidget(titolo);
    m_layoutContenuto = new QVBoxLayout();
    layoutPrincipale->addLayout(m_layoutContenuto);
    setMinimumWidth(420);
}

void DayPopup::pulisciContenuto()
{
    QLayoutItem* item;
    while ((item = m_layoutContenuto->takeAt(0)) != nullptr) {
        if (item->widget())
            item->widget()->deleteLater();
        delete item;
    }
}

void DayPopup::mostraAttivita(const QVector<Attivita*>& attivita,
                               const QVector<QWidget*>& cardCorrispondenti)
{
    Q_UNUSED(attivita);
    // Il collegamento  è gestito da
    // RiepilogoVisitor, tramite la std::function passata dal controller
    pulisciContenuto();
    for (QWidget* card : cardCorrispondenti)
        m_layoutContenuto->addWidget(card);
    auto* bottoneAggiungi = new QPushButton("Aggiungi attivita");
    connect(bottoneAggiungi, &QPushButton::clicked, this, [this]() {
        close();
        emit richiestaNuovaAttivita(m_giorno);
    });
    m_layoutContenuto->addWidget(bottoneAggiungi);
}

void DayPopup::mostraStatoVuoto()
{
    pulisciContenuto();
    auto* etichetta = new QLabel("Nessuna attivita per questo giorno.");
    etichetta->setAlignment(Qt::AlignCenter);
    m_layoutContenuto->addWidget(etichetta);
    auto* bottoneAggiungi = new QPushButton("Aggiungi attivita");
    connect(bottoneAggiungi, &QPushButton::clicked, this, [this]() {
        close();
        emit richiestaNuovaAttivita(m_giorno);
    });
    m_layoutContenuto->addWidget(bottoneAggiungi);
}