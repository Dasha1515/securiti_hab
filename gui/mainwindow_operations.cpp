#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QInputDialog>
#include <QDate>
#include <QColor>
#include <QFileDialog>
#include <QTextStream>
#include <QClipboard>
#include <QApplication>
#include <QTimer>
#include <QProgressDialog>
#include <iostream>

using namespace std;

void MainWindow::addComplex()
{
    QString name = addName->text().trimmed();
    QString vendor = addVendor->text().trimmed();
    QString model = addModel->text().trimmed();
    QString ip = addIp->text().trimmed();
    QString version = addVersion->text().trimmed();
    QString status = addStatus->currentText();
    QString expDate = addExpDate->date().toString("yyyy-MM-dd");
    
    if (name.isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Name cannot be empty!");
        addName->setFocus();
        return;
    }
    
    if (ip.isEmpty()) {
        ip = "0.0.0.0";
    }
    
    try {
        string result = dbManager->addComplex(
            name.toStdString(),
            vendor.toStdString(),
            model.toStdString(),
            ip.toStdString(),
            version.toStdString(),
            status.toStdString(),
            expDate.toStdString()
        );
        
        QMessageBox::information(this, "Success", QString::fromStdString(result));
        
        int id = 0;
        if (result.find("ID:") != string::npos) {
            size_t pos = result.find("ID:") + 3;
            id = stoi(result.substr(pos));
        }
        dbManager->logAudit("admin", "ADD_COMPLEX", "complex", 
                           to_string(id),
                           "Added: " + name.toStdString());
        
        addName->clear();
        addVendor->clear();
        addModel->clear();
        addIp->clear();
        addVersion->clear();
        addStatus->setCurrentIndex(0);
        addExpDate->setDate(QDate::currentDate().addDays(30));
        
        loadComplexes();
        
    } catch (const exception &e) {
        QMessageBox::critical(this, "Database Error", 
            QString("Failed to add complex:\n%1").arg(e.what()));
    }
}

void MainWindow::updateComplexStatus()
{
    int id = editId->value();
    QString status = editStatus->currentText();
    
    if (id <= 0) {
        QMessageBox::warning(this, "Validation Error", "Please enter a valid ID!");
        editId->setFocus();
        return;
    }
    
    try {
        string result = dbManager->updateComplexStatus(id, status.toStdString());
        QMessageBox::information(this, "Success", QString::fromStdString(result));
        
        dbManager->logAudit("admin", "UPDATE_STATUS", "complex", 
                           to_string(id),
                           "New status: " + status.toStdString());
        
        loadComplexes();
        
    } catch (const exception &e) {
        QMessageBox::critical(this, "Database Error", 
            QString("Failed to update status:\n%1").arg(e.what()));
    }
}

void MainWindow::updateExpirationDate()
{
    int id = editId->value();
    QString expDate = editExpDate->date().toString("yyyy-MM-dd");
    
    if (id <= 0) {
        QMessageBox::warning(this, "Validation Error", "Please enter a valid ID!");
        editId->setFocus();
        return;
    }
    
    try {
        string result = dbManager->updateExpirationDate(id, expDate.toStdString());
        QMessageBox::information(this, "Success", QString::fromStdString(result));
        
        dbManager->logAudit("admin", "UPDATE_EXPIRATION", "complex", 
                           to_string(id),
                           "New expiration: " + expDate.toStdString());
        
        loadComplexes();
        
    } catch (const exception &e) {
        QMessageBox::critical(this, "Database Error", 
            QString("Failed to update expiration date:\n%1").arg(e.what()));
    }
}

void MainWindow::deleteComplex()
{
    int id = editId->value();
    
    if (id <= 0) {
        QMessageBox::warning(this, "Validation Error", "Please enter a valid ID!");
        editId->setFocus();
        return;
    }
    
    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "Confirm Delete",
        QString("Are you sure you want to delete complex with ID %1?\n"
               "This action cannot be undone.").arg(id),
        QMessageBox::Yes | QMessageBox::No
    );
    
    if (reply == QMessageBox::Yes) {
        try {
            string result = dbManager->deleteComplex(id);
            QMessageBox::information(this, "Success", QString::fromStdString(result));
            
            dbManager->logAudit("admin", "DELETE_COMPLEX", "complex", 
                               to_string(id),
                               "Complex deleted");
            
            loadComplexes();
            
        } catch (const exception &e) {
            QMessageBox::critical(this, "Database Error", 
                QString("Failed to delete complex:\n%1").arg(e.what()));
        }
    }
}

