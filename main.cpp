#include <QApplication>
#include <qDebug>
#include <QMimeDatabase>

#include <iostream>

#include "CrEngin.hpp"

void myMessageOutput(QtMsgType type, const QMessageLogContext& context, const QString& msg)
{
    QByteArray localMsg = msg.toLocal8Bit();
    switch (type) {
    case QtDebugMsg:
        fprintf(stdout, "Debug: %s (%s:%u, %s)\n", localMsg.constData(), context.file, context.line, context.function);
        break;
        //case QtInfoMsg:
        //    fprintf(stdout, "Info: %s (%s:%u, %s)\n", localMsg.constData(), context.file, context.line, context.function);
        //    break;
        //case QtWarningMsg:
        //    fprintf(stderr, "Warning: %s (%s:%u, %s)\n", localMsg.constData(), context.file, context.line, context.function);
        //    break;
    case QtCriticalMsg:
        fprintf(stderr, "Critical: %s (%s:%u, %s)\n", localMsg.constData(), context.file, context.line, context.function);
        break;
    case QtFatalMsg:
        fprintf(stderr, "Fatal: %s (%s:%u, %s)\n", localMsg.constData(), context.file, context.line, context.function);
        abort();
    }

    fflush(stderr);
    fflush(stdout);
}


int main(int argc, char* argv[])
{
    for (int idx = 0; idx < argc; ++idx) {
        std::cout << argc << argv[idx] << "\n";
    };

    if (argc > 1) {

        QMimeDatabase db;
        QMimeType mime = db.mimeTypeForFile(argv[1], QMimeDatabase::MatchContent);
        qDebug() << mime.name();            // Name of the MIME type ("audio/mpeg").
        qDebug() << mime.suffixes();        // Known suffixes for this MIME type ("mp3", "mpga").
        qDebug() << mime.preferredSuffix(); // Preferred suffix for this MIME type ("mp3").
    }

    QApplication a(argc, argv);
    qInstallMessageHandler(myMessageOutput);
    qDebug() << "Hello Qt 6 ..." << "\n";
    cre::CreatorEngine w{};

    w.showMaximized();

    return a.exec();
}
