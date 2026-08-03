#include "main_window.h"
#include "calendar_widget.h"

#include <QStackedWidget>
#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QKeySequence>
#include <QMessageBox>
#include <QLabel>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("Agenda");
    resize(1000, 700);

    auto* widgetCentrale = new QWidget(this);
    auto* layoutPrincipale = new QVBoxLayout(widgetCentrale);

    creaBarraFiltri();
    auto* layoutFiltri = new QHBoxLayout();
    layoutFiltri->addWidget(new QLabel("Filtrare per categoria"));
    layoutFiltri->addWidget(m_comboCategoria);
    layoutFiltri->addStretch();
    layoutFiltri->addWidget(m_campoRicerca);
    layoutPrincipale->addLayout(layoutFiltri);

    auto* layoutCalendario = new QVBoxLayout();
    m_calendario = new CalendarWidget(widgetCentrale);

    m_stack = new QStackedWidget(widgetCentrale);
    m_stack->addWidget(m_calendario); // indice 0: sempre la vista calendario
    layoutCalendario->addWidget(m_stack);

    auto* layoutControlliMese = new QHBoxLayout();
    m_labelMeseAnno = new QLabel(this);
    m_labelMeseAnno->setStyleSheet("font-weight: bold;");
    layoutControlliMese->addWidget(m_labelMeseAnno);
    layoutControlliMese->addStretch();
    auto* indietro = new QPushButton("←");
    auto* avanti = new QPushButton("→");
    indietro->setFixedSize(36, 36);
    avanti->setFixedSize(36, 36);
    layoutControlliMese->addWidget(indietro);
    layoutControlliMese->addWidget(avanti);
    layoutCalendario->addLayout(layoutControlliMese);

    layoutPrincipale->addLayout(layoutCalendario);
    setCentralWidget(widgetCentrale);

    auto updateLabelMeseAnno = [this](const QDate& mese) {
        m_labelMeseAnno->setText(mese.toString("MMMM yyyy"));
    };
    connect(m_calendario, &CalendarWidget::meseCambiato,
            this, updateLabelMeseAnno);
    updateLabelMeseAnno(m_calendario->meseVisualizzato());

    connect(indietro, &QPushButton::clicked, m_calendario, &CalendarWidget::vaiAlMesePrecedente);
    connect(avanti, &QPushButton::clicked, m_calendario, &CalendarWidget::vaiAlMeseSuccessivo);

    creaMenuEScorciatoie();
}

void MainWindow::creaBarraFiltri()
{
    m_comboCategoria = new QComboBox(this);
    m_comboCategoria->addItem("Tutte");
    connect(m_comboCategoria, &QComboBox::currentTextChanged,
            this, &MainWindow::categoriaFiltroSelezionata);

    m_campoRicerca = new QLineEdit(this);
    m_campoRicerca->setPlaceholderText("Cerca...");
    connect(m_campoRicerca, &QLineEdit::textChanged,
            this, &MainWindow::testoRicercaCambiato);
}

void MainWindow::creaMenuEScorciatoie()
{
    auto* menuFile = menuBar()->addMenu("&File");

    auto* azioneApri = menuFile->addAction("&Apri...");
    azioneApri->setShortcut(QKeySequence::Open);
    connect(azioneApri, &QAction::triggered, this, &MainWindow::richiestaApriFile);

    auto* azioneSalva = menuFile->addAction("&Salva");
    azioneSalva->setShortcut(QKeySequence::Save);
    connect(azioneSalva, &QAction::triggered, this, &MainWindow::richiestaSalvaFile);

    auto* azioneSalvaConNome = menuFile->addAction("Salva con &nome...");
    azioneSalvaConNome->setShortcut(QKeySequence::SaveAs);
    connect(azioneSalvaConNome, &QAction::triggered, this, &MainWindow::richiestaSalvaFileConNome);

    auto* menuAttivita = menuBar()->addMenu("&Attivita");
    auto* azioneNuova = menuAttivita->addAction("&Nuovo evento");
    azioneNuova->setShortcut(QKeySequence::New);
    connect(azioneNuova, &QAction::triggered, this, &MainWindow::richiestaNuovaAttivitaGenerica);

    auto* azioneScadenza = menuAttivita->addAction("&Nuova scadenza");
    azioneScadenza->setShortcut(QKeySequence("Ctrl+Alt+S"));
    connect(azioneScadenza, &QAction::triggered, this, &MainWindow::richiestaNuovaScadenza);

    auto* azionePromemoria = menuAttivita->addAction("&Nuovo promemoria");
    azionePromemoria->setShortcut(QKeySequence("Ctrl+Alt+P"));
    connect(azionePromemoria, &QAction::triggered, this, &MainWindow::richiestaNuovoPromemoria);
}

void MainWindow::mostraNelloStack(QWidget* pagina)
{
    m_stack->addWidget(pagina);
    m_stack->setCurrentWidget(pagina);
}

void MainWindow::tornaAllaVistaCalendario()
{
    m_stack->setCurrentWidget(m_calendario);

    // Ripulisce le pagine "usa e getta" (form/dettaglio) accumulate nello
    // stack; il calendario (indice 0) resta sempre presente.
    while (m_stack->count() > 1) {
        QWidget* pagina = m_stack->widget(1);
        m_stack->removeWidget(pagina);
        pagina->deleteLater();
    }
}

CalendarWidget* MainWindow::calendario() const { return m_calendario; }

void MainWindow::impostaCategorieDisponibili(const QStringList& nomiCategorie)
{
    QString selezionataAttuale = m_comboCategoria->currentText();
    m_comboCategoria->blockSignals(true);
    m_comboCategoria->clear();
    m_comboCategoria->addItem("Tutte");
    m_comboCategoria->addItems(nomiCategorie);
    int indice = m_comboCategoria->findText(selezionataAttuale);
    m_comboCategoria->setCurrentIndex(indice >= 0 ? indice : 0);
    m_comboCategoria->blockSignals(false);
}

void MainWindow::mostraMessaggioErrore(const QString& messaggio)
{
    QMessageBox::warning(this, "Errore", messaggio);
}