#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "../core/constants.h"
#include "../core/config.h"
#include <iostream>
#include <QFileDialog>
#include <QTextStream>
#include <QFile>
#include <QDate>
#include <QColor>
#include <QMessageBox>
#include <QTimer>

using namespace std;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , dbManager(new DatabaseManager())
    , webServer(nullptr)
    , refreshTimer(new QTimer(this))
    , trayIcon(nullptr)
    , trayMenu(nullptr)
    , webServerEnabled(false)
{
    ui->setupUi(this);
    
    setWindowTitle("Security Complex Management System v2.0");
    resize(1200, 700);
    
    string conninfo = "host=" + string(Config::DB_HOST) + 
                      " port=" + to_string(Config::DB_PORT) + 
                      " dbname=" + string(Config::DB_NAME) + 
                      " user=" + string(Config::DB_USER) + 
                      " password=" + string(Config::DB_PASSWORD);
    
    if (!dbManager->connect(conninfo)) {
        QMessageBox::critical(this, "Database Error", 
            QString("Failed to connect to database!\n\n"
                   "Please check:\n"
                   "1. PostgreSQL is running\n"
                   "2. Database '%1' exists\n"
                   "3. Credentials in config.h are correct\n\n"
                   "Connection string:\n%2")
                   .arg(Config::DB_NAME)
                   .arg(QString::fromStdString(conninfo)));
    } else {
        dbManager->createTables();
        dbManager->createUsersTable();
        dbManager->createAuditTable();
        dbManager->logAudit("system", "SYSTEM_START", "system", "0", 
                           "Application started v2.0");
    }
    
    setupUI();
    setupConnections();
    setupMenuBar();
    setupToolBar();
    setupStatusBar();
    setupTrayIcon();
    
    refreshTimer->start(30000);
    connect(refreshTimer, &QTimer::timeout, this, &MainWindow::refreshTable);
    
    loadComplexes();
    loadCVEsToTable();
    
    QTimer::singleShot(1000, this, &MainWindow::refreshAuditTable);
}

MainWindow::~MainWindow()
{
    if (dbManager) {
        dbManager->logAudit("system", "SYSTEM_SHUTDOWN", "system", "0", 
                           "Application closed");
    }
    
    stopWebServer();
    delete ui;
    delete dbManager;
    if (webServer) delete webServer;
    if (trayIcon) {
        trayIcon->hide();
        delete trayIcon;
    }
    if (trayMenu) delete trayMenu;
}

