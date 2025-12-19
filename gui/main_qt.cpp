#include <QApplication>
#include <QStyleFactory>
#include <QMessageBox>
#include <QCommandLineParser>
#include <QTextStream>
#include "mainwindow.h"
#include "../core/config.h"
#include <iostream>
#include <string>

using namespace std;

int main(int argc, char *argv[])
{
    bool useQt = false;
    
    for (int i = 1; i < argc; i++) {
        QString arg = argv[i];
        if (arg == "--qt" || arg == "-q") {
            useQt = true;
        } else if (arg == "--help" || arg == "-h") {
            std::cout << "Security Complex Management System\n\n";
            std::cout << "Usage:\n";
            std::cout << "  " << argv[0] << " [options]\n\n";
            std::cout << "Options:\n";
            std::cout << "  --qt, -q     Launch with Qt GUI interface\n";
            std::cout << "  --help, -h   Show this help message\n\n";
            std::cout << "Examples:\n";
            std::cout << "  " << argv[0] << " --qt     # Launch with GUI + Web interface\n";
            std::cout << "  " << argv[0] << "          # Console mode (server/client)\n";
            return 0;
        }
    }
    
    if (useQt) {
        QApplication app(argc, argv);
        app.setStyle(QStyleFactory::create("Fusion"));
        app.setApplicationName("Security Complex System");
        app.setApplicationVersion("2.0");
        
        MainWindow mainWindow;
        mainWindow.show();
        
        return app.exec();
    } 
}
