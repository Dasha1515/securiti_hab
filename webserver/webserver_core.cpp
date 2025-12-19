#include "webserver.h"
#include <QTcpServer>
#include <QTcpSocket>
#include <QThread>
#include <QDateTime>
#include <QFile>
#include <QTextStream>
#include <QUrlQuery>
#include <QRegularExpression>
#include <QHostAddress>
#include <QUrl>
#include "../core/constants.h"
#include "../core/config.h"
#include <iostream>
#include <sstream>
#include <QDir>

using namespace std;

WebServer::WebServer(QObject *parent) 
    : QTcpServer(parent)
    , dbManager(new DatabaseManager())
{
    string conninfo = "host=" + string(Config::DB_HOST) + 
                      " port=" + to_string(Config::DB_PORT) + 
                      " dbname=" + string(Config::DB_NAME) + 
                      " user=" + string(Config::DB_USER) + 
                      " password=" + string(Config::DB_PASSWORD);
    
    if (!dbManager->connect(conninfo)) {
    } else {
        dbManager->createTables();
        dbManager->createUsersTable();
        dbManager->createAuditTable();
    }
    
    loadTemplate();
}

WebServer::~WebServer()
{
    stop();
    delete dbManager;
}

bool WebServer::start(int port)
{
    if (!listen(QHostAddress::Any, port)) {
        QString errorMsg = QString("Cannot start web server on port %1: %2")
                        .arg(port).arg(errorString());
        emit serverError(errorMsg);
        return false;
    }
    
    emit serverStarted(port);
    return true;
}

void WebServer::stop()
{
    close();
    emit serverStopped();
}

void WebServer::incomingConnection(qintptr socketDescriptor)
{
    QTcpSocket *socket = new QTcpSocket(this);
    
    if (!socket->setSocketDescriptor(socketDescriptor)) {
        delete socket;
        return;
    }
    
    connect(socket, &QTcpSocket::readyRead, this, &WebServer::readClientData);
    connect(socket, &QTcpSocket::disconnected, socket, &QTcpSocket::deleteLater);
}

void WebServer::readClientData()
{
    QTcpSocket *socket = qobject_cast<QTcpSocket*>(sender());
    if (!socket) return;
    
    QByteArray requestData = socket->readAll();
    QString request = QString::fromUtf8(requestData);
    
    if (request.isEmpty()) {
        return;
    }
    
    processRequest(socket, request);
}

void WebServer::processRequest(QTcpSocket *socket, const QString &request)
{
    QStringList lines = request.split("\r\n");
    if (lines.isEmpty()) {
        sendResponse(socket, "Bad Request", 400);
        return;
    }
    
    QString requestLine = lines[0];
    QStringList parts = requestLine.split(" ");
    if (parts.size() < 2) {
        sendResponse(socket, "Bad Request", 400);
        return;
    }
    
    QString method = parts[0];
    QString path = parts[1];
    QString httpVersion = parts.size() > 2 ? parts[2] : "HTTP/1.0";
    
    if (method == "GET") {
        handleGetRequest(socket, path);
    } 
    else if (method == "POST") {
        handlePostRequest(socket, path, request);
    }
    else {
        sendResponse(socket, "Method Not Allowed", 405);
    }
}

void WebServer::handlePostRequest(QTcpSocket *socket, const QString &path, const QString &request)
{
    int headerEnd = request.indexOf("\r\n\r\n");
    if (headerEnd == -1) {
        sendResponse(socket, "Bad Request", 400);
        return;
    }
    
    QString body = request.mid(headerEnd + 4);
    QUrlQuery postData(body);
    
    if (path == "/add") {
        handleAddComplex(socket, postData);
    }
    else if (path == "/delete") {
        handleDeleteComplex(socket, postData);
    }
    else if (path == "/register") {
        handleRegister(socket, postData);
    }
    else if (path == "/login") {
        handleLogin(socket, postData);
    }
    else if (path == "/export") {
        handleExportToFile(socket, postData);
    }
    else if (path == "/add-cve") {
        handleAddCVE(socket, postData);
    }
    else if (path == "/delete-cve") {
        handleDeleteCVE(socket, postData);
    }
    else if (path == "/update-date") {
        handleUpdateExpiration(socket, postData);
    }
    else {
        sendResponse(socket, "Not Found", 404);
    }
}

