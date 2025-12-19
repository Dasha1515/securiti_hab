#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDesktopServices>
#include <QUrl>
#include <QMessageBox>

using namespace std;

void MainWindow::startWebServer()
{
    if (!webServer) {
        webServer = new WebServer(this);
        connect(webServer, &WebServer::serverStarted, this, &MainWindow::onWebServerStarted);
        connect(webServer, &WebServer::serverError, this, &MainWindow::onWebServerError);
    }
    
    int port = webPortSpinBox->value();
    if (webServer->start(port)) {
        webServerEnabled = true;
        webStatusLabel->setText("Web: ON");
        webStatusLabel->setStyleSheet("color: green;");
        startWebButton->setEnabled(false);
        stopWebButton->setEnabled(true);
        webUrlLabel->setText(QString("http://localhost:%1").arg(port));
    }
}

void MainWindow::stopWebServer()
{
    if (webServer) {
        webServer->stop();
        webServerEnabled = false;
        webStatusLabel->setText("Web: OFF");
        webStatusLabel->setStyleSheet("color: red;");
        startWebButton->setEnabled(true);
        stopWebButton->setEnabled(false);
    }
}

void MainWindow::openWebBrowser()
{
    int port = webPortSpinBox->value();
    QDesktopServices::openUrl(QUrl(QString("http://localhost:%1").arg(port)));
}

void MainWindow::onWebServerStarted(int port)
{
    statusLabel->setText(QString("Web server started on port %1").arg(port));
    statusLabel->setStyleSheet("color: blue;");
    
    if (trayMenu && trayMenu->actions().size() > 2) {
        trayMenu->actions().at(2)->setText("Web Server: ON");
    }
}

void MainWindow::onWebServerError(const QString &error)
{
    stopWebServer();
}

void MainWindow::toggleTray()
{
    if (webServerEnabled) {
        stopWebServer();
    } else {
        startWebServer();
    }
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (trayIcon && trayIcon->isVisible()) {
        hide();
        event->ignore();
        
        trayIcon->showMessage(
            "Security Complex System",
            "Application minimized to tray. Double-click to restore.",
            QSystemTrayIcon::Information,
            3000
        );
    } else {
        event->accept();
    }
}

#include "../webserver/webserver.h"
