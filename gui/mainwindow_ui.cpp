#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QHeaderView>
#include <QFormLayout>
#include <QGroupBox>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QComboBox>
#include <QDateEdit>
#include <QTextEdit>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QTabWidget>

using namespace std;

void MainWindow::setupUI()
{
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    
    QTabWidget *tabWidget = new QTabWidget(centralWidget);
    
    QWidget *viewTab = new QWidget();
    QVBoxLayout *viewLayout = new QVBoxLayout(viewTab);
    
    QHBoxLayout *searchLayout = new QHBoxLayout();
    searchEdit = new QLineEdit();
    searchEdit->setPlaceholderText("Search by name, vendor, model...");
    searchEdit->setMinimumWidth(300);
    
    searchButton = new QPushButton("Search");
    refreshButton = new QPushButton("Refresh");
    expiringButton = new QPushButton("Show Expiring");
    
    searchLayout->addWidget(searchEdit);
    searchLayout->addWidget(searchButton);
    searchLayout->addWidget(refreshButton);
    searchLayout->addWidget(expiringButton);
    searchLayout->addStretch();
    
    tableWidget = new QTableWidget();
    tableWidget->setColumnCount(8);
    QStringList headers = {"ID", "Name", "Vendor", "Model", "IP Address", 
                          "Firmware", "Status", "Expiration Date"};
    tableWidget->setHorizontalHeaderLabels(headers);
    tableWidget->horizontalHeader()->setStretchLastSection(true);
    tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableWidget->setAlternatingRowColors(true);
    tableWidget->setSortingEnabled(true);
    tableWidget->setColumnWidth(1, 200);
    tableWidget->setColumnWidth(2, 150);
    tableWidget->setColumnWidth(3, 150);
    
    viewLayout->addLayout(searchLayout);
    viewLayout->addWidget(tableWidget);
    
    QWidget *manageTab = new QWidget();
    QVBoxLayout *manageLayout = new QVBoxLayout(manageTab);
    
    QGroupBox *addGroup = new QGroupBox("Add New Security Complex");
    QGridLayout *addGrid = new QGridLayout(addGroup);
    
    addGrid->addWidget(new QLabel("Name:"), 0, 0);
    addName = new QLineEdit();
    addGrid->addWidget(addName, 0, 1);
    
    addGrid->addWidget(new QLabel("Vendor:"), 1, 0);
    addVendor = new QLineEdit();
    addGrid->addWidget(addVendor, 1, 1);
    
    addGrid->addWidget(new QLabel("Model:"), 2, 0);
    addModel = new QLineEdit();
    addGrid->addWidget(addModel, 2, 1);
    
    addGrid->addWidget(new QLabel("IP Address:"), 3, 0);
    addIp = new QLineEdit();
    addIp->setPlaceholderText("192.168.1.1");
    addGrid->addWidget(addIp, 3, 1);
    
    addGrid->addWidget(new QLabel("Firmware Version:"), 4, 0);
    addVersion = new QLineEdit();
    addGrid->addWidget(addVersion, 4, 1);
    
    addGrid->addWidget(new QLabel("Status:"), 5, 0);
    addStatus = new QComboBox();
    addStatus->addItems(QStringList() << "active" << "inactive" << "maintenance");
    addGrid->addWidget(addStatus, 5, 1);
    
    addGrid->addWidget(new QLabel("Expiration Date:"), 6, 0);
    addExpDate = new QDateEdit();
    addExpDate->setCalendarPopup(true);
    addExpDate->setDate(QDate::currentDate().addDays(30));
    addExpDate->setDisplayFormat("yyyy-MM-dd");
    addGrid->addWidget(addExpDate, 6, 1);
    
    addButton = new QPushButton("Add Complex");
    addGrid->addWidget(addButton, 7, 0, 1, 2);
    
    QGroupBox *editGroup = new QGroupBox("Manage Existing Complexes");
    QGridLayout *editGrid = new QGridLayout(editGroup);
    
    editGrid->addWidget(new QLabel("Complex ID:"), 0, 0);
    editId = new QSpinBox();
    editId->setMinimum(1);
    editId->setMaximum(999999);
    editGrid->addWidget(editId, 0, 1);
    
    editGrid->addWidget(new QLabel("New Status:"), 1, 0);
    editStatus = new QComboBox();
    editStatus->addItems(QStringList() << "active" << "inactive" << "maintenance");
    editGrid->addWidget(editStatus, 1, 1);
    
    updateStatusButton = new QPushButton("Update Status");
    editGrid->addWidget(updateStatusButton, 2, 0, 1, 2);
    
    editGrid->addWidget(new QLabel("New Expiration Date:"), 3, 0);
    editExpDate = new QDateEdit();
    editExpDate->setCalendarPopup(true);
    editExpDate->setDate(QDate::currentDate().addDays(30));
    editExpDate->setDisplayFormat("yyyy-MM-dd");
    editGrid->addWidget(editExpDate, 3, 1);
    
    updateDateButton = new QPushButton("Update Date");
    editGrid->addWidget(updateDateButton, 4, 0, 1, 2);
    
    deleteButton = new QPushButton("Delete Complex");
    deleteButton->setStyleSheet("background-color: #ffcccc;");
    editGrid->addWidget(deleteButton, 5, 0, 1, 2);
    
    manageLayout->addWidget(addGroup);
    manageLayout->addWidget(editGroup);
    manageLayout->addStretch();
    
    QWidget *webTab = new QWidget();
    QVBoxLayout *webLayout = new QVBoxLayout(webTab);
    
    QLabel *webTitle = new QLabel("Web Interface Settings");
    webTitle->setStyleSheet("font-size: 16px; font-weight: bold;");
    webLayout->addWidget(webTitle);
    
    QLabel *webInfo = new QLabel("Web interface provides browser access to the system.");
    webLayout->addWidget(webInfo);
    
    QFormLayout *webForm = new QFormLayout();
    webPortSpinBox = new QSpinBox();
    webPortSpinBox->setMinimum(1024);
    webPortSpinBox->setMaximum(65535);
    webPortSpinBox->setValue(8081);
    webForm->addRow("Web Server Port:", webPortSpinBox);
    
    webLayout->addLayout(webForm);
    
    QHBoxLayout *webButtons = new QHBoxLayout();
    startWebButton = new QPushButton("Start Web Server");
    stopWebButton = new QPushButton("Stop Web Server");
    openBrowserButton = new QPushButton("Open in Browser");
    
    startWebButton->setStyleSheet("background-color: #ccffcc;");
    stopWebButton->setStyleSheet("background-color: #ffcccc;");
    stopWebButton->setEnabled(false);
    
    webButtons->addWidget(startWebButton);
    webButtons->addWidget(stopWebButton);
    webButtons->addWidget(openBrowserButton);
    webLayout->addLayout(webButtons);
    
    QLabel *webUrlTitle = new QLabel("Access URL:");
    webUrlTitle->setStyleSheet("font-weight: bold; margin-top: 20px;");
    webLayout->addWidget(webUrlTitle);
    
    webUrlLabel = new QLabel("http://localhost:8081");
    webUrlLabel->setStyleSheet("color: blue; font-size: 14px; padding: 5px; border: 1px solid #ccc; background-color: #f9f9f9;");
    webUrlLabel->setTextFormat(Qt::PlainText);
    webLayout->addWidget(webUrlLabel);
    
    webStatusLabel = new QLabel("Status: Not running");
    webStatusLabel->setStyleSheet("color: red; font-weight: bold;");
    webLayout->addWidget(webStatusLabel);
    
    webLayout->addStretch();
    
    QWidget *cveTab = new QWidget();
    QHBoxLayout *cveMainLayout = new QHBoxLayout(cveTab);
    
    QWidget *cveLeftPanel = new QWidget();
    QVBoxLayout *cveLeftLayout = new QVBoxLayout(cveLeftPanel);
    cveLeftPanel->setMaximumWidth(400);
    
    QLabel *cveTitle = new QLabel("Добавление CVE Уязвимости");
    cveTitle->setStyleSheet("font-size: 14px; font-weight: bold; color: #d9534f; margin-bottom: 10px;");
    cveLeftLayout->addWidget(cveTitle);
    
    QGroupBox *cveAddGroup = new QGroupBox("Новая CVE уязвимость");
    cveAddGroup->setStyleSheet("QGroupBox { border: 1px solid #d9534f; border-radius: 5px; margin-top: 5px; }");
    QGridLayout *cveAddGrid = new QGridLayout(cveAddGroup);
    
    cveAddGrid->addWidget(new QLabel("CVE ID:"), 0, 0);
    cveIdEdit = new QLineEdit();
    cveIdEdit->setPlaceholderText("CVE-2024-XXXXX");
    cveAddGrid->addWidget(cveIdEdit, 0, 1);
    
    cveAddGrid->addWidget(new QLabel("ID комплекса:"), 1, 0);
    cveComplexIdEdit = new QSpinBox();
    cveComplexIdEdit->setMinimum(0);
    cveComplexIdEdit->setMaximum(999999);
    cveComplexIdEdit->setSpecialValueText("Не привязано");
    cveAddGrid->addWidget(cveComplexIdEdit, 1, 1);
    
    cveAddGrid->addWidget(new QLabel("Серьезность:"), 2, 0);
    cveSeverityCombo = new QComboBox();
    cveSeverityCombo->addItems(QStringList() << "critical" << "high" << "medium" << "low");
    cveAddGrid->addWidget(cveSeverityCombo, 2, 1);
    
    cveAddGrid->addWidget(new QLabel("CVSS Score:"), 3, 0);
    cveCvssSpin = new QDoubleSpinBox();
    cveCvssSpin->setMinimum(0.0);
    cveCvssSpin->setMaximum(10.0);
    cveCvssSpin->setSingleStep(0.1);
    cveCvssSpin->setDecimals(1);
    cveCvssSpin->setValue(5.0);
    cveAddGrid->addWidget(cveCvssSpin, 3, 1);
    
    cveAddGrid->addWidget(new QLabel("Описание:"), 4, 0);
    cveDescriptionEdit = new QTextEdit();
    cveDescriptionEdit->setMaximumHeight(60);
    cveAddGrid->addWidget(cveDescriptionEdit, 4, 1);
    
    cveAddGrid->addWidget(new QLabel("Затронутые версии:"), 5, 0);
    cveAffectedVersionsEdit = new QLineEdit();
    cveAffectedVersionsEdit->setPlaceholderText("v1.0 - v2.5");
    cveAddGrid->addWidget(cveAffectedVersionsEdit, 5, 1);
    
    cveAddGrid->addWidget(new QLabel("Меры по устранению:"), 6, 0);
    cveMitigationEdit = new QTextEdit();
    cveMitigationEdit->setMaximumHeight(40);
    cveAddGrid->addWidget(cveMitigationEdit, 6, 1);
    
    cveAddGrid->addWidget(new QLabel("Статус:"), 7, 0);
    cveStatusCombo = new QComboBox();
    cveStatusCombo->addItems(QStringList() << "open" << "in_progress" << "mitigated" << "false_positive");
    cveAddGrid->addWidget(cveStatusCombo, 7, 1);
    
    cveAddGrid->addWidget(new QLabel("Сообщил:"), 8, 0);
    cveReportedByEdit = new QLineEdit();
    cveReportedByEdit->setPlaceholderText("manual");
    cveReportedByEdit->setText("manual");
    cveAddGrid->addWidget(cveReportedByEdit, 8, 1);
    
    cveAddGrid->addWidget(new QLabel("Примечания:"), 9, 0);
    cveNotesEdit = new QTextEdit();
    cveNotesEdit->setMaximumHeight(40);
    cveAddGrid->addWidget(cveNotesEdit, 9, 1);
    
    addCveButton = new QPushButton("Добавить CVE");
    addCveButton->setStyleSheet("background-color: #d9534f; color: white; font-weight: bold; padding: 8px;");
    cveAddGrid->addWidget(addCveButton, 10, 0, 1, 2);
    
    cveLeftLayout->addWidget(cveAddGroup);
    
    QGroupBox *cveActionsGroup = new QGroupBox("Действия");
    cveActionsGroup->setStyleSheet("QGroupBox { border: 1px solid #ccc; border-radius: 5px; margin-top: 10px; }");
    QVBoxLayout *cveActionsLayout = new QVBoxLayout(cveActionsGroup);
    
    viewCvesButton = new QPushButton("Обновить таблицу");
    viewCriticalCvesButton = new QPushButton("Показать критические");
    viewByComplexButton = new QPushButton("Найти по ID комплекса");
    
    viewCvesButton->setStyleSheet("background-color: #5bc0de; color: white; padding: 8px;");
    viewCriticalCvesButton->setStyleSheet("background-color: #f0ad4e; color: white; padding: 8px;");
    viewByComplexButton->setStyleSheet("background-color: #5cb85c; color: white; padding: 8px;");
    
    cveActionsLayout->addWidget(viewCvesButton);
    cveActionsLayout->addWidget(viewCriticalCvesButton);
    cveActionsLayout->addWidget(viewByComplexButton);
    cveActionsLayout->addStretch();
    
    cveLeftLayout->addWidget(cveActionsGroup);
    cveLeftLayout->addStretch();
    
    QWidget *cveRightPanel = new QWidget();
    QVBoxLayout *cveRightLayout = new QVBoxLayout(cveRightPanel);
    
    QLabel *cveTableTitle = new QLabel("Таблица CVE Уязвимостей");
    cveTableTitle->setStyleSheet("font-size: 14px; font-weight: bold; color: #d9534f; margin-bottom: 10px;");
    cveRightLayout->addWidget(cveTableTitle);
    
    cveTableWidget = new QTableWidget();
    cveTableWidget->setColumnCount(7);
    QStringList cveHeaders = {"ID", "CVE ID", "Серьезность", "CVSS", "Описание", "Статус", "Дата обнаружения"};
    cveTableWidget->setHorizontalHeaderLabels(cveHeaders);
    cveTableWidget->horizontalHeader()->setStretchLastSection(true);
    cveTableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    cveTableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    cveTableWidget->setAlternatingRowColors(true);
    cveTableWidget->setSortingEnabled(true);
    cveTableWidget->setColumnWidth(0, 50);
    cveTableWidget->setColumnWidth(1, 120);
    cveTableWidget->setColumnWidth(2, 100);
    cveTableWidget->setColumnWidth(3, 60);
    cveTableWidget->setColumnWidth(4, 200);
    cveTableWidget->setColumnWidth(5, 80);
    cveTableWidget->setColumnWidth(6, 100);
    
    cveRightLayout->addWidget(cveTableWidget);
    
    QLabel *cveStatusLabel = new QLabel("Загружено записей: 0");
    cveStatusLabel->setStyleSheet("color: #666; font-size: 12px; margin-top: 5px;");
    cveRightLayout->addWidget(cveStatusLabel);
    
    cveMainLayout->addWidget(cveLeftPanel);
    cveMainLayout->addWidget(cveRightPanel, 1);
    
    QWidget *auditTab = new QWidget();
    QVBoxLayout *auditLayout = new QVBoxLayout(auditTab);
    
    QLabel *auditTitle = new QLabel("Журнал аудита системы");
    auditTitle->setStyleSheet("font-size: 16px; font-weight: bold; color: #2c3e50; margin-bottom: 10px;");
    auditLayout->addWidget(auditTitle);
    
    QLabel *auditInfo = new QLabel("История всех действий в системе: кто, что, когда и с какими параметрами сделал.");
    auditInfo->setStyleSheet("color: #666; margin-bottom: 15px;");
    auditLayout->addWidget(auditInfo);
    
    QGroupBox *auditControlGroup = new QGroupBox("Управление журналом");
    auditControlGroup->setStyleSheet("QGroupBox { border: 1px solid #7f8c8d; border-radius: 5px; margin-top: 5px; }");
    QGridLayout *auditControlLayout = new QGridLayout(auditControlGroup);
    
    refreshAuditButton = new QPushButton("Обновить");
    refreshAuditButton->setStyleSheet("background-color: #3498db; color: white; padding: 8px;");
    
    exportAuditButton = new QPushButton("Экспорт в файл");
    exportAuditButton->setStyleSheet("background-color: #2ecc71; color: white; padding: 8px;");
    
    clearAuditButton = new QPushButton("Очистить экран");
    clearAuditButton->setStyleSheet("background-color: #e74c3c; color: white; padding: 8px;");
    
    QLabel *searchLabel = new QLabel("Поиск:");
    auditSearchEdit = new QLineEdit();
    auditSearchEdit->setPlaceholderText("Введите текст для поиска...");
    auditSearchEdit->setMinimumWidth(250);
    
    searchAuditButton = new QPushButton("Найти");
    searchAuditButton->setStyleSheet("background-color: #f39c12; color: white; padding: 8px;");
    
    auditControlLayout->addWidget(refreshAuditButton, 0, 0);
    auditControlLayout->addWidget(exportAuditButton, 0, 1);
    auditControlLayout->addWidget(clearAuditButton, 0, 2);
    auditControlLayout->addWidget(searchLabel, 1, 0);
    auditControlLayout->addWidget(auditSearchEdit, 1, 1);
    auditControlLayout->addWidget(searchAuditButton, 1, 2);
    
    auditControlLayout->setColumnStretch(1, 1);
    
    auditLayout->addWidget(auditControlGroup);
    
    QGroupBox *auditDisplayGroup = new QGroupBox("Журнал аудита");
    auditDisplayGroup->setStyleSheet("QGroupBox { border: 1px solid #7f8c8d; border-radius: 5px; margin-top: 10px; }");
    QVBoxLayout *auditDisplayLayout = new QVBoxLayout(auditDisplayGroup);
    
    auditTextEdit = new QTextEdit();
    auditTextEdit->setReadOnly(true);
    auditTextEdit->setFont(QFont("Monospace", 9));
    auditTextEdit->setStyleSheet("background-color: #f8f9fa; border: 1px solid #dee2e6; border-radius: 3px;");
    
    QLabel *auditStatusLabel = new QLabel("Загружено записей: 0");
    auditStatusLabel->setStyleSheet("color: #666; font-size: 11px; margin-top: 5px;");
    
    auditDisplayLayout->addWidget(auditTextEdit);
    auditDisplayLayout->addWidget(auditStatusLabel);
    
    auditLayout->addWidget(auditDisplayGroup, 1);
    
    QGroupBox *auditInfoGroup = new QGroupBox("Легенда цветов");
    auditInfoGroup->setStyleSheet("QGroupBox { border: 1px solid #bdc3c7; border-radius: 5px; margin-top: 10px; background-color: #ecf0f1; }");
    QGridLayout *auditInfoLayout = new QGridLayout(auditInfoGroup);
    
    QLabel *addLabel = new QLabel("Добавление");
    addLabel->setStyleSheet("color: #27ae60; font-weight: bold;");
    QLabel *addDesc = new QLabel("— создание новых записей");
    
    QLabel *updateLabel = new QLabel("Изменение");
    updateLabel->setStyleSheet("color: #2980b9; font-weight: bold;");
    QLabel *updateDesc = new QLabel("— обновление существующих записей");
    
    QLabel *deleteLabel = new QLabel("Удаление");
    deleteLabel->setStyleSheet("color: #c0392b; font-weight: bold;");
    QLabel *deleteDesc = new QLabel("— удаление записей");
    
    QLabel *loginLabel = new QLabel("Авторизация");
    loginLabel->setStyleSheet("color: #8e44ad; font-weight: bold;");
    QLabel *loginDesc = new QLabel("— вход и регистрация пользователей");
    
    auditInfoLayout->addWidget(addLabel, 0, 0);
    auditInfoLayout->addWidget(addDesc, 0, 1);
    auditInfoLayout->addWidget(updateLabel, 1, 0);
    auditInfoLayout->addWidget(updateDesc, 1, 1);
    auditInfoLayout->addWidget(deleteLabel, 2, 0);
    auditInfoLayout->addWidget(deleteDesc, 2, 1);
    auditInfoLayout->addWidget(loginLabel, 3, 0);
    auditInfoLayout->addWidget(loginDesc, 3, 1);
    
    auditLayout->addWidget(auditInfoGroup);
    
    QWidget *statsTab = new QWidget();
    QVBoxLayout *statsLayout = new QVBoxLayout(statsTab);
    
    QLabel *statsTitle = new QLabel("Статистика системы");
    statsTitle->setStyleSheet("font-size: 16px; font-weight: bold; color: #2c3e50; margin-bottom: 15px;");
    statsLayout->addWidget(statsTitle);
    
    QGridLayout *statsCardsLayout = new QGridLayout();
    
    QGroupBox *complexesStatsBox = new QGroupBox("Комплексы безопасности");
    complexesStatsBox->setStyleSheet("QGroupBox { border: 2px solid #3498db; border-radius: 8px; background-color: #ebf5fb; }");
    QVBoxLayout *complexesStatsLayout = new QVBoxLayout(complexesStatsBox);
    
    QLabel *complexesCountLabel = new QLabel("0");
    complexesCountLabel->setStyleSheet("font-size: 32px; font-weight: bold; color: #2980b9; text-align: center;");
    complexesCountLabel->setAlignment(Qt::AlignCenter);
    
    QLabel *complexesTextLabel = new QLabel("Всего комплексов");
    complexesTextLabel->setStyleSheet("text-align: center; color: #2c3e50;");
    complexesTextLabel->setAlignment(Qt::AlignCenter);
    
    complexesStatsLayout->addWidget(complexesCountLabel);
    complexesStatsLayout->addWidget(complexesTextLabel);
    
    QGroupBox *cveStatsBox = new QGroupBox("CVE уязвимости");
    cveStatsBox->setStyleSheet("QGroupBox { border: 2px solid #e74c3c; border-radius: 8px; background-color: #fbebeb; }");
    QVBoxLayout *cveStatsLayout = new QVBoxLayout(cveStatsBox);
    
    QLabel *cveCountLabel = new QLabel("0");
    cveCountLabel->setStyleSheet("font-size: 32px; font-weight: bold; color: #c0392b; text-align: center;");
    cveCountLabel->setAlignment(Qt::AlignCenter);
    
    QLabel *cveTextLabel = new QLabel("Всего уязвимостей");
    cveTextLabel->setStyleSheet("text-align: center; color: #2c3e50;");
    cveTextLabel->setAlignment(Qt::AlignCenter);
    
    cveStatsLayout->addWidget(cveCountLabel);
    cveStatsLayout->addWidget(cveTextLabel);
    
    QGroupBox *activityStatsBox = new QGroupBox("Активность");
    activityStatsBox->setStyleSheet("QGroupBox { border: 2px solid #2ecc71; border-radius: 8px; background-color: #ebfbef; }");
    QVBoxLayout *activityStatsLayout = new QVBoxLayout(activityStatsBox);
    
    QLabel *activityCountLabel = new QLabel("0");
    activityCountLabel->setStyleSheet("font-size: 32px; font-weight: bold; color: #27ae60; text-align: center;");
    activityCountLabel->setAlignment(Qt::AlignCenter);
    
    QLabel *activityTextLabel = new QLabel("Записей в аудите");
    activityTextLabel->setStyleSheet("text-align: center; color: #2c3e50;");
    activityTextLabel->setAlignment(Qt::AlignCenter);
    
    activityStatsLayout->addWidget(activityCountLabel);
    activityStatsLayout->addWidget(activityTextLabel);
    
    QGroupBox *expiringStatsBox = new QGroupBox("Сроки действия");
    expiringStatsBox->setStyleSheet("QGroupBox { border: 2px solid #f39c12; border-radius: 8px; background-color: #fef5e7; }");
    QVBoxLayout *expiringStatsLayout = new QVBoxLayout(expiringStatsBox);
    
    QLabel *expiringCountLabel = new QLabel("0");
    expiringCountLabel->setStyleSheet("font-size: 32px; font-weight: bold; color: #d35400; text-align: center;");
    expiringCountLabel->setAlignment(Qt::AlignCenter);
    
    QLabel *expiringTextLabel = new QLabel("Истекает в течение 30 дней");
    expiringTextLabel->setStyleSheet("text-align: center; color: #2c3e50;");
    expiringTextLabel->setAlignment(Qt::AlignCenter);
    
    expiringStatsLayout->addWidget(expiringCountLabel);
    expiringStatsLayout->addWidget(expiringTextLabel);
    
    statsCardsLayout->addWidget(complexesStatsBox, 0, 0);
    statsCardsLayout->addWidget(cveStatsBox, 0, 1);
    statsCardsLayout->addWidget(activityStatsBox, 1, 0);
    statsCardsLayout->addWidget(expiringStatsBox, 1, 1);
    
    statsLayout->addLayout(statsCardsLayout);
    
    QPushButton *refreshStatsButton = new QPushButton("🔄 Обновить статистику");
    refreshStatsButton->setStyleSheet("background-color: #9b59b6; color: white; padding: 10px; font-weight: bold;");
    statsLayout->addWidget(refreshStatsButton);
    
    QGroupBox *sysInfoBox = new QGroupBox("Информация о системе");
    sysInfoBox->setStyleSheet("QGroupBox { border: 1px solid #95a5a6; border-radius: 5px; margin-top: 15px; }");
    QVBoxLayout *sysInfoLayout = new QVBoxLayout(sysInfoBox);
    
    QLabel *dbInfoLabel = new QLabel("База данных: PostgreSQL");
    QLabel *webInfoLabel = new QLabel("Веб-сервер: порт 8081");
    QLabel *versionInfoLabel = new QLabel("Версия системы: 2.0");
    QLabel *timestampLabel = new QLabel("Дата обновления: --:--:--");
    
    sysInfoLayout->addWidget(dbInfoLabel);
    sysInfoLayout->addWidget(webInfoLabel);
    sysInfoLayout->addWidget(versionInfoLabel);
    sysInfoLayout->addWidget(timestampLabel);
    
    statsLayout->addWidget(sysInfoBox);
    statsLayout->addStretch();
    
    tabWidget->addTab(viewTab, "Просмотр");
    tabWidget->addTab(manageTab, "Управление");
    tabWidget->addTab(webTab, "Веб-интерфейс");
    tabWidget->addTab(cveTab, "CVE Уязвимости");
    tabWidget->addTab(auditTab, "Журнал аудита");

    mainLayout->addWidget(tabWidget);
    setCentralWidget(centralWidget);
    
    auditTextEdit->setPlainText("Журнал аудита загружается...\nНажмите 'Обновить' для загрузки записей.");
}