void MainWindow::loadCVEsToTable()
{
    try {
        string result = dbManager->getAllCVEs();
        QString data = QString::fromStdString(result);
        QStringList lines = data.split('\n');
        
        if (cveTableWidget) {
            cveTableWidget->setRowCount(0);
        }
        
        int row = 0;
        bool inRecord = false;
        QString currentId, currentCveId, currentSeverity, currentCvss;
        QString currentDescription, currentStatus, currentDiscoveredDate;
        
        for (const QString &line : lines) {
            QString trimmed = line.trimmed();
            
            if (trimmed.isEmpty() || trimmed.contains("===") || 
                trimmed.contains("Всего уязвимостей:") || trimmed.contains("СПИСОК")) {
                continue;
            }
            
            if (trimmed.startsWith("ID:") && trimmed.contains("|")) {
                if (inRecord && !currentId.isEmpty() && cveTableWidget) {
                    cveTableWidget->insertRow(row);
                    cveTableWidget->setItem(row, 0, new QTableWidgetItem(currentId));
                    cveTableWidget->setItem(row, 1, new QTableWidgetItem(currentCveId));
                    cveTableWidget->setItem(row, 2, new QTableWidgetItem(currentSeverity));
                    cveTableWidget->setItem(row, 3, new QTableWidgetItem(currentCvss));
                    
                    QString shortDesc = currentDescription;
                    if (shortDesc.length() > 50) {
                        shortDesc = shortDesc.left(47) + "...";
                    }
                    cveTableWidget->setItem(row, 4, new QTableWidgetItem(shortDesc));
                    
                    cveTableWidget->setItem(row, 5, new QTableWidgetItem(currentStatus));
                    cveTableWidget->setItem(row, 6, new QTableWidgetItem(currentDiscoveredDate));
                    
                    QTableWidgetItem *severityItem = cveTableWidget->item(row, 2);
                    if (severityItem) {
                        QString severity = severityItem->text().toLower();
                        if (severity == "critical") {
                            severityItem->setBackground(QColor(255, 200, 200));
                            severityItem->setForeground(Qt::red);
                        } else if (severity == "high") {
                            severityItem->setBackground(QColor(255, 220, 200));
                            severityItem->setForeground(QColor(255, 140, 0));
                        } else if (severity == "medium") {
                            severityItem->setBackground(QColor(255, 255, 200));
                            severityItem->setForeground(QColor(255, 200, 0));
                        } else if (severity == "low") {
                            severityItem->setBackground(QColor(200, 255, 200));
                            severityItem->setForeground(QColor(0, 150, 0));
                        }
                    }
                    
                    QTableWidgetItem *statusItem = cveTableWidget->item(row, 5);
                    if (statusItem) {
                        QString status = statusItem->text().toLower();
                        if (status == "open") {
                            statusItem->setBackground(QColor(255, 200, 200));
                            statusItem->setForeground(Qt::red);
                        } else if (status == "in_progress") {
                            statusItem->setBackground(QColor(200, 220, 255));
                            statusItem->setForeground(Qt::blue);
                        } else if (status == "mitigated") {
                            statusItem->setBackground(QColor(200, 255, 200));
                            statusItem->setForeground(QColor(0, 150, 0));
                        } else if (status == "false_positive") {
                            statusItem->setBackground(QColor(240, 240, 240));
                            statusItem->setForeground(QColor(100, 100, 100));
                        }
                    }
                    
                    row++;
                }
                
                inRecord = true;
                currentId = "";
                currentCveId = "";
                currentSeverity = "";
                currentCvss = "";
                currentDescription = "";
                currentStatus = "";
                currentDiscoveredDate = "";
                
                QStringList parts = trimmed.split(" | ");
                for (const QString &part : parts) {
                    QString cleanPart = part.trimmed();
                    if (cleanPart.startsWith("ID:")) {
                        currentId = cleanPart.mid(3).trimmed();
                    } else if (cleanPart.contains("CVE-")) {
                        QStringList words = cleanPart.split(' ');
                        for (const QString &word : words) {
                            if (word.contains("CVE-")) {
                                currentCveId = word;
                                break;
                            }
                        }
                    } else if (cleanPart.startsWith("Серьезность:")) {
                        currentSeverity = cleanPart.mid(12).trimmed();
                    } else if (cleanPart.startsWith("CVSS:")) {
                        currentCvss = cleanPart.mid(5).trimmed();
                    }
                }
            }
            else if (inRecord) {
                if (trimmed.startsWith("Описание:")) {
                    currentDescription = trimmed.mid(9).trimmed();
                } else if (trimmed.startsWith("Статус:")) {
                    QString statusPart = trimmed.mid(7).trimmed();
                    currentStatus = statusPart.section('|', 0, 0).trimmed();
                } else if (trimmed.startsWith("Обнаружена:")) {
                    QString datePart = trimmed.mid(11).trimmed();
                    currentDiscoveredDate = datePart.section('|', 0, 0).trimmed();
                }
            }
        }
        
        if (inRecord && !currentId.isEmpty() && cveTableWidget) {
            cveTableWidget->insertRow(row);
            cveTableWidget->setItem(row, 0, new QTableWidgetItem(currentId));
            cveTableWidget->setItem(row, 1, new QTableWidgetItem(currentCveId));
            cveTableWidget->setItem(row, 2, new QTableWidgetItem(currentSeverity));
            cveTableWidget->setItem(row, 3, new QTableWidgetItem(currentCvss));
            
            QString shortDesc = currentDescription;
            if (shortDesc.length() > 50) {
                shortDesc = shortDesc.left(47) + "...";
            }
            cveTableWidget->setItem(row, 4, new QTableWidgetItem(shortDesc));
            
            cveTableWidget->setItem(row, 5, new QTableWidgetItem(currentStatus));
            cveTableWidget->setItem(row, 6, new QTableWidgetItem(currentDiscoveredDate));
        }
        
        dbManager->logAudit("system", "LOAD_CVE_TABLE", "cve", QString::number(row).toStdString(),
                           QString("Loaded %1 CVE records").arg(row).toStdString());
        
    } catch (const exception &e) {
        QMessageBox::warning(this, "CVE Load Error", 
            QString("Failed to load CVE data:\n%1").arg(e.what()));
    }
}

