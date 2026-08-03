#ifndef ATTIVITA_VISITOR_H
#define ATTIVITA_VISITOR_H

class Evento;
class Scadenza;
class Promemoria;

class AttivitaVisitor {
public:
    virtual ~AttivitaVisitor() = default;
    virtual void visita(Evento& e) = 0;
    virtual void visita(Scadenza& s) = 0;
    virtual void visita(Promemoria& p) = 0;
};

// versione const, per i visitor read only
class AttivitaVisitorConst {
public:
    virtual ~AttivitaVisitorConst() = default;
    virtual void visita(const Evento& e) = 0;
    virtual void visita(const Scadenza& s) = 0;
    virtual void visita(const Promemoria& p) = 0;
};

#endif