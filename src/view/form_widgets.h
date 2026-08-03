#ifndef FORM_WIDGETS_H
#define FORM_WIDGETS_H

#include <QLineEdit>
#include <QPlainTextEdit>
#include <QDateEdit>
#include <QTimeEdit>
#include <QCheckBox>
#include <QComboBox>
#include <memory>

struct CampiComuni {
    QLineEdit* titolo;
    QPlainTextEdit* descrizione;
    QDateEdit* data;
    QComboBox* categoriaNome;
    QComboBox* categoriaColore;
    QLineEdit* assegnatario;
};

struct CampiFormBase {
    virtual ~CampiFormBase() = default;
};

struct EventoFormWidgets : CampiFormBase {
    EventoFormWidgets(CampiComuni comuni, QTimeEdit* oraInizio, QLineEdit* luogo, QCheckBox* entrataLibera)
        : comuni(std::move(comuni)), oraInizio(oraInizio), luogo(luogo), entrataLibera(entrataLibera) {}

    CampiComuni comuni;
    QTimeEdit* oraInizio;
    QLineEdit* luogo;
    QCheckBox* entrataLibera;
};

struct ScadenzaFormWidgets : CampiFormBase {
    ScadenzaFormWidgets(CampiComuni comuni, QComboBox* priorita, QCheckBox* completata)
        : comuni(std::move(comuni)), priorita(priorita), completata(completata) {}

    CampiComuni comuni;
    QComboBox* priorita;
    QCheckBox* completata;
};

struct PromemoriaFormWidgets : CampiFormBase {
    explicit PromemoriaFormWidgets(CampiComuni comuni) : comuni(std::move(comuni)) {}

    CampiComuni comuni;
};

using FormWidgets = std::shared_ptr<CampiFormBase>;

#endif