void MainWindow::refreshCVETable()
{
    loadCVEsToTable();
    statusLabel->setText("CVE table refreshed");
    statusLabel->setStyleSheet("color: blue;");
}

void MainWindow::showAuditLogs()
{
    refreshAuditTable();
}

void MainWindow::refreshAuditTable()
{
    try {
        string result = dbManager->getAuditLogs(100);
        if (auditTextEdit) {
            auditTextEdit->setPlainText(QString::fromStdString(result));
            
            QTextDocument *doc = auditTextEdit->document();
            QTextCursor cursor(doc);
            
            QTextCharFormat defaultFormat;
            cursor.select(QTextCursor::Document);
            cursor.setCharFormat(defaultFormat);
            
            QTextCharFormat addFormat;
            addFormat.setForeground(Qt::darkGreen);
            addFormat.setFontWeight(QFont::Bold);
            
            QTextCharFormat deleteFormat;
            deleteFormat.setForeground(Qt::darkRed);
            deleteFormat.setFontWeight(QFont::Bold);
            
            QTextCharFormat updateFormat;
            updateFormat.setForeground(Qt::darkBlue);
            updateFormat.setFontWeight(QFont::Bold);
            
            QTextCharFormat loginFormat;
            loginFormat.setForeground(Qt::darkMagenta);
            loginFormat.setFontWeight(QFont::Bold);
            
            QTextCharFormat systemFormat;
            systemFormat.setForeground(Qt::darkGray);
            systemFormat.setFontWeight(QFont::Bold);
            
            cursor.movePosition(QTextCursor::Start);
            while (!cursor.atEnd()) {
                cursor.movePosition(QTextCursor::StartOfLine);
                cursor.movePosition(QTextCursor::EndOfLine, QTextCursor::KeepAnchor);
                QString line = cursor.selectedText();
                
                if (line.contains("Действие: ADD") || line.contains("Действие: CREATE")) {
                    cursor.mergeCharFormat(addFormat);
                } else if (line.contains("Действие: DELETE") || line.contains("Действие: REMOVE")) {
                    cursor.mergeCharFormat(deleteFormat);
                } else if (line.contains("Действие: UPDATE") || line.contains("Действие: MODIFY")) {
                    cursor.mergeCharFormat(updateFormat);
                } else if (line.contains("Действие: LOGIN") || line.contains("Действие: REGISTER")) {
                    cursor.mergeCharFormat(loginFormat);
                } else if (line.contains("Действие: SYSTEM")) {
                    cursor.mergeCharFormat(systemFormat);
                }
                
                cursor.movePosition(QTextCursor::Down);
            }
        }
        
        statusLabel->setText("Аудит обновлен");
        QTimer::singleShot(2000, this, [this]() {
            statusLabel->setText("Готов");
        });
        
    } catch (const exception &e) {
        QMessageBox::warning(this, "Audit Error", 
            QString("Failed to load audit logs:\n%1").arg(e.what()));
    }
}

void MainWindow::exportAuditLogs()
{
    QString fileName = QFileDialog::getSaveFileName(this,
        "Export Audit Logs",
        QString("audit_log_%1.txt").arg(QDate::currentDate().toString("yyyy-MM-dd")),
        "Text Files (*.txt);;CSV Files (*.csv);;All Files (*)"
    );
    
    if (fileName.isEmpty()) return;
    
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Export Error", "Cannot open file for writing!");
        return;
    }
    
    QTextStream out(&file);
    
    try {
        string result = dbManager->getAuditLogs(1000);
        
        if (fileName.endsWith(".csv", Qt::CaseInsensitive)) {
            QString data = QString::fromStdString(result);
            QStringList lines = data.split('\n');
            
            out << "Timestamp;Username;IP;Action;EntityType;EntityID;Details\n";
            
            for (const QString &line : lines) {
                if (line.contains("Время:") || line.contains("Пользователь:")) {
                    QStringList parts = line.split("  ");
                    if (parts.size() >= 2) {
                        QString value = parts[1].trimmed();
                        out << value << ";";
                    }
                } else if (line.contains("------------------------------------")) {
                    out << "\n";
                }
            }
        } else {
            out << QString::fromStdString(result);
        }
        
        file.close();
        
        dbManager->logAudit("admin", "EXPORT_AUDIT", "audit", "0",
                           "Exported to: " + fileName.toStdString());
        
        QMessageBox::information(this, "Export Complete",
            QString("Audit logs exported to:\n%1").arg(fileName));
            
    } catch (const exception &e) {
        QMessageBox::warning(this, "Export Error", 
            QString("Failed to export audit logs:\n%1").arg(e.what()));
    }
}

