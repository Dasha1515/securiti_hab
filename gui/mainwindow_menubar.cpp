#include "mainwindow.h"
#include "ui_mainwindow.h"

using namespace std;

void MainWindow::setupMenuBar()
{
    QMenuBar *menuBar = new QMenuBar(this);
    
    QMenu *fileMenu = menuBar->addMenu("&File");
    QAction *exportAction = fileMenu->addAction("&Export to CSV...");
    fileMenu->addSeparator();
    QAction *exitAction = fileMenu->addAction("E&xit");
    
    QMenu *viewMenu = menuBar->addMenu("&View");
    QAction *refreshAction = viewMenu->addAction("&Refresh");
    QAction *toggleWebAction = viewMenu->addAction("&Toggle Web Server");
    
    QMenu *toolsMenu = menuBar->addMenu("&Tools");
    QAction *checkExpiringAction = toolsMenu->addAction("Check &Expiring");
    
    QMenu *helpMenu = menuBar->addMenu("&Help");
    QAction *aboutAction = helpMenu->addAction("&About");
    
    setMenuBar(menuBar);
    
    connect(exportAction, &QAction::triggered, this, &MainWindow::exportToCSV);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);
    connect(refreshAction, &QAction::triggered, this, &MainWindow::refreshTable);
    connect(toggleWebAction, &QAction::triggered, this, [this]() {
        if (webServerEnabled) stopWebServer(); else startWebServer();
    });
    connect(checkExpiringAction, &QAction::triggered, this, &MainWindow::showExpiringComplexes);
    connect(aboutAction, &QAction::triggered, this, &MainWindow::showAbout);
}

void MainWindow::setupToolBar()
{
    QToolBar *toolBar = addToolBar("Main Toolbar");
    
    QAction *refreshAction = toolBar->addAction("Refresh");
    
    toolBar->addSeparator();
    
    QAction *startWebAction = toolBar->addAction("Start Web");
    QAction *stopWebAction = toolBar->addAction("Stop Web");
    
    toolBar->addSeparator();
    
    QAction *exportAction = toolBar->addAction("Export");
    
    connect(refreshAction, &QAction::triggered, this, &MainWindow::refreshTable);
    connect(startWebAction, &QAction::triggered, this, &MainWindow::startWebServer);
    connect(stopWebAction, &QAction::triggered, this, &MainWindow::stopWebServer);
    connect(exportAction, &QAction::triggered, this, &MainWindow::exportToCSV);
}

void MainWindow::setupStatusBar()
{
    QStatusBar *statusBar = new QStatusBar();
    
    statusLabel = new QLabel("Ready");
    webStatusLabel = new QLabel("Web: OFF");
    recordCountLabel = new QLabel("Records: 0");
    
    statusLabel->setStyleSheet("color: green; padding: 5px;");
    webStatusLabel->setStyleSheet("color: red; padding: 5px;");
    recordCountLabel->setStyleSheet("padding: 5px;");
    
    statusBar->addWidget(statusLabel, 1);
    statusBar->addPermanentWidget(webStatusLabel);
    statusBar->addPermanentWidget(recordCountLabel);
    
    setStatusBar(statusBar);
}

void MainWindow::setupTrayIcon()
{
    trayIcon = new QSystemTrayIcon(this);
    
    if (trayIcon->isSystemTrayAvailable()) {
        trayIcon->setIcon(QIcon::fromTheme("applications-internet"));
        
        trayMenu = new QMenu(this);
        
        QAction *showAction = trayMenu->addAction("Show");
        QAction *hideAction = trayMenu->addAction("Hide");
        trayMenu->addSeparator();
        QAction *webAction = trayMenu->addAction("Web Server: OFF");
        trayMenu->addSeparator();
        QAction *quitAction = trayMenu->addAction("Quit");
        
        connect(showAction, &QAction::triggered, this, &QWidget::show);
        connect(hideAction, &QAction::triggered, this, &QWidget::hide);
        connect(webAction, &QAction::triggered, this, &MainWindow::toggleTray);
        connect(quitAction, &QAction::triggered, qApp, &QCoreApplication::quit);
        
        trayIcon->setContextMenu(trayMenu);
        trayIcon->setToolTip("Security Complex System");
        trayIcon->show();
        
        connect(trayIcon, &QSystemTrayIcon::activated, this, 
                [this](QSystemTrayIcon::ActivationReason reason) {
            if (reason == QSystemTrayIcon::DoubleClick) {
                if (isVisible()) hide(); else show();
            }
        });
    }
}
