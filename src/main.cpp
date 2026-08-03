#include <QApplication>
#include "agenda_model.h"
#include "main_window.h"
#include "agenda_controller.h"

int main(int argc, char *argv[])
{
    // For environments without proper GPU / GL drivers (e.g., Docker Ubuntu),
    // prefer software OpenGL to avoid libEGL / MESA / ZINK errors.
    QCoreApplication::setAttribute(Qt::AA_UseSoftwareOpenGL);
    #if defined(Q_OS_LINUX)
    qputenv("QT_QPA_PLATFORM", "xcb"); 
    #endif
    QApplication app(argc, argv);

    QApplication::setApplicationName("Agenda");
    AgendaModel model;
    MainWindow finestra;

    // Il controller collega model e view; possiede la logica applicativa
    AgendaController controller(model, finestra);

    finestra.show();

    return app.exec();
}