void MainWindow::loadComplexes()
{
    try {
        string result = dbManager->getAllComplexes();
        QString data = QString::fromStdString(result);
        QStringList lines = data.split('\n');
        
        if (tableWidget) {
            tableWidget->setRowCount(0);
        }
        
        int row = 0;
        QString currentId, currentName, currentVendor, currentModel;
        QString currentIp, currentVersion, currentStatus, currentExpiration;
        bool inRecord = false;
        
        for (const QString &line : lines) {
            QString trimmed = line.trimmed();
            
            if (trimmed.isEmpty() || trimmed.contains("===") || 
                trimmed.contains("Всего комплексов:")) {
                continue;
            }
            
            if (trimmed.startsWith("ID:")) {
                if (inRecord && !currentId.isEmpty() && tableWidget) {
                    tableWidget->insertRow(row);
                    tableWidget->setItem(row, 0, new QTableWidgetItem(currentId));
                    tableWidget->setItem(row, 1, new QTableWidgetItem(currentName));
                    tableWidget->setItem(row, 2, new QTableWidgetItem(currentVendor));
                    tableWidget->setItem(row, 3, new QTableWidgetItem(currentModel));
                    tableWidget->setItem(row, 4, new QTableWidgetItem(currentIp));
                    tableWidget->setItem(row, 5, new QTableWidgetItem(currentVersion));
                    tableWidget->setItem(row, 6, new QTableWidgetItem(currentStatus));
                    tableWidget->setItem(row, 7, new QTableWidgetItem(currentExpiration));
                    
                    QTableWidgetItem *statusItem = tableWidget->item(row, 6);
                    if (statusItem) {
                        QString status = statusItem->text().toLower();
                        if (status == "active" || status == "активен") {
                            statusItem->setBackground(QColor(220, 255, 220));
                            statusItem->setForeground(Qt::darkGreen);
                        } else if (status == "inactive" || status == "неактивен") {
                            statusItem->setBackground(QColor(255, 220, 220));
                            statusItem->setForeground(Qt::darkRed);
                        } else if (status == "maintenance") {
                            statusItem->setBackground(QColor(255, 255, 200));
                            statusItem->setForeground(QColor(255, 140, 0));
                        }
                    }
                    
                    QTableWidgetItem *dateItem = tableWidget->item(row, 7);
                    if (dateItem && !dateItem->text().isEmpty() && 
                        dateItem->text() != "не указано") {
                        QDate expDate = QDate::fromString(dateItem->text(), "yyyy-MM-dd");
                        if (expDate.isValid()) {
                            int daysLeft = QDate::currentDate().daysTo(expDate);
                            if (daysLeft < 0) {
                                dateItem->setBackground(QColor(255, 200, 200));
                                dateItem->setForeground(Qt::red);
                            } else if (daysLeft <= 7) {
                                dateItem->setBackground(QColor(255, 255, 200));
                                dateItem->setForeground(QColor(255, 140, 0));
                            }
                        }
                    }
                    
                    row++;
                }
                
                inRecord = true;
                currentId = trimmed.mid(3).trimmed();
                currentName = currentVendor = currentModel = currentIp = "";
                currentVersion = currentStatus = currentExpiration = "";
            }
            else if (inRecord) {
                if (trimmed.startsWith("Название:")) {
                    currentName = trimmed.mid(9).trimmed();
                } else if (trimmed.startsWith("Производитель:")) {
                    currentVendor = trimmed.mid(14).trimmed();
                } else if (trimmed.startsWith("Модель:")) {
                    currentModel = trimmed.mid(7).trimmed();
                } else if (trimmed.startsWith("IP:")) {
                    currentIp = trimmed.mid(3).trimmed();
                } else if (trimmed.startsWith("Версия:")) {
                    currentVersion = trimmed.mid(7).trimmed();
                } else if (trimmed.startsWith("Статус:")) {
                    currentStatus = trimmed.mid(7).trimmed();
                } else if (trimmed.startsWith("Истекает:")) {
                    QString exp = trimmed.mid(9).trimmed();
                    if (exp.contains("(")) {
                        currentExpiration = exp.section("(", 0, 0).trimmed();
                    } else {
                        currentExpiration = exp;
                    }
                }
            }
        }
        
        if (inRecord && !currentId.isEmpty() && tableWidget) {
            tableWidget->insertRow(row);
            tableWidget->setItem(row, 0, new QTableWidgetItem(currentId));
            tableWidget->setItem(row, 1, new QTableWidgetItem(currentName));
            tableWidget->setItem(row, 2, new QTableWidgetItem(currentVendor));
            tableWidget->setItem(row, 3, new QTableWidgetItem(currentModel));
            tableWidget->setItem(row, 4, new QTableWidgetItem(currentIp));
            tableWidget->setItem(row, 5, new QTableWidgetItem(currentVersion));
            tableWidget->setItem(row, 6, new QTableWidgetItem(currentStatus));
            tableWidget->setItem(row, 7, new QTableWidgetItem(currentExpiration));
        }
        
        if (recordCountLabel) {
            recordCountLabel->setText(QString("Записей: %1").arg(row));
        }
        
        dbManager->logAudit("system", "LOAD_COMPLEXES", "complex", QString::number(row).toStdString(),
                           QString("Loaded %1 complexes").arg(row).toStdString());
        
    } catch (const exception &e) {
        QMessageBox::critical(this, "Database Error", 
            QString("Failed to load complexes:\n%1").arg(e.what()));
    }
}

