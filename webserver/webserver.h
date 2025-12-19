#ifndef WEBSERVER_H
#define WEBSERVER_H

#include <QTcpServer>
#include <QTcpSocket>
#include <QObject>
#include <QString>
#include <QUrlQuery>
#include <QList>
#include "../database/database_manager.h"

class WebServer : public QTcpServer
{
    Q_OBJECT

public:
    explicit WebServer(QObject *parent = nullptr);
    ~WebServer();
    
    bool start(int port = 8081);
    void stop();
    
    // Методы генерации контента
    QString generateHomeContent();
    QString generateAllComplexesContent();
    QString generateSearchContent(const QString &searchTerm);
    QString generateSearchForm();
    QString generateExpiringContent(int days = 30);
    QString generateProfileContent();
    QString generateNotFoundContent();
    QString generateAddFormContent();
    QString generateDeleteFormContent();
    QString generateExportFormContent();
    QString generateRegisterFormContent();
    QString generateLoginFormContent();
    QString generateCVEListContent();
    QString generateCVEFormContent();
    QString generateCriticalCVEContent();
    QString generateCVEDetailsContent(int cveId);
    QString generateAuditContent();
    QString generateUpdateDateFormContent(int complexId = 0);
    
signals:
    void serverStarted(int port);
    void serverStopped();
    void serverError(const QString &error);
    
protected:
    void incomingConnection(qintptr socketDescriptor) override;
    
private slots:
    void readClientData();
    
private:
    DatabaseManager *dbManager;
    QString htmlTemplate;
    
    // Основные обработчики
    void processRequest(QTcpSocket *socket, const QString &request);
    void sendResponse(QTcpSocket *socket, const QString &content, int statusCode = 200);
    void sendJsonResponse(QTcpSocket *socket, const QString &json, int statusCode);
    void handleGetRequest(QTcpSocket *socket, const QString &path);
    void handlePostRequest(QTcpSocket *socket, const QString &path, const QString &request);
    void handleAddComplex(QTcpSocket *socket, const QUrlQuery &postData);
    void handleDeleteComplex(QTcpSocket *socket, const QUrlQuery &postData);
    void handleExportToFile(QTcpSocket *socket, const QUrlQuery &postData);
    void handleRegister(QTcpSocket *socket, const QUrlQuery &postData);
    void handleLogin(QTcpSocket *socket, const QUrlQuery &postData);
    void handleAddCVE(QTcpSocket *socket, const QUrlQuery &postData);
    void handleDeleteCVE(QTcpSocket *socket, const QUrlQuery &postData);
    void handleUpdateExpiration(QTcpSocket *socket, const QUrlQuery &postData);
    
    // Шаблонизация
    QString renderTemplate(const QString &content);
    void loadTemplate();
    
    // Генераторы данных для таблиц
    QString generateTableRows();
    QString generateSearchTableRows(const QString &searchTerm);
    QString generateExpiringTableRows(int days);
    QString generateCVETableRows();
    
    // Вспомогательные методы
    QString escapeHTML(const QString &text);
    QString getStatisticsJSON();
    QString getSeverityColor(const QString &severity);
    QString getStatusColor(const QString &status);
    
    // Парсеры данных из БД
    struct ComplexData {
        QString id;
        QString name;
        QString vendor;
        QString model;
        QString ip;
        QString version;
        QString status;
        QString expiration;
    };
    
    QList<ComplexData> parseComplexesFromDB(const std::string &dbResult);
};

#endif
