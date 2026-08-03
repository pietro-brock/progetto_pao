#include "agenda_model.h"
#include "evento.h"
#include "scadenza.h"
#include "promemoria.h"
#include "serializza_json_visitor.h"

#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonParseError>
#include <algorithm>
#include <typeinfo>

namespace {
// usa RTTI per riconoscere la classe concreta
// da costruire in fase di caricamento file.
std::unique_ptr<Attivita> creaAttivitaDaJson(const QJsonObject& obj)
{
    const QString tipo = obj.value("tipo").toString();
    QString titolo = obj.value("titolo").toString();
    QString descrizione = obj.value("descrizione").toString();
    QDate data = QDate::fromString(obj.value("data").toString(), Qt::ISODate);
    Categoria categoria(obj.value("categoriaNome").toString(),
                         QColor(obj.value("categoriaColore").toString()));

    if (tipo == QString::fromLatin1(typeid(Evento).name())) {
        QTime ora = QTime::fromString(obj.value("oraInizio").toString(), "HH:mm");
        auto evento = std::make_unique<Evento>(titolo, descrizione, data, categoria,
                                               ora, obj.value("luogo").toString(),
                                               obj.value("entrataLibera").toBool());
        if (dynamic_cast<Evento*>(evento.get()) == nullptr)
            return nullptr;
        return evento;
    }
    if (tipo == QString::fromLatin1(typeid(Scadenza).name())) {
        auto scadenza = std::make_unique<Scadenza>(
            titolo, descrizione, data, categoria,
            static_cast<Priorita>(obj.value("priorita").toInt()),
            obj.value("assegnatario").toString());
        scadenza->setCompletata(obj.value("completata").toBool());
        if (dynamic_cast<Scadenza*>(scadenza.get()) == nullptr)
            return nullptr;
        return scadenza;
    }
    if (tipo == QString::fromLatin1(typeid(Promemoria).name())) {
        auto promemoria = std::make_unique<Promemoria>(
            titolo, descrizione, data, categoria,
            obj.value("notificaAnticipoMinuti").toInt());
        if (dynamic_cast<Promemoria*>(promemoria.get()) == nullptr)
            return nullptr;
        return promemoria;
    }
    return nullptr; // tipo sconosciuto: riga file ignorata
}
}

AgendaModel::AgendaModel(QObject* parent) : QObject(parent) {}
void AgendaModel::aggiungiAttivita(std::unique_ptr<Attivita> attivita)
{
    QUuid id = attivita->id();
    m_attivita.push_back(std::move(attivita));
    emit attivitaAggiunta(id);
}
bool AgendaModel::rimuoviAttivita(const QUuid& id)
{
    auto it = std::find_if(m_attivita.begin(), m_attivita.end(),
        [&id](const std::unique_ptr<Attivita>& a) { return a->id() == id; });
    if (it == m_attivita.end())
        return false;
    m_attivita.erase(it);
    emit attivitaRimossa(id);
    return true;
}
Attivita* AgendaModel::attivitaConId(const QUuid& id) const
{
    for (const auto& a : m_attivita)
        if (a->id() == id)
            return a.get();
    return nullptr;
}
void AgendaModel::notificaModifica(const QUuid& id)
{
    emit attivitaModificata(id);
}
QVector<Attivita*> AgendaModel::attivitaPerGiorno(const QDate& giorno) const
{
    QVector<Attivita*> risultato;
    for (const auto& a : m_attivita)
        if (a->data() == giorno)
            risultato.append(a.get());
    return risultato;
}
QVector<Attivita*> AgendaModel::cerca(const QString& testo) const
{
    QVector<Attivita*> risultato;
    if (testo.trimmed().isEmpty())
        return risultato;
    for (const auto& a : m_attivita) {
        if (a->titolo().contains(testo, Qt::CaseInsensitive) ||
            a->descrizione().contains(testo, Qt::CaseInsensitive)) {
            risultato.append(a.get());
        }
    }
    return risultato;
}
QVector<Attivita*> AgendaModel::filtraPerCategoria(const Categoria& categoria) const
{
    QVector<Attivita*> risultato;
    for (const auto& a : m_attivita)
        if (a->categoria() == categoria)
            risultato.append(a.get());
    return risultato;
}
QVector<Categoria> AgendaModel::categorieUsate() const
{
    QVector<Categoria> risultato;
    for (const auto& a : m_attivita)
        if (!risultato.contains(a->categoria()))
            risultato.append(a->categoria());
    return risultato;
}
QVector<const Attivita*> AgendaModel::tutte() const
{
    QVector<const Attivita*> risultato;
    risultato.reserve(static_cast<int>(m_attivita.size()));
    for (const auto& elemento : m_attivita)
        risultato.append(elemento.get());
    return risultato;
}
bool AgendaModel::salvaSuFileJson(const QString& percorso) const
{
    QJsonArray array;
    for (const auto& a : m_attivita) {
        SerializzaJsonVisitor visitor;
        a->accetta(visitor);
        array.append(visitor.risultato());
    }
    QFile file(percorso);
    if (!file.open(QIODevice::WriteOnly)) {
        m_ultimoErrore = QStringLiteral("Impossibile aprire il file in scrittura: %1").arg(percorso);
        return false;
    }
    file.write(QJsonDocument(array).toJson(QJsonDocument::Indented));
    return true;
}
bool AgendaModel::caricaDaFileJson(const QString& percorso)
{
    QFile file(percorso);
    if (!file.open(QIODevice::ReadOnly)) {
        m_ultimoErrore = QStringLiteral("Impossibile aprire il file: %1").arg(percorso);
        return false;
    }

    QJsonParseError erroreParsing;
    QJsonDocument doc = QJsonDocument::fromJson(file.readAll(), &erroreParsing);
    if (erroreParsing.error != QJsonParseError::NoError || !doc.isArray()) {
        m_ultimoErrore = QStringLiteral("File JSON non valido: %1").arg(erroreParsing.errorString());
        return false;
    }

    std::vector<std::unique_ptr<Attivita>> nuoveAttivita;
    for (const QJsonValue& valore : doc.array()) {
        if (!valore.isObject())
            continue;
        if (auto attivita = creaAttivitaDaJson(valore.toObject()))
            nuoveAttivita.push_back(std::move(attivita));
    }
    m_attivita = std::move(nuoveAttivita);
    emit modelloRicaricato();
    return true;
}
QString AgendaModel::ultimoErrore() const
{
    return m_ultimoErrore;
}