void MainWindow::searchComplexes()
{
    QString searchTerm = searchEdit->text().trimmed();
    
    if (searchTerm.isEmpty()) {
        loadComplexes();
        return;
    }
    
    try {
        string result = dbManager->searchComplexes(searchTerm.toStdString());
        QString data = QString::fromStdString(result);
        
        dbManager->logAudit("user", "SEARCH_COMPLEXES", "complex", "0",
                           "Search term: " + searchTerm.toStdString());
        
        QMessageBox msgBox(this);
        msgBox.setWindowTitle("Search Results");
        msgBox.setTextFormat(Qt::PlainText);
        msgBox.setText(data);
        msgBox.exec();
        
    } catch (const exception &e) {
        QMessageBox::warning(this, "Search Error", 
            QString("Search failed:\n%1").arg(e.what()));
    }
}

void MainWindow::showExpiringComplexes()
{
    try {
        string result = dbManager->getExpiringComplexes(30);
        QString data = QString::fromStdString(result);
        
        dbManager->logAudit("user", "CHECK_EXPIRING", "complex", "0",
                           "Checked expiring complexes (30 days)");
        
        QMessageBox msgBox(this);
        msgBox.setWindowTitle("Expiring Complexes (30 days)");
        msgBox.setTextFormat(Qt::PlainText);
        msgBox.setText(data);
        msgBox.exec();
        
    } catch (const exception &e) {
        QMessageBox::warning(this, "Error", 
            QString("Failed to get expiring complexes:\n%1").arg(e.what()));
    }
}

void MainWindow::searchAuditLogs()
{
    if (!auditSearchEdit || !auditTextEdit) return;
    
    QString searchTerm = auditSearchEdit->text().trimmed();
    
    if (searchTerm.isEmpty()) {
        refreshAuditTable();
        return;
    }
    
    QString currentText = auditTextEdit->toPlainText();
    QStringList lines = currentText.split('\n');
    QString filteredText;
    
    for (const QString &line : lines) {
        if (line.contains(searchTerm, Qt::CaseInsensitive)) {
            filteredText += line + "\n";
        }
    }
    
    if (filteredText.isEmpty()) {
        auditTextEdit->setPlainText("Ничего не найдено по запросу: \"" + searchTerm + "\"");
    } else {
        auditTextEdit->setPlainText(filteredText);
        
        QTextDocument *doc = auditTextEdit->document();
        QTextCursor cursor(doc);
        QTextCharFormat highlightFormat;
        highlightFormat.setBackground(QColor(255, 255, 200));
        highlightFormat.setForeground(Qt::black);
        
        cursor.movePosition(QTextCursor::Start);
        while (!cursor.atEnd()) {
            cursor = doc->find(searchTerm, cursor, QTextDocument::FindCaseSensitively);
            if (!cursor.isNull()) {
                cursor.mergeCharFormat(highlightFormat);
            }
        }
    }
}
