QT += core gui widgets

CONFIG += c++17
TARGET = AgendaApp
TEMPLATE = app

# Warning utili in fase di sviluppo
QMAKE_CXXFLAGS += -Wall -Wextra

INCLUDEPATH += \
    src/model \
    src/view \
    src/controller

SOURCES += \
    src/main.cpp \
    src/model/attivita.cpp \
    src/model/evento.cpp \
    src/model/scadenza.cpp \
    src/model/promemoria.cpp \
    src/model/categoria.cpp \
    src/model/agenda_model.cpp \
    src/view/main_window.cpp \
    src/view/calendar_widget.cpp \
    src/view/day_popup.cpp \
    src/view/riepilogo_visitor.cpp \
    src/view/vista_dettaglio_visitor.cpp \
    src/view/form_modifica_visitor.cpp \
    src/view/aggiorna_da_form_visitor.cpp \
    src/controller/agenda_controller.cpp \
    src/model/serializza_json_visitor.cpp

HEADERS += \
    src/model/attivita.h \
    src/model/evento.h \
    src/model/scadenza.h \
    src/model/promemoria.h \
    src/model/categoria.h \
    src/model/attivita_visitor.h \
    src/model/agenda_model.h \
    src/model/serializza_json_visitor.h \
    src/view/main_window.h \
    src/view/calendar_widget.h \
    src/view/day_popup.h \
    src/view/riepilogo_visitor.h \
    src/view/vista_dettaglio_visitor.h \
    src/view/form_modifica_visitor.h \
    src/view/aggiorna_da_form_visitor.h \
    src/view/form_widgets.h \
    src/controller/agenda_controller.h

# Icone/risorse
# RESOURCES += resources.qrc

DESTDIR = $$PWD/build
OBJECTS_DIR = $$PWD/build/obj
MOC_DIR = $$PWD/build/moc