void WebServer::sendResponse(QTcpSocket *socket, const QString &content, int statusCode)
{
    QString statusText;
    switch (statusCode) {
        case 200: statusText = "OK"; break;
        case 302: statusText = "Found"; break;
        case 400: statusText = "Bad Request"; break;
        case 401: statusText = "Unauthorized"; break;
        case 404: statusText = "Not Found"; break;
        case 405: statusText = "Method Not Allowed"; break;
        case 500: statusText = "Internal Server Error"; break;
        default: statusText = "OK";
    }
    
    QString response = QString(
        "HTTP/1.1 %1 %2\r\n"
        "Content-Type: text/html; charset=utf-8\r\n"
        "Content-Length: %3\r\n"
        "Connection: close\r\n"
        "\r\n"
        "%4"
    ).arg(statusCode).arg(statusText).arg(content.toUtf8().size()).arg(content);
    
    socket->write(response.toUtf8());
    socket->close();
}

void WebServer::loadTemplate()
{
    QFile file("web.html");
    
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        htmlTemplate = in.readAll();
    } else {
        htmlTemplate = R"(
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
<!DOCTYPE html>
<html>
<head>
    <meta charset="UTF-8">
    <title>Security System</title>
    <style>
        body { font-family: Arial, sans-serif; margin: 20px; background: #0a1929; color: #e0e0e0; }
        .header { background: linear-gradient(135deg, #1a237e 0%, #283593 100%); color: white; padding: 20px; border-radius: 8px; margin-bottom: 20px; }
        .card { background: rgba(10, 25, 47, 0.8); padding: 20px; border-radius: 8px; margin: 20px 0; border: 1px solid #1e3a5f; }
        .nav { display: flex; flex-wrap: wrap; gap: 10px; margin-top: 15px; }
        .nav a { background: #2979ff; color: white; padding: 10px 15px; text-decoration: none; border-radius: 5px; display: inline-block; transition: background 0.3s; }
        .nav a:hover { background: #1c6fe5; }
        .btn { background: #4caf50; color: white; padding: 10px 20px; border: none; border-radius: 5px; cursor: pointer; text-decoration: none; display: inline-block; }
        .btn:hover { background: #388e3c; }
        .form-group { margin: 15px 0; }
        .form-group label { display: block; margin-bottom: 5px; color: #e0e0e0; }
        .form-group input, .form-group select, .form-group textarea { width: 100%; padding: 10px; border-radius: 5px; background: rgba(10, 25, 47, 0.8); border: 1px solid #1e3a5f; color: #e0e0e0; }
        .footer { margin-top: 30px; padding: 15px; background: #1e3a5f; border-radius: 8px; text-align: center; color: #bbdefb; font-size: 14px; }
        table { width: 100%; border-collapse: collapse; margin-top: 10px; }
        th { background: linear-gradient(135deg, #1a237e 0%, #283593 100%); color: white; padding: 12px; border: 1px solid #1e3a5f; text-align: left; }
        td { padding: 10px; border: 1px solid #1e3a5f; color: #e0e0e0; }
        tr:nth-child(even) { background: rgba(30, 58, 95, 0.3); }
        pre { background: rgba(10, 25, 47, 0.8); padding: 15px; border-radius: 5px; border: 1px solid #1e3a5f; color: #e0e0e0; white-space: pre-wrap; font-family: monospace; }
    </style>
</head>
<body>
    <div class="header">
        <h1>Security Complex System</h1>
        <div class="nav">
            <a href="/">Главная</a>
            <a href="/complexes">Все комплексы</a>
            <a href="/add-form">Добавить</a>
            <a href="/delete-form">Удалить</a>
            <a href="/export-form">Экспорт</a>
            <a href="/search">Поиск</a>
            <a href="/expiring">Истекающие</a>
            <a href="/register">Регистрация</a>
            <a href="/login">Вход</a>
            <a href="/cve">CVE</a>
            <a href="/audit">Аудит</a>
        </div>
    </div>
    {{CONTENT}}
    <div class="footer">
        Server Time: {{SERVER_TIME}} | Port: {{SERVER_PORT}}
    </div>
</body>
</html>
        )";
    }
}

QString WebServer::renderTemplate(const QString &content)
{
    QString html = htmlTemplate;
    
    html.replace("{{CONTENT}}", content);
    html.replace("{{CURRENT_YEAR}}", QString::number(QDate::currentDate().year()));
    html.replace("{{SERVER_TIME}}", QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
    html.replace("{{SERVER_PORT}}", QString::number(serverPort()));
    
    return html;
}

void WebServer::handleGetRequest(QTcpSocket *socket, const QString &path)
{
    QUrl url("http://localhost" + path);
    QString cleanPath = url.path();
    QUrlQuery query(url);
    
    if (cleanPath == "/logout") {
        sendResponse(socket, renderTemplate("<p>Вы вышли из системы</p>"));
        return;
    }
    
    QString content;
    
    if (cleanPath == "/" || cleanPath == "/index.html") {
        content = generateHomeContent();
    }
    else if (cleanPath == "/complexes") {
        content = generateAllComplexesContent();
    }
    else if (cleanPath == "/search") {
        QString searchTerm = query.queryItemValue("q");
        if (searchTerm.isEmpty()) {
            content = generateSearchForm();
        } else {
            content = generateSearchContent(searchTerm);
        }
    }
    else if (cleanPath == "/expiring") {
        content = generateExpiringContent(30);
    }
    else if (cleanPath == "/stats") {
        QString json = getStatisticsJSON();
        QString response = QString(
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: application/json\r\n"
            "Content-Length: %1\r\n"
            "\r\n"
            "%2"
        ).arg(json.toUtf8().size()).arg(json);
        
        socket->write(response.toUtf8());
        socket->close();
        return;
    }
    else if (cleanPath == "/health") {
        sendResponse(socket, "OK", 200);
        return;
    }
    else if (cleanPath == "/profile") {
        content = generateProfileContent();
    }
    else if (cleanPath == "/add-form") {
        content = generateAddFormContent();
    }
    else if (cleanPath == "/delete-form") {
        content = generateDeleteFormContent();
    }
    else if (cleanPath == "/export-form") {
        content = generateExportFormContent();
    }
    else if (cleanPath == "/export") {
        handleExportToFile(socket, QUrlQuery());
        return;
    }
    else if (cleanPath == "/register") {
        content = generateRegisterFormContent();
    }
    else if (cleanPath == "/login") {
        content = generateLoginFormContent();
    }
    else if (cleanPath == "/cve") {
        content = generateCVEListContent();
    }
    else if (cleanPath == "/add-cve-form") {
        content = generateCVEFormContent();
    }
    else if (cleanPath == "/critical-cve") {
        content = generateCriticalCVEContent();
    }
    else if (cleanPath == "/cve-details") {
        QString idStr = query.queryItemValue("id");
        bool ok;
        int cveId = idStr.toInt(&ok);
        if (ok && cveId > 0) {
            content = generateCVEDetailsContent(cveId);
        } else {
            content = generateNotFoundContent();
        }
    }
    else if (cleanPath == "/audit") {
        content = generateAuditContent();
    }
    else if (cleanPath == "/update-date-form") {
        QString idStr = query.queryItemValue("id");
        bool ok;
        int complexId = idStr.toInt(&ok);
        if (ok && complexId > 0) {
            content = generateUpdateDateFormContent(complexId);
        } else {
            content = generateUpdateDateFormContent(0);
        }
    }
    else {
        content = generateNotFoundContent();
    }
    
    QString html = renderTemplate(content);
    sendResponse(socket, html);
}

QString WebServer::generateAuditContent()
{
    try {
        string result = dbManager->getAuditLogs(50);
        QString data = QString::fromStdString(result);
        
        QString html = QString(
            "<div class=\"card\">\n"
            "    <h2><i class=\"fas fa-history\"></i> Журнал аудита</h2>\n"
            "    <p>Последние 50 действий в системе. Показывает кто, что и когда сделал.</p>\n"
            "    \n"
            "    <div style=\"display: flex; gap: 10px; margin: 20px 0; flex-wrap: wrap;\">\n"
            "        <a href=\"/complexes\" class=\"btn\" style=\"background:#2979ff; color:white; padding:10px 20px; border-radius:5px; text-decoration:none;\">\n"
            "            <i class=\"fas fa-server\"></i> К комплексам\n"
            "        </a>\n"
            "        <a href=\"/cve\" class=\"btn\" style=\"background:#d9534f; color:white; padding:10px 20px; border-radius:5px; text-decoration:none;\">\n"
            "            <i class=\"fas fa-bug\"></i> К CVE\n"
            "        </a>\n"
            "        <a href=\"/\" class=\"btn\" style=\"background:#6c757d; color:white; padding:10px 20px; border-radius:5px; text-decoration:none;\">\n"
            "            <i class=\"fas fa-home\"></i> На главную\n"
            "        </a>\n"
            "    </div>\n"
            "</div>\n"
            "<div class=\"card\">\n"
            "    <div style=\"overflow-x: auto;\">\n"
            "        <pre style=\"background: rgba(10, 25, 47, 0.8); padding: 20px; border-radius: 8px; border: 1px solid #1e3a5f; color: #e0e0e0; white-space: pre-wrap; font-family: monospace; font-size: 14px;\">\n"
            "%1\n"
            "        </pre>\n"
            "    </div>\n"
            "    \n"
            "    <div style=\"margin-top: 20px; padding: 15px; background: rgba(41, 121, 255, 0.1); border-left: 4px solid #2979ff; border-radius: 5px;\">\n"
            "        <h4 style=\"color: #2979ff; margin: 0;\"><i class=\"fas fa-info-circle\"></i> Пояснение цветов:</h4>\n"
            "        <ul style=\"margin: 10px 0; padding-left: 20px; color: #e0e0e0;\">\n"
            "            <li><span style=\"color:#4caf50; font-weight:bold;\">ADD/CREATE</span> - Добавление объектов</li>\n"
            "            <li><span style=\"color:#f44336; font-weight:bold;\">DELETE/REMOVE</span> - Удаление объектов</li>\n"
            "            <li><span style=\"color:#2196f3; font-weight:bold;\">UPDATE/MODIFY</span> - Изменение объектов</li>\n"
            "            <li><span style=\"color:#9c27b0; font-weight:bold;\">LOGIN/REGISTER</span> - Авторизация и регистрация</li>\n"
            "            <li><span style=\"color:#607d8b; font-weight:bold;\">SYSTEM</span> - Системные события</li>\n"
            "        </ul>\n"
            "    </div>\n"
            "</div>"
        ).arg(escapeHTML(data));
        
        return html;
        
    } catch (const std::exception &e) {
        return QString(
            "<div class=\"card\" style=\"text-align:center; padding:40px;\">\n"
            "    <h3 style=\"color:#f44336;\">Ошибка загрузки журнала аудита</h3>\n"
            "    <p>%1</p>\n"
            "    <a href=\"/\" class=\"btn\">Вернуться на главную</a>\n"
            "</div>"
        ).arg(e.what());
    }
}