void MainWindow::refreshTable()
{
    loadComplexes();
}

void MainWindow::exportToCSV()
{
    QString fileName = QFileDialog::getSaveFileName(this,
        "Export to CSV",
        QString("security_complexes_%1.csv").arg(QDate::currentDate().toString("yyyy-MM-dd")),
        "CSV Files (*.csv);;All Files (*)"
    );
    
    if (fileName.isEmpty()) return;
    
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Export Error", "Cannot open file for writing!");
        return;
    }
    
    QTextStream out(&file);
    
    for (int col = 0; col < tableWidget->columnCount(); ++col) {
        out << "\"" << tableWidget->horizontalHeaderItem(col)->text() << "\"";
        if (col < tableWidget->columnCount() - 1) out << ",";
    }
    out << "\n";
    
    for (int row = 0; row < tableWidget->rowCount(); ++row) {
        for (int col = 0; col < tableWidget->columnCount(); ++col) {
            QTableWidgetItem *item = tableWidget->item(row, col);
            QString text = item ? item->text() : "";
            text.replace("\"", "\"\"");
            out << "\"" << text << "\"";
            if (col < tableWidget->columnCount() - 1) out << ",";
        }
        out << "\n";
    }
    
    file.close();
    
    dbManager->logAudit("admin", "EXPORT_CSV", "complex", "0",
                       "Exported " + to_string(tableWidget->rowCount()) + " records");
    
    QMessageBox::information(this, "Export Complete",
        QString("Successfully exported %1 records to:\n%2")
        .arg(tableWidget->rowCount())
        .arg(fileName));
}

void MainWindow::showAbout()
{
    QString aboutText = QString(
        "<h2>Security Complex Management System</h2>"
        "<h3>Version 2.0</h3>"
        "<p>Advanced system for managing security complexes with:</p>"
        "<ul>"
        "<li>PostgreSQL database backend</li>"
        "<li>Web interface access (port 8081)</li>"
        "<li>Real-time monitoring and alerts</li>"
        "<li>Expiration tracking and notifications</li>"
        "<li>Export to CSV functionality</li>"
        "<li>Audit logging system</li>"
        "</ul>"
        "<p><b>Build Information:</b></p>"
        "<ul>"
        "<li>Qt Version: %1</li>"
        "<li>Build Date: %2</li>"
        "<li>Database: PostgreSQL</li>"
        "</ul>"
        "<p>© 2024 Security Systems Ltd.</p>"
    ).arg(qVersion()).arg(__DATE__);
    
    QMessageBox::about(this, "About Security Complex System", aboutText);
}

void MainWindow::onTableDoubleClick(const QModelIndex &index)
{
    int row = index.row();
    if (row >= 0 && row < tableWidget->rowCount()) {
        QTableWidgetItem *idItem = tableWidget->item(row, 0);
        if (idItem) {
            int id = idItem->text().toInt();
            if (id > 0) {
                QTabWidget* tabWidget = findChild<QTabWidget*>();
                if (tabWidget) {
                    tabWidget->setCurrentIndex(1);
                    editId->setValue(id);
                }
            }
        }
    }
}

void MainWindow::copySelectedToClipboard()
{
    QList<QTableWidgetItem*> selected = tableWidget->selectedItems();
    if (selected.isEmpty()) return;
    
    QString text;
    int currentRow = -1;
    
    for (QTableWidgetItem *item : selected) {
        if (item->row() != currentRow) {
            if (currentRow != -1) text += "\n";
            currentRow = item->row();
        } else {
            text += "\t";
        }
        text += item->text();
    }
    
    QClipboard *clipboard = QApplication::clipboard();
    clipboard->setText(text);
    
    statusLabel->setText("Copied to clipboard");
    statusLabel->setStyleSheet("color: blue;");
    
    QTimer::singleShot(2000, this, [this]() {
        statusLabel->setText("Ready");
        statusLabel->setStyleSheet("color: green;");
    });
}

