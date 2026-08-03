#include "form_modifica_visitor.h"
#include "evento.h"
#include "scadenza.h"
#include "promemoria.h"

#include <QCheckBox>
#include <QComboBox>
#include <QColor>
#include <QDateEdit>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QTimeEdit>
#include <QWidget>

CampiComuni FormModificaVisitor::aggiungiCampiComuni(QFormLayout* layout, const Attivita& a) {
    auto* titolo = new QLineEdit(a.titolo());
    auto* descrizione = new QPlainTextEdit(a.descrizione());
    auto* data = new QDateEdit(a.data());
    data->setCalendarPopup(true);
    auto* categoriaNome = new QComboBox();
    categoriaNome->addItem("Generale");
    categoriaNome->addItem("Svago");
    categoriaNome->addItem("Lavoro");
    if (categoriaNome->findText(a.categoria().nome()) >= 0)
        categoriaNome->setCurrentText(a.categoria().nome());
    auto* categoriaColore = new QComboBox();
    categoriaColore->addItem("Rosso", QColor(Qt::red));
    categoriaColore->addItem("Giallo", QColor(Qt::yellow));
    categoriaColore->addItem("Blu", QColor(Qt::blue));
    categoriaColore->addItem("Verde", QColor(Qt::green));
    int coloreIndex = categoriaColore->findData(a.categoria().colore());
    if (coloreIndex >= 0)
        categoriaColore->setCurrentIndex(coloreIndex);
    auto* assegnatario = new QLineEdit();
    layout->addRow("Titolo", titolo);
    layout->addRow("Descrizione", descrizione);
    layout->addRow("Data", data);
    layout->addRow("Categoria", categoriaNome);
    layout->addRow("Colore", categoriaColore);
    layout->addRow("Assegnatario", assegnatario);
    return CampiComuni{titolo, descrizione, data, categoriaNome, categoriaColore, assegnatario};
}

void FormModificaVisitor::visita(Evento& e) {
    auto* form = new QWidget(m_parent);
    auto* layout = new QFormLayout(form);
    CampiComuni comuni = aggiungiCampiComuni(layout, e);
    auto* oraInizio = new QTimeEdit(e.oraInizio());
    auto* luogo = new QLineEdit(e.luogo());
    auto* entrataLibera = new QCheckBox();
    entrataLibera->setChecked(e.entrataLibera());
    layout->addRow("Orario", oraInizio);
    layout->addRow("Luogo", luogo);
    layout->addRow("Entrata libera", entrataLibera);
    auto* footer = new QWidget(form);
    auto* footerLayout = new QHBoxLayout(footer);
    footerLayout->addStretch();
    auto* bottoneAnnulla = new QPushButton("Annulla", footer);
    bottoneAnnulla->setObjectName("formCancelButton");
    auto* bottoneFatto = new QPushButton("Fatto", footer);
    bottoneFatto->setObjectName("formSaveButton");
    footerLayout->addWidget(bottoneAnnulla);
    footerLayout->addWidget(bottoneFatto);
    layout->addRow(footer);
    m_widget = form;
    m_campi = std::make_shared<EventoFormWidgets>(comuni, oraInizio, luogo, entrataLibera);
}

void FormModificaVisitor::visita(Scadenza& s) {
    auto* form = new QWidget(m_parent);
    auto* layout = new QFormLayout(form);
    CampiComuni comuni = aggiungiCampiComuni(layout, s);
    auto* priorita = new QComboBox();
    priorita->addItem("Bassa", static_cast<int>(Priorita::Bassa));
    priorita->addItem("Media", static_cast<int>(Priorita::Media));
    priorita->addItem("Alta", static_cast<int>(Priorita::Alta));
    priorita->setCurrentIndex(static_cast<int>(s.priorita()));
    auto* completata = new QCheckBox();
    completata->setChecked(s.completata());
    layout->addRow("Priorità", priorita);
    layout->addRow("Completata", completata);
    // popola assegnatario se presente
    if (comuni.assegnatario)
        comuni.assegnatario->setText(s.assegnatario());
    auto* footer = new QWidget(form);
    auto* footerLayout = new QHBoxLayout(footer);
    footerLayout->addStretch();
    auto* bottoneAnnulla = new QPushButton("Annulla", footer);
    bottoneAnnulla->setObjectName("formCancelButton");
    auto* bottoneFatto = new QPushButton("Fatto", footer);
    bottoneFatto->setObjectName("formSaveButton");
    footerLayout->addWidget(bottoneAnnulla);
    footerLayout->addWidget(bottoneFatto);
    layout->addRow(footer);
    m_widget = form;
    m_campi = std::make_shared<ScadenzaFormWidgets>(comuni, priorita, completata);
}

void FormModificaVisitor::visita(Promemoria& p) {
    auto* form = new QWidget(m_parent);
    auto* layout = new QFormLayout(form);
    CampiComuni comuni = aggiungiCampiComuni(layout, p);
    auto* footer = new QWidget(form);
    auto* footerLayout = new QHBoxLayout(footer);
    footerLayout->addStretch();
    auto* bottoneAnnulla = new QPushButton("Annulla", footer);
    bottoneAnnulla->setObjectName("formCancelButton");
    auto* bottoneFatto = new QPushButton("Fatto", footer);
    bottoneFatto->setObjectName("formSaveButton");
    footerLayout->addWidget(bottoneAnnulla);
    footerLayout->addWidget(bottoneFatto);
    layout->addRow(footer);
    m_widget = form;
    m_campi = std::make_shared<PromemoriaFormWidgets>(comuni);
}
