#ifndef CATEGORIA_H
#define CATEGORIA_H

#include <QString>
#include <QColor>

/**
 * @brief Rappresenta la categoria tematica di un'attivita (es. "Svago", "Lavoro", "Generale").
 * Classe di supporto, non fa parte della gerarchia polimorfica delle attivita.
 * Viene usata sia per il pallino/badge colorato nella griglia del calendario
 * e nel popup del giorno, sia come criterio di filtro ("Filtrare per categoria").
 */
class Categoria
{
public:
    explicit Categoria(QString nome = QStringLiteral("Generale"),
                        QColor colore = QColor(Qt::gray));

    const QString& nome() const;
    void setNome(QString nome);

    QColor colore() const;
    void setColore(QColor colore);

    // Serve per usare Categoria come chiave in QMap/QSet o per confronti nei filtri
    bool operator==(const Categoria& altra) const;
    bool operator!=(const Categoria& altra) const;

private:
    QString m_nome;
    QColor m_colore;
};

#endif