void MainWindow::addCVEManual()
{
    QString cveId = cveIdEdit->text().trimmed();
    int complexId = cveComplexIdEdit->value();
    QString severity = cveSeverityCombo->currentText();
    double cvssScore = cveCvssSpin->value();
    QString description = cveDescriptionEdit->toPlainText().trimmed();
    QString affectedVersions = cveAffectedVersionsEdit->text().trimmed();
    QString mitigation = cveMitigationEdit->toPlainText().trimmed();
    QString status = cveStatusCombo->currentText();
    QString reportedBy = cveReportedByEdit->text().trimmed();
    QString notes = cveNotesEdit->toPlainText().trimmed();
    
    if (cveId.isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "CVE ID cannot be empty!");
        cveIdEdit->setFocus();
        return;
    }
    
    if (cveId.indexOf("CVE-") != 0) {
        QMessageBox::warning(this, "Validation Error", "CVE ID must start with 'CVE-'!");
        cveIdEdit->setFocus();
        return;
    }
    
    if (description.isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Description cannot be empty!");
        cveDescriptionEdit->setFocus();
        return;
    }
    
    try {
        string result = dbManager->addCVEManual(
            cveId.toStdString(),
            complexId,
            severity.toStdString(),
            cvssScore,
            description.toStdString(),
            affectedVersions.toStdString(),
            mitigation.toStdString(),
            status.toStdString(),
            reportedBy.toStdString(),
            notes.toStdString()
        );
        
        QMessageBox::information(this, "Success", QString::fromStdString(result));
        
        dbManager->logAudit("admin", "ADD_CVE", "cve", 
                           cveId.toStdString(),
                           "Added for complex: " + to_string(complexId));
        
        loadCVEsToTable();
        
        cveIdEdit->clear();
        cveComplexIdEdit->setValue(0);
        cveSeverityCombo->setCurrentIndex(1);
        cveCvssSpin->setValue(5.0);
        cveDescriptionEdit->clear();
        cveAffectedVersionsEdit->clear();
        cveMitigationEdit->clear();
        cveStatusCombo->setCurrentIndex(0);
        cveReportedByEdit->setText("manual");
        cveNotesEdit->clear();
        
    } catch (const exception &e) {
        QMessageBox::critical(this, "Database Error", 
            QString("Failed to add CVE:\n%1").arg(e.what()));
    }
}

void MainWindow::viewAllCVEs()
{
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("All CVE Vulnerabilities");
    msgBox.setTextFormat(Qt::RichText);
    msgBox.setIcon(QMessageBox::Information);
    
    try {
        string result = dbManager->getAllCVEs();
        msgBox.setText(QString::fromStdString(result));
    } catch (const exception &e) {
        msgBox.setText(QString("Failed to get CVE data:\n%1").arg(e.what()));
        msgBox.setIcon(QMessageBox::Critical);
    }
    
    msgBox.exec();
}

void MainWindow::viewCriticalCVEs()
{
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("Critical CVE Vulnerabilities");
    msgBox.setTextFormat(Qt::RichText);
    msgBox.setIcon(QMessageBox::Warning);
    
    try {
        string result = dbManager->getCriticalCVEs();
        msgBox.setText(QString::fromStdString(result));
    } catch (const exception &e) {
        msgBox.setText(QString("Failed to get critical CVE data:\n%1").arg(e.what()));
        msgBox.setIcon(QMessageBox::Critical);
    }
    
    msgBox.exec();
}

void MainWindow::showCVEForComplex()
{
    bool ok;
    int complexId = QInputDialog::getInt(this, "View CVE for Complex",
                                        "Enter Complex ID:", 0, 0, 999999, 1, &ok);
    
    if (!ok || complexId <= 0) {
        return;
    }
    
    QMessageBox msgBox(this);
    msgBox.setWindowTitle(QString("CVE for Complex ID %1").arg(complexId));
    msgBox.setTextFormat(Qt::RichText);
    msgBox.setIcon(QMessageBox::Information);
    
    try {
        string result = dbManager->getCVEsByComplex(complexId);
        msgBox.setText(QString::fromStdString(result));
    } catch (const exception &e) {
        msgBox.setText(QString("Failed to get CVE data for complex:\n%1").arg(e.what()));
        msgBox.setIcon(QMessageBox::Critical);
    }
    
    msgBox.exec();
}
