#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QClipboard>
#include <QTimer>
#include <QShortcut>

using namespace std;

void MainWindow::setupConnections()
{
    connect(searchButton, &QPushButton::clicked, this, &MainWindow::searchComplexes);
    connect(refreshButton, &QPushButton::clicked, this, &MainWindow::refreshTable);
    connect(expiringButton, &QPushButton::clicked, this, &MainWindow::showExpiringComplexes);
    connect(searchEdit, &QLineEdit::returnPressed, this, &MainWindow::searchComplexes);
    
    connect(addButton, &QPushButton::clicked, this, &MainWindow::addComplex);
    
    connect(updateStatusButton, &QPushButton::clicked, this, &MainWindow::updateComplexStatus);
    connect(updateDateButton, &QPushButton::clicked, this, &MainWindow::updateExpirationDate);
    connect(deleteButton, &QPushButton::clicked, this, &MainWindow::deleteComplex);
    
    connect(startWebButton, &QPushButton::clicked, this, &MainWindow::startWebServer);
    connect(stopWebButton, &QPushButton::clicked, this, &MainWindow::stopWebServer);
    connect(openBrowserButton, &QPushButton::clicked, this, &MainWindow::openWebBrowser);
    
    connect(addCveButton, &QPushButton::clicked, this, &MainWindow::addCVEManual);
    connect(viewCvesButton, &QPushButton::clicked, this, &MainWindow::loadCVEsToTable);
    connect(viewCriticalCvesButton, &QPushButton::clicked, this, &MainWindow::viewCriticalCVEs);
    connect(viewByComplexButton, &QPushButton::clicked, this, &MainWindow::showCVEForComplex);
    
    if (refreshAuditButton) {
        connect(refreshAuditButton, &QPushButton::clicked, this, &MainWindow::refreshAuditTable);
    }
    
    if (exportAuditButton) {
        connect(exportAuditButton, &QPushButton::clicked, this, &MainWindow::exportAuditLogs);
    }
    
    if (clearAuditButton) {
        connect(clearAuditButton, &QPushButton::clicked, this, [this]() {
            if (auditTextEdit) {
                auditTextEdit->clear();
            }
        });
    }
    
    if (searchAuditButton && auditSearchEdit) {
        connect(searchAuditButton, &QPushButton::clicked, this, [this]() {
            QString searchTerm = auditSearchEdit->text().trimmed();
            if (searchTerm.isEmpty()) {
                refreshAuditTable();
                return;
            }
            
            if (!auditTextEdit) return;
            
            QString currentText = auditTextEdit->toPlainText();
            QStringList lines = currentText.split('\n');
            QString filteredText;
            
            for (const QString &line : lines) {
                if (line.contains(searchTerm, Qt::CaseInsensitive)) {
                    filteredText += line + "\n";
                }
            }
            
            if (filteredText.isEmpty()) {
                filteredText = "По запросу '" + searchTerm + "' ничего не найдено.\n";
            }
            
            auditTextEdit->setPlainText(filteredText);
        });
    }
    
    if (auditSearchEdit && searchAuditButton) {
        connect(auditSearchEdit, &QLineEdit::returnPressed, searchAuditButton, &QPushButton::click);
    }
    
    connect(tableWidget, &QTableWidget::doubleClicked, this, &MainWindow::onTableDoubleClick);
    
    connect(cveTableWidget, &QTableWidget::doubleClicked, this, [this](const QModelIndex &index) {
        int row = index.row();
        if (row >= 0 && row < cveTableWidget->rowCount()) {
            QTableWidgetItem *idItem = cveTableWidget->item(row, 0);
            QTableWidgetItem *cveIdItem = cveTableWidget->item(row, 1);
            QTableWidgetItem *severityItem = cveTableWidget->item(row, 2);
            QTableWidgetItem *cvssItem = cveTableWidget->item(row, 3);
            QTableWidgetItem *descItem = cveTableWidget->item(row, 4);
            QTableWidgetItem *statusItem = cveTableWidget->item(row, 5);
            QTableWidgetItem *dateItem = cveTableWidget->item(row, 6);
            
            if (cveIdItem) {
                QString details = QString("=== Детали CVE Уязвимости ===\n\n"
                                        "ID записи: %1\n"
                                        "CVE ID: %2\n"
                                        "Серьезность: %3\n"
                                        "CVSS Score: %4\n"
                                        "Описание: %5\n"
                                        "Статус: %6\n"
                                        "Дата обнаружения: %7")
                                    .arg(idItem ? idItem->text() : "N/A")
                                    .arg(cveIdItem->text())
                                    .arg(severityItem ? severityItem->text() : "N/A")
                                    .arg(cvssItem ? cvssItem->text() : "N/A")
                                    .arg(descItem ? descItem->text() : "N/A")
                                    .arg(statusItem ? statusItem->text() : "N/A")
                                    .arg(dateItem ? dateItem->text() : "N/A");
                
                QMessageBox::information(this, "CVE Details", details);
            }
        }
    });
    
    tableWidget->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(tableWidget, &QTableWidget::customContextMenuRequested, 
            this, [this](const QPoint &pos) {
        QMenu contextMenu(this);
        
        QAction copyAction("Копировать в буфер", this);
        QAction editAction("Редактировать этот комплекс", this);
        QAction viewCVEAction("Показать CVE для этого комплекса", this);
        QAction auditAction("Показать аудит по этому комплексу", this);
        
        contextMenu.addAction(&copyAction);
        contextMenu.addAction(&editAction);
        contextMenu.addAction(&viewCVEAction);
        contextMenu.addAction(&auditAction);
        
        connect(&copyAction, &QAction::triggered, this, &MainWindow::copySelectedToClipboard);
        connect(&editAction, &QAction::triggered, this, [this]() {
            int id = getSelectedId();
            if (id > 0) {
                QTabWidget* tabWidget = findChild<QTabWidget*>();
                if (tabWidget) {
                    tabWidget->setCurrentIndex(1);
                    editId->setValue(id);
                }
            }
        });
        connect(&viewCVEAction, &QAction::triggered, this, [this]() {
            int id = getSelectedId();
            if (id > 0) {
                QMessageBox msgBox(this);
                msgBox.setWindowTitle(QString("CVE для Комплекса ID %1").arg(id));
                msgBox.setTextFormat(Qt::RichText);
                msgBox.setIcon(QMessageBox::Information);
                
                try {
                    string result = dbManager->getCVEsByComplex(id);
                    msgBox.setText(QString::fromStdString(result));
                } catch (const exception &e) {
                    msgBox.setText(QString("Не удалось загрузить CVE для комплекса:\n%1").arg(e.what()));
                    msgBox.setIcon(QMessageBox::Critical);
                }
                
                msgBox.exec();
            }
        });
        connect(&auditAction, &QAction::triggered, this, [this]() {
            int id = getSelectedId();
            if (id > 0 && auditTextEdit) {
                QString searchText = QString::number(id);
                auditSearchEdit->setText(searchText);
                
                QTabWidget* tabWidget = findChild<QTabWidget*>();
                if (tabWidget) {
                    tabWidget->setCurrentIndex(4);
                }
                
                searchAuditButton->click();
            }
        });
        
        contextMenu.exec(tableWidget->viewport()->mapToGlobal(pos));
    });
    
    cveTableWidget->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(cveTableWidget, &QTableWidget::customContextMenuRequested,
            this, [this](const QPoint &pos) {
        QMenu contextMenu(this);
        
        QAction copyAction("Копировать CVE ID", this);
        QAction markFixedAction("Отметить как устраненную", this);
        QAction deleteAction("Удалить CVE", this);
        QAction auditAction("Показать аудит по этой CVE", this);
        
        contextMenu.addAction(&copyAction);
        contextMenu.addAction(&markFixedAction);
        contextMenu.addAction(&deleteAction);
        contextMenu.addAction(&auditAction);
        
        connect(&copyAction, &QAction::triggered, this, [this]() {
            QList<QTableWidgetItem*> selected = cveTableWidget->selectedItems();
            if (!selected.isEmpty()) {
                int row = selected.first()->row();
                QTableWidgetItem *cveIdItem = cveTableWidget->item(row, 1);
                if (cveIdItem) {
                    QClipboard *clipboard = QApplication::clipboard();
                    clipboard->setText(cveIdItem->text());
                    
                    statusLabel->setText("CVE ID скопирован в буфер");
                    statusLabel->setStyleSheet("color: blue;");
                    
                    QTimer::singleShot(2000, this, [this]() {
                        statusLabel->setText("Готов");
                        statusLabel->setStyleSheet("color: green;");
                    });
                }
            }
        });
        
        connect(&markFixedAction, &QAction::triggered, this, [this]() {
            QList<QTableWidgetItem*> selected = cveTableWidget->selectedItems();
            if (!selected.isEmpty()) {
                int row = selected.first()->row();
                QTableWidgetItem *idItem = cveTableWidget->item(row, 0);
                if (idItem) {
                    int cveId = idItem->text().toInt();
                    if (cveId > 0) {
                        QMessageBox::StandardButton reply = QMessageBox::question(
                            this, "Подтверждение",
                            QString("Отметить CVE ID %1 как устраненную?").arg(cveId),
                            QMessageBox::Yes | QMessageBox::No
                        );
                        
                        if (reply == QMessageBox::Yes) {
                            try {
                                string result = dbManager->updateCVEStatus(cveId, "mitigated");
                                QMessageBox::information(this, "Успех", QString::fromStdString(result));
                                loadCVEsToTable();
                                
                                dbManager->logAudit("admin", "UPDATE_CVE", "cve", 
                                                   QString::number(cveId).toStdString(),
                                                   "Status changed to mitigated");
                            } catch (const exception &e) {
                                QMessageBox::critical(this, "Ошибка", 
                                    QString("Не удалось обновить статус:\n%1").arg(e.what()));
                            }
                        }
                    }
                }
            }
        });
        
        connect(&deleteAction, &QAction::triggered, this, [this]() {
            QList<QTableWidgetItem*> selected = cveTableWidget->selectedItems();
            if (!selected.isEmpty()) {
                int row = selected.first()->row();
                QTableWidgetItem *idItem = cveTableWidget->item(row, 0);
                QTableWidgetItem *cveIdItem = cveTableWidget->item(row, 1);
                
                if (idItem && cveIdItem) {
                    int cveId = idItem->text().toInt();
                    QString cveIdStr = cveIdItem->text();
                    
                    QMessageBox::StandardButton reply = QMessageBox::question(
                        this, "Подтверждение удаления",
                        QString("Вы уверены, что хотите удалить CVE:\n\n%1\n\nЭто действие нельзя отменить!")
                            .arg(cveIdStr),
                        QMessageBox::Yes | QMessageBox::No
                    );
                    
                    if (reply == QMessageBox::Yes) {
                        try {
                            string result = dbManager->deleteCVE(cveId);
                            QMessageBox::information(this, "Успех", QString::fromStdString(result));
                            loadCVEsToTable();
                            
                            dbManager->logAudit("admin", "DELETE_CVE", "cve", 
                                               cveIdStr.toStdString(),
                                               "CVE deleted");
                        } catch (const exception &e) {
                            QMessageBox::critical(this, "Ошибка", 
                                QString("Не удалось удалить CVE:\n%1").arg(e.what()));
                        }
                    }
                }
            }
        });
        
        connect(&auditAction, &QAction::triggered, this, [this]() {
            QList<QTableWidgetItem*> selected = cveTableWidget->selectedItems();
            if (!selected.isEmpty() && auditTextEdit && auditSearchEdit) {
                int row = selected.first()->row();
                QTableWidgetItem *cveIdItem = cveTableWidget->item(row, 1);
                if (cveIdItem) {
                    QString cveId = cveIdItem->text();
                    auditSearchEdit->setText(cveId);
                    
                    QTabWidget* tabWidget = findChild<QTabWidget*>();
                    if (tabWidget) {
                        tabWidget->setCurrentIndex(4);
                    }
                    
                    searchAuditButton->click();
                }
            }
        });
        
        contextMenu.exec(cveTableWidget->viewport()->mapToGlobal(pos));
    });
    
    if (auditTextEdit) {
        auditTextEdit->setContextMenuPolicy(Qt::CustomContextMenu);
        connect(auditTextEdit, &QTextEdit::customContextMenuRequested,
                this, [this](const QPoint &pos) {
            QMenu contextMenu(this);
            
            QAction copyAction("Копировать", this);
            QAction selectAllAction("Выделить все", this);
            QAction clearAction("Очистить", this);
            QAction exportAction("Экспортировать в файл", this);
            
            contextMenu.addAction(&copyAction);
            contextMenu.addAction(&selectAllAction);
            contextMenu.addAction(&clearAction);
            contextMenu.addAction(&exportAction);
            
            connect(&copyAction, &QAction::triggered, this, [this]() {
                auditTextEdit->copy();
            });
            connect(&selectAllAction, &QAction::triggered, this, [this]() {
                auditTextEdit->selectAll();
            });
            connect(&clearAction, &QAction::triggered, this, [this]() {
                auditTextEdit->clear();
            });
            connect(&exportAction, &QAction::triggered, this, [this]() {
                exportAuditLogs();
            });
            
            contextMenu.exec(auditTextEdit->mapToGlobal(pos));
        });
    }
    
    QShortcut *refreshShortcut = new QShortcut(QKeySequence("F5"), this);
    connect(refreshShortcut, &QShortcut::activated, this, &MainWindow::refreshTable);
    
    QShortcut *auditShortcut = new QShortcut(QKeySequence("Ctrl+L"), this);
    connect(auditShortcut, &QShortcut::activated, this, [this]() {
        QTabWidget* tabWidget = findChild<QTabWidget*>();
        if (tabWidget) {
            tabWidget->setCurrentIndex(4);
            refreshAuditTable();
        }
    });
    
    QShortcut *searchShortcut = new QShortcut(QKeySequence("Ctrl+F"), this);
    connect(searchShortcut, &QShortcut::activated, this, [this]() {
        if (auditSearchEdit) {
            auditSearchEdit->setFocus();
            auditSearchEdit->selectAll();
        }
    });
    
    if (QTabWidget* tabWidget = findChild<QTabWidget*>()) {
        connect(tabWidget, &QTabWidget::currentChanged, this, [this](int index) {
            if (index == 4 && auditTextEdit) {
                if (auditTextEdit->toPlainText().isEmpty()) {
                    refreshAuditTable();
                }
            }
        });
    }
    
    QTimer *auditRefreshTimer = new QTimer(this);
    auditRefreshTimer->start(300000);
    connect(auditRefreshTimer, &QTimer::timeout, this, [this]() {
        QTabWidget* tabWidget = findChild<QTabWidget*>();
        if (tabWidget && tabWidget->currentIndex() == 4 && auditTextEdit) {
            refreshAuditTable();
        }
    });
}

