#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QSpinBox>
#include <QTextEdit>
#include <QTabWidget>
#include <QComboBox>
#include <QDateEdit>
#include <QGroupBox>
#include <QLabel>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QMessageBox>
#include <QTimer>
#include <QSystemTrayIcon>
#include <QMenu>
#include <QAction>
#include <QCloseEvent>
#include <QStatusBar>
#include <QToolBar>
#include <QMenuBar>
#include <QProgressDialog>
#include <QDoubleSpinBox>
#include "../database/database_manager.h"
#include "../webserver/webserver.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

public slots:
    void startWebServer();
    void stopWebServer();
    void openWebBrowser();
    void onWebServerStarted(int port);
    void onWebServerError(const QString &error);
    void toggleTray();

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    // Методы для комплексов
    void loadComplexes();
    void searchComplexes();
    void showExpiringComplexes();
    void addComplex();
    void updateComplexStatus();
    void updateExpirationDate();
    void deleteComplex();
    void refreshTable();
    
    // Методы для CVE уязвимостей
    void addCVEManual();
    void viewAllCVEs();
    void viewCriticalCVEs();
    void showCVEForComplex();
    void loadCVEsToTable();
    void refreshCVETable();
    
    // Методы для аудита
    void showAuditLogs();
    void refreshAuditTable();
    void exportAuditLogs();
    void searchAuditLogs();
    
    // Общие методы
    void showAbout();
    void exportToCSV();
//    void showStatistics();
    void onTableDoubleClick(const QModelIndex &index);
    void copySelectedToClipboard();

private:
    Ui::MainWindow *ui;
    DatabaseManager *dbManager;
    WebServer *webServer;
    QTimer *refreshTimer;
    QSystemTrayIcon *trayIcon;
    QMenu *trayMenu;
    bool webServerEnabled;
    

    // Поиск и просмотр
    QLineEdit *searchEdit;
    QTableWidget *tableWidget;
    QPushButton *searchButton;
    QPushButton *refreshButton;
    QPushButton *expiringButton;
    
    // Веб-интерфейс
    QPushButton *startWebButton;
    QPushButton *stopWebButton;
    QPushButton *openBrowserButton;
    QSpinBox *webPortSpinBox;
    QLabel *webUrlLabel;
    QLabel *webStatusLabel;
    
    // Статус бар
    QLabel *statusLabel;
    QLabel *recordCountLabel;
    
    // Форма добавления комплекса
    QLineEdit *addName;
    QLineEdit *addVendor;
    QLineEdit *addModel;
    QLineEdit *addIp;
    QLineEdit *addVersion;
    QComboBox *addStatus;
    QDateEdit *addExpDate;
    QPushButton *addButton;
    
    // Форма редактирования комплекса
    QSpinBox *editId;
    QComboBox *editStatus;
    QDateEdit *editExpDate;
    QPushButton *updateStatusButton;
    QPushButton *updateDateButton;
    QPushButton *deleteButton;
    

    // Таблица CVE
    QTableWidget *cveTableWidget;
    
    // Форма добавления CVE
    QLineEdit *cveIdEdit;
    QSpinBox *cveComplexIdEdit;
    QComboBox *cveSeverityCombo;
    QDoubleSpinBox *cveCvssSpin;
    QTextEdit *cveDescriptionEdit;
    QLineEdit *cveAffectedVersionsEdit;
    QTextEdit *cveMitigationEdit;
    QComboBox *cveStatusCombo;
    QLineEdit *cveReportedByEdit;
    QTextEdit *cveNotesEdit;
    QPushButton *addCveButton;
    QPushButton *viewCvesButton;
    QPushButton *viewCriticalCvesButton;
    QPushButton *viewByComplexButton;
    
    QTextEdit *auditTextEdit;
    QPushButton *refreshAuditButton;
    QPushButton *exportAuditButton;
    QPushButton *clearAuditButton;
    QLineEdit *auditSearchEdit;
    QPushButton *searchAuditButton;
    QPushButton *viewAuditButton;
    

    void setupUI();
    void setupConnections();
    void setupTrayIcon();
    void setupMenuBar();
    void setupToolBar();
    void setupStatusBar();
    
    // Методы для работы с таблицами
    int getSelectedId();
    QStringList getTableHeaders();
    QString extractValue(const QString &line, const QString &key);
    
    // Методы для работы с аудитом
    void highlightAuditText();
};
#endif
