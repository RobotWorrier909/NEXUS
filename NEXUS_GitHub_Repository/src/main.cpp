#include <QApplication>
#include <QTimer>
#include <QCursor>
#include "nexuswidget.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationName("NEXUS");

    NexusWidget nexus;
    nexus.show();

    QTimer frameTimer;
    frameTimer.setTimerType(Qt::PreciseTimer);
    frameTimer.setInterval(16); // ~60 Hz
    QObject::connect(&frameTimer, &QTimer::timeout, [&nexus]() {
        nexus.step(QCursor::pos());
        nexus.update();
    });
    frameTimer.start();

    return app.exec();
}
