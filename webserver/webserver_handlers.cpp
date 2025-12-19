#include "webserver.h"
#include <iostream>
#include <QCryptographicHash>
#include <QJsonObject>
#include <QJsonDocument>
#include <QUrl>
#include <QDateTime>

using namespace std;

QString hashPassword(const QString& password) {
    QByteArray hash = QCryptographicHash::hash(
        password.toUtf8(), 
        QCryptographicHash::Sha256
    );
    return QString(hash.toHex());
}

void WebServer::handleRegister(QTcpSocket *socket, const QUrlQuery &postData)
{
    QString username = postData.queryItemValue("username");
    QString email = QUrl::fromPercentEncoding(postData.queryItemValue("email").toUtf8());
    QString password = postData.queryItemValue("password");
    
    if (username.isEmpty() || email.isEmpty() || password.isEmpty()) {
        QString error = "{\"success\": false, \"message\": \"Все поля обязательны\"}";
        sendJsonResponse(socket, error, 400);
        return;
    }
    
    try {
        if (dbManager->userExists(username.toStdString(), email.toStdString())) {
            QString error = "{\"success\": false, \"message\": \"Пользователь уже существует\"}";
            sendJsonResponse(socket, error, 400);
            return;
        }
        
        QString passwordHash = hashPassword(password);
        
        std::string result = dbManager->addUser(
            username.toStdString(),
            email.toStdString(),
            passwordHash.toStdString()
        );
        
        string ip = socket->peerAddress().toString().toStdString();
        string userId = "unknown";
        
        if (result.find("ID:") != std::string::npos) {
            size_t pos = result.find("ID:") + 3;
            userId = result.substr(pos);
            if (userId.find(" ") != std::string::npos) {
                userId = userId.substr(0, userId.find(" "));
            }
        }
        
        dbManager->logAudit(username.toStdString(), "WEB_REGISTER", "user", 
                           userId,
                           "Registered via web: " + email.toStdString(), ip);
        
        QString success = QString("{\n"
            "\"success\": true,\n"
            "\"message\": \"Регистрация успешна\",\n"
            "\"username\": \"%1\",\n"
            "\"email\": \"%2\",\n"
            "\"token\": \"user_token_%3\"\n"
        "}").arg(username).arg(email).arg(QDateTime::currentMSecsSinceEpoch());
        
        sendJsonResponse(socket, success, 200);
        
    } catch (const std::exception &e) {
        QString error = QString("{\"success\": false, \"message\": \"Ошибка: %1\"}").arg(e.what());
        sendJsonResponse(socket, error, 500);
    }
}

void WebServer::handleLogin(QTcpSocket *socket, const QUrlQuery &postData)
{
    QString username = postData.queryItemValue("username");
    QString password = postData.queryItemValue("password");
    
    if (username.isEmpty() || password.isEmpty()) {
        QString error = "{\"success\": false, \"message\": \"Все поля обязательны\"}";
        sendJsonResponse(socket, error, 400);
        return;
    }
    
    try {
        QString passwordHash = hashPassword(password);
        
        std::string result = dbManager->validateUser(
            username.toStdString(),
            passwordHash.toStdString()
        );
        
        QString resultStr = QString::fromStdString(result);
        
        if (resultStr.startsWith("OK:")) {
            QStringList parts = resultStr.split(":");
            if (parts.size() >= 4) {
                QString userId = parts[1];
                QString username = parts[2];
                QString email = parts[3];
                
                string ip = socket->peerAddress().toString().toStdString();
                dbManager->logAudit(username.toStdString(), "WEB_LOGIN_SUCCESS", "user", 
                                   userId.toStdString(), "Logged in via web", ip);
                
                QString success = QString("{\n"
                    "\"success\": true,\n"
                    "\"message\": \"Вход выполнен\",\n"
                    "\"username\": \"%1\",\n"
                    "\"email\": \"%2\",\n"
                    "\"user_id\": \"%3\",\n"
                    "\"token\": \"auth_token_%4\"\n"
                "}").arg(username).arg(email).arg(userId).arg(QDateTime::currentMSecsSinceEpoch());
                
                sendJsonResponse(socket, success, 200);
                return;
            }
        }
        
        string ip = socket->peerAddress().toString().toStdString();
        dbManager->logAudit(username.toStdString(), "WEB_LOGIN_FAILED", "user", 
                           "", "Failed login attempt via web", ip);
        
        QString error = "{\"success\": false, \"message\": \"Неверные данные\"}";
        sendJsonResponse(socket, error, 401);
        
    } catch (const std::exception &e) {
        QString error = QString("{\"success\": false, \"message\": \"Ошибка: %1\"}").arg(e.what());
        sendJsonResponse(socket, error, 500);
    }
}

void WebServer::handleAddComplex(QTcpSocket *socket, const QUrlQuery &postData)
{
    QString name = postData.queryItemValue("name");
    QString vendor = postData.queryItemValue("vendor");
    QString model = postData.queryItemValue("model");
    QString ip = postData.queryItemValue("ip");
    QString version = postData.queryItemValue("version");
    QString status = postData.queryItemValue("status");
    QString expiration = postData.queryItemValue("expiration");
    
    if (name.isEmpty()) {
        QString html = renderTemplate("<div class='card'><h3 style='color:#dc3545;'>Ошибка: Название обязательно</h3></div>");
        sendResponse(socket, html, 400);
        return;
    }
    
    try {
        std::string result = dbManager->addComplex(
            name.toStdString(),
            vendor.toStdString(),
            model.toStdString(),
            ip.toStdString(),
            version.toStdString(),
            status.toStdString(),
            expiration.toStdString()
        );
        
        string clientIp = socket->peerAddress().toString().toStdString();
        string complexId = "unknown";
        
        if (result.find("ID:") != std::string::npos) {
            size_t pos = result.find("ID:") + 3;
            complexId = result.substr(pos);
            if (complexId.find(" ") != std::string::npos) {
                complexId = complexId.substr(0, complexId.find(" "));
            }
        }
        
        dbManager->logAudit("web_user", "WEB_ADD_COMPLEX", "complex", 
                           complexId,
                           "Added via web: " + name.toStdString() + 
                           " (Vendor: " + vendor.toStdString() + 
                           ", Model: " + model.toStdString() + ")", clientIp);
        
        QString redirect = QString(
            "HTTP/1.1 302 Found\r\n"
            "Location: /complexes\r\n"
            "\r\n"
        );
        socket->write(redirect.toUtf8());
        socket->close();
        
    } catch (const std::exception &e) {
        QString html = renderTemplate(QString("<div class='card'><h3 style='color:#dc3545;'>Ошибка: %1</h3></div>").arg(e.what()));
        sendResponse(socket, html, 500);
    }
}

void WebServer::handleDeleteComplex(QTcpSocket *socket, const QUrlQuery &postData)
{
    QString idStr = postData.queryItemValue("id");
    
    if (idStr.isEmpty()) {
        QString html = renderTemplate("<div class='card'><h3 style='color:#dc3545;'>Ошибка: ID обязателен</h3></div>");
        sendResponse(socket, html, 400);
        return;
    }
    
    bool ok;
    int id = idStr.toInt(&ok);
    if (!ok || id <= 0) {
        QString html = renderTemplate("<div class='card'><h3 style='color:#dc3545;'>Ошибка: Неверный ID</h3></div>");
        sendResponse(socket, html, 400);
        return;
    }
    
    try {
        // Проверка существования комплекса перед удалением
        bool complexExists = false;
        QString complexName = "";
        QString complexIdFound = "";
        
        try {
            std::string allComplexes = dbManager->getAllComplexes();
            QString data = QString::fromStdString(allComplexes);
            QStringList lines = data.split('\n');
            
            for (const QString &line : lines) {
                QString trimmedLine = line.trimmed();
                
                // Ищем строку, которая начинается с "ID:"
                if (trimmedLine.startsWith("ID:")) {
                    // Извлекаем ID из строки
                    QString idPart = trimmedLine.mid(3).trimmed();
                    
                    // Берем только первое слово/число после "ID:"
                    QStringList idParts = idPart.split(QRegularExpression("\\s+"));
                    if (!idParts.isEmpty()) {
                        QString foundId = idParts[0].trimmed();
                        
                        // Проверяем, совпадает ли ID
                        if (foundId == idStr) {
                            complexExists = true;
                            complexIdFound = foundId;
                            
                            // Извлекаем название комплекса
                            QStringList parts = line.split("|");
                            for (const QString &part : parts) {
                                QString trimmedPart = part.trimmed();
                                if (trimmedPart.startsWith("Название:")) {
                                    complexName = trimmedPart.mid(9).trimmed();
                                    break;
                                }
                            }
                            break;
                        }
                    }
                }
            }
        } catch (...) {
            // Если не удалось проверить существование, продолжим с осторожностью
            complexExists = true;
        }
        
        // Если комплекс не найден, возвращаем ошибку
        if (!complexExists) {
            QString message = QString(
                "<div class=\"card\" style=\"text-align:center;\">\n"
                "    <h3 style=\"color:#dc3545;\">✗ Комплекс не найден</h3>\n"
                "    <p>Комплекс с ID <strong>%1</strong> не существует в системе.</p>\n"
                "    <div style=\"margin-top: 20px;\">\n"
                "        <a href=\"/complexes\" class=\"btn\" style=\"background:#2979ff; color:white; padding:12px 24px; border-radius:5px; text-decoration:none; margin-right:10px;\">\n"
                "            <i class=\"fas fa-list\"></i> Просмотреть все комплексы\n"
                "        </a>\n"
                "        <a href=\"/delete-form\" class=\"btn\" style=\"background:#6c757d; color:white; padding:12px 24px; border-radius:5px; text-decoration:none;\">\n"
                "            <i class=\"fas fa-redo\"></i> Попробовать снова\n"
                "        </a>\n"
                "    </div>\n"
                "</div>"
            ).arg(id);
            
            // Логируем попытку удаления несуществующего комплекса
            string clientIp = socket->peerAddress().toString().toStdString();
            dbManager->logAudit("web_user", "WEB_DELETE_COMPLEX_FAILED", "complex", 
                               idStr.toStdString(), 
                               "Attempted to delete non-existent complex", clientIp);
            
            sendResponse(socket, renderTemplate(message));
            return;
        }
        
        // Если комплекс существует, продолжаем с удалением
        std::string result = dbManager->deleteComplex(id);
        
        string clientIp = socket->peerAddress().toString().toStdString();
        string complexInfo = "Complex ID: " + std::to_string(id);
        
        if (!complexName.isEmpty()) {
            complexInfo = "Комплекс: " + complexName.toStdString() + " (ID: " + std::to_string(id) + ")";
        }
        
        dbManager->logAudit("web_user", "WEB_DELETE_COMPLEX", "complex", 
                           idStr.toStdString(), 
                           "Deleted via web. " + complexInfo, clientIp);
        
        QString message = QString(
            "<div class=\"card\" style=\"text-align:center;\">\n"
            "    <h3 style=\"color:#28a745;\">✓ Удалено</h3>\n"
            "    <p>Комплекс <strong>%1</strong> (ID: %2) успешно удален.</p>\n"
            "    <div style=\"margin-top: 20px;\">\n"
            "        <a href=\"/complexes\" class=\"btn\" style=\"background:#2979ff; color:white; padding:12px 24px; border-radius:5px; text-decoration:none; margin-right:10px;\">\n"
            "            <i class=\"fas fa-list\"></i> Вернуться к списку\n"
            "        </a>\n"
            "        <a href=\"/\" class=\"btn\" style=\"background:#17a2b8; color:white; padding:12px 24px; border-radius:5px; text-decoration:none;\">\n"
            "            <i class=\"fas fa-home\"></i> На главную\n"
            "        </a>\n"
            "    </div>\n"
            "</div>"
        ).arg(escapeHTML(complexName)).arg(id);
        
        sendResponse(socket, renderTemplate(message));
        
    } catch (const std::exception &e) {
        QString message = QString(
            "<div class=\"card\" style=\"text-align:center;\">\n"
            "    <h3 style=\"color:#dc3545;\">✗ Ошибка удаления</h3>\n"
            "    <p>Не удалось удалить комплекс: %1</p>\n"
            "    <div style=\"margin-top: 20px;\">\n"
            "        <a href=\"/delete-form\" class=\"btn\" style=\"background:#6c757d; color:white; padding:12px 24px; border-radius:5px; text-decoration:none; margin-right:10px;\">\n"
            "            <i class=\"fas fa-redo\"></i> Попробовать снова\n"
            "        </a>\n"
            "        <a href=\"/complexes\" class=\"btn\" style=\"background:#17a2b8; color:white; padding:12px 24px; border-radius:5px; text-decoration:none;\">\n"
            "            <i class=\"fas fa-list\"></i> К списку комплексов\n"
            "        </a>\n"
            "    </div>\n"
            "</div>"
        ).arg(e.what());
        
        sendResponse(socket, renderTemplate(message));
    }
}

void WebServer::handleExportToFile(QTcpSocket *socket, const QUrlQuery &postData)
{
    Q_UNUSED(postData);
    
    try {
        std::string result = dbManager->getAllComplexes();
        QString data = QString::fromStdString(result);
        
        QString exportText;
        exportText += "===================================================\n";
        exportText += "     ЭКСПОРТ КОМПЛЕКСОВ БЕЗОПАСНОСТИ\n";
        exportText += "===================================================\n\n";
        exportText += QString("Дата экспорта: %1\n").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
        exportText += QString("Всего записей: %1\n\n").arg(data.count("ID:"));
        
        QList<ComplexData> complexes = parseComplexesFromDB(result);
        
        for (const ComplexData &c : complexes) {
            exportText += QString("┌─────────────────────────────────────────────────\n");
            exportText += QString("│ ID: %1\n").arg(c.id);
            exportText += QString("│ Название: %1\n").arg(c.name);
            exportText += QString("│ Производитель: %1\n").arg(c.vendor);
            exportText += QString("│ Модель: %1\n").arg(c.model);
            exportText += QString("│ IP-адрес: %1\n").arg(c.ip);
            exportText += QString("│ Версия ПО: %1\n").arg(c.version);
            exportText += QString("│ Статус: %1\n").arg(c.status);
            exportText += QString("│ Дата истечения: %1\n").arg(c.expiration);
            
            if (!c.expiration.isEmpty() && c.expiration != "не указано") {
                QDate expDate = QDate::fromString(c.expiration, "yyyy-MM-dd");
                if (expDate.isValid()) {
                    int daysLeft = QDate::currentDate().daysTo(expDate);
                    if (daysLeft >= 0) {
                        exportText += QString("│ Осталось дней: %1\n").arg(daysLeft);
                    } else {
                        exportText += QString("│ ПРОСРОЧЕНО на %1 дней!\n").arg(-daysLeft);
                    }
                }
            }
            exportText += QString("└─────────────────────────────────────────────────\n\n");
        }
        
        exportText += "===================================================\n";
        exportText += "Конец файла экспорта\n";
        exportText += "===================================================\n";
        
        QString fileName = QString("security_complexes_export_%1.txt")
                           .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd_HH-mm-ss"));
        
        string clientIp = socket->peerAddress().toString().toStdString();
        dbManager->logAudit("web_user", "WEB_EXPORT_DATA", "system", 
                           "0",
                           "Exported " + std::to_string(complexes.size()) + 
                           " complexes to file: " + fileName.toStdString(), clientIp);
        
        QString response = QString(
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/plain; charset=utf-8\r\n"
            "Content-Disposition: attachment; filename=\"%1\"\r\n"
            "Content-Length: %2\r\n"
            "\r\n"
            "%3"
        ).arg(fileName)
         .arg(exportText.toUtf8().size())
         .arg(exportText);
        
        socket->write(response.toUtf8());
        socket->close();
        
    } catch (const std::exception &e) {
        QString error = QString(
            "<div class=\"card\" style=\"text-align:center;\">\n"
            "    <h3 style=\"color:#dc3545;\">✗ Ошибка экспорта</h3>\n"
            "    <p>Не удалось экспортировать данные: %1</p>\n"
            "    <a href=\"/complexes\" class=\"btn\">Вернуться</a>\n"
            "</div>"
        ).arg(e.what());
        
        sendResponse(socket, renderTemplate(error));
    }
}

void WebServer::sendJsonResponse(QTcpSocket *socket, const QString &json, int statusCode)
{
    QString statusText = "OK";
    if (statusCode == 400) statusText = "Bad Request";
    else if (statusCode == 401) statusText = "Unauthorized";
    else if (statusCode == 500) statusText = "Internal Server Error";
    
    QString response = QString(
        "HTTP/1.1 %1 %2\r\n"
        "Content-Type: application/json\r\n"
        "Content-Length: %3\r\n"
        "Connection: close\r\n"
        "\r\n"
        "%4"
    ).arg(statusCode).arg(statusText).arg(json.toUtf8().size()).arg(json);
    
    socket->write(response.toUtf8());
    socket->close();
}

void WebServer::handleAddCVE(QTcpSocket *socket, const QUrlQuery &postData)
{
    QString cveId = postData.queryItemValue("cve_id");
    int complexId = postData.queryItemValue("complex_id").toInt();
    QString severity = postData.queryItemValue("severity");
    double cvssScore = postData.queryItemValue("cvss_score").toDouble();
    QString description = postData.queryItemValue("description");
    QString affectedVersions = postData.queryItemValue("affected_versions");
    QString mitigation = postData.queryItemValue("mitigation");
    QString status = postData.queryItemValue("status");
    QString reportedBy = postData.queryItemValue("reported_by");
    QString notes = postData.queryItemValue("notes");
    
    if (cveId.isEmpty()) {
        QString html = renderTemplate("<div class='card'><h3 style='color:#dc3545;'>Ошибка: CVE ID обязателен</h3></div>");
        sendResponse(socket, html, 400);
        return;
    }
    
    try {
        std::string result = dbManager->addCVEManual(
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
        
        string clientIp = socket->peerAddress().toString().toStdString();
        string cveRecordId = "unknown";
        
        if (result.find("ID:") != std::string::npos) {
            size_t pos = result.find("ID:") + 3;
            cveRecordId = result.substr(pos);
            if (cveRecordId.find(" ") != std::string::npos) {
                cveRecordId = cveRecordId.substr(0, cveRecordId.find(" "));
            }
        }
        
        dbManager->logAudit("web_user", "WEB_ADD_CVE", "cve", 
                           cveId.toStdString(),
                           "Added via web for complex: " + std::to_string(complexId) + 
                           " (Severity: " + severity.toStdString() + 
                           ", CVSS: " + std::to_string(cvssScore) + ")", clientIp);
        
        QString redirect = QString(
            "HTTP/1.1 302 Found\r\n"
            "Location: /cve\r\n"
            "\r\n"
        );
        socket->write(redirect.toUtf8());
        socket->close();
        
    } catch (const std::exception &e) {
        QString html = renderTemplate(QString("<div class='card'><h3 style='color:#dc3545;'>Ошибка: %1</h3></div>").arg(e.what()));
        sendResponse(socket, html, 500);
    }
}

void WebServer::handleDeleteCVE(QTcpSocket *socket, const QUrlQuery &postData)
{
    QString idStr = postData.queryItemValue("id");
    
    if (idStr.isEmpty()) {
        QString html = renderTemplate("<div class='card'><h3 style='color:#dc3545;'>Ошибка: CVE ID обязателен</h3></div>");
        sendResponse(socket, html, 400);
        return;
    }
    
    bool ok;
    int id = idStr.toInt(&ok);
    if (!ok || id <= 0) {
        QString html = renderTemplate("<div class='card'><h3 style='color:#dc3545;'>Ошибка: Неверный CVE ID</h3></div>");
        sendResponse(socket, html, 400);
        return;
    }
    
    try {
        // Проверка существования CVE перед удалением
        bool cveExists = false;
        QString cveId = "";
        QString foundId = "";
        
        try {
            std::string allCVEs = dbManager->getAllCVEs();
            QString data = QString::fromStdString(allCVEs);
            QStringList lines = data.split('\n');
            
            for (const QString &line : lines) {
                QString trimmedLine = line.trimmed();
                
                // Ищем строку, которая начинается с "ID:"
                if (trimmedLine.startsWith("ID:")) {
                    // Извлекаем ID из строки
                    QString idPart = trimmedLine.mid(3).trimmed();
                    
                    // Берем только первое слово/число после "ID:"
                    QStringList idParts = idPart.split(QRegularExpression("\\s+"));
                    if (!idParts.isEmpty()) {
                        foundId = idParts[0].trimmed();
                        
                        // Проверяем, совпадает ли ID
                        if (foundId == idStr) {
                            cveExists = true;
                            
                            // Извлекаем CVE ID
                            QStringList parts = line.split("|");
                            for (const QString &part : parts) {
                                QString trimmedPart = part.trimmed();
                                if (trimmedPart.contains("CVE-")) {
                                    QStringList words = trimmedPart.split(" ");
                                    for (const QString &word : words) {
                                        if (word.contains("CVE-")) {
                                            cveId = word;
                                            break;
                                        }
                                    }
                                }
                                if (!cveId.isEmpty()) break;
                            }
                            break;
                        }
                    }
                }
            }
        } catch (...) {
            // Если не удалось проверить существование, продолжим с осторожностью
            cveExists = true;
        }
        
        // Если CVE не найден, возвращаем ошибку
        if (!cveExists) {
            QString message = QString(
                "<div class=\"card\" style=\"text-align:center;\">\n"
                "    <h3 style=\"color:#dc3545;\">✗ CVE запись не найдена</h3>\n"
                "    <p>Запись CVE с ID <strong>%1</strong> не существует в системе.</p>\n"
                "    <div style=\"margin-top: 20px;\">\n"
                "        <a href=\"/cve\" class=\"btn\" style=\"background:#2979ff; color:white; padding:12px 24px; border-radius:5px; text-decoration:none; margin-right:10px;\">\n"
                "            <i class=\"fas fa-list\"></i> Просмотреть все CVE\n"
                "        </a>\n"
                "        <a href=\"/cve\" class=\"btn\" style=\"background:#6c757d; color:white; padding:12px 24px; border-radius:5px; text-decoration:none;\">\n"
                "            <i class=\"fas fa-redo\"></i> Вернуться к списку\n"
                "        </a>\n"
                "    </div>\n"
                "</div>"
            ).arg(id);
            
            // Логируем попытку удаления несуществующей CVE
            string clientIp = socket->peerAddress().toString().toStdString();
            dbManager->logAudit("web_user", "WEB_DELETE_CVE_FAILED", "cve", 
                               idStr.toStdString(), 
                               "Attempted to delete non-existent CVE record", clientIp);
            
            sendResponse(socket, renderTemplate(message));
            return;
        }
        
        // Если CVE существует, продолжаем с удалением
        std::string result = dbManager->deleteCVE(id);
        
        string clientIp = socket->peerAddress().toString().toStdString();
        string cveInfo = "CVE Record ID: " + std::to_string(id);
        
        if (!cveId.isEmpty()) {
            cveInfo = "CVE ID: " + cveId.toStdString() + " (Record ID: " + std::to_string(id) + ")";
        }
        
        dbManager->logAudit("web_user", "WEB_DELETE_CVE", "cve", 
                           idStr.toStdString(), 
                           "Deleted via web. " + cveInfo, clientIp);
        
        QString redirect = QString(
            "HTTP/1.1 302 Found\r\n"
            "Location: /cve\r\n"
            "\r\n"
        );
        socket->write(redirect.toUtf8());
        socket->close();
        
    } catch (const std::exception &e) {
        QString message = QString(
            "<div class=\"card\" style=\"text-align:center;\">\n"
            "    <h3 style=\"color:#dc3545;\">✗ Ошибка удаления</h3>\n"
            "    <p>Не удалось удалить CVE: %1</p>\n"
            "    <a href=\"/cve\" class=\"btn\">Вернуться к списку CVE</a>\n"
            "</div>"
        ).arg(e.what());
        
        sendResponse(socket, renderTemplate(message));
    }
}

void WebServer::handleUpdateExpiration(QTcpSocket *socket, const QUrlQuery &postData)
{
    QString complexIdStr = postData.queryItemValue("complex_id");
    QString newExpiration = postData.queryItemValue("new_expiration");
    QString reason = postData.queryItemValue("reason");
    
    if (complexIdStr.isEmpty()) {
        QString html = renderTemplate("<div class='card'><h3 style='color:#dc3545;'>Ошибка: ID комплекса обязателен</h3></div>");
        sendResponse(socket, html, 400);
        return;
    }
    
    bool ok;
    int complexId = complexIdStr.toInt(&ok);
    if (!ok || complexId <= 0) {
        QString html = renderTemplate("<div class='card'><h3 style='color:#dc3545;'>Ошибка: Неверный ID комплекса</h3></div>");
        sendResponse(socket, html, 400);
        return;
    }
    
    try {
        // Проверка существования комплекса
        bool complexExists = false;
        QString complexName = "";
        
        std::string allComplexes = dbManager->getAllComplexes();
        QString data = QString::fromStdString(allComplexes);
        QStringList lines = data.split('\n');
        
        for (const QString &line : lines) {
            QString trimmedLine = line.trimmed();
            
            if (trimmedLine.startsWith("ID:")) {
                QString idPart = trimmedLine.mid(3).trimmed();
                QStringList idParts = idPart.split(QRegularExpression("\\s+"));
                
                if (!idParts.isEmpty() && idParts[0].trimmed() == complexIdStr) {
                    complexExists = true;
                    
                    // Извлекаем название комплекса
                    QStringList parts = line.split("|");
                    for (const QString &part : parts) {
                        QString trimmedPart = part.trimmed();
                        if (trimmedPart.startsWith("Название:")) {
                            complexName = trimmedPart.mid(9).trimmed();
                            break;
                        }
                    }
                    break;
                }
            }
        }
        
        if (!complexExists) {
            QString message = QString(
                "<div class=\"card\" style=\"text-align:center;\">\n"
                "    <h3 style=\"color:#dc3545;\">✗ Комплекс не найден</h3>\n"
                "    <p>Комплекс с ID <strong>%1</strong> не существует в системе.</p>\n"
                "    <div style=\"margin-top: 20px;\">\n"
                "        <a href=\"/complexes\" class=\"btn\" style=\"background:#2979ff; color:white; padding:12px 24px; border-radius:5px; text-decoration:none;\">\n"
                "            <i class=\"fas fa-list\"></i> Вернуться к списку\n"
                "        </a>\n"
                "    </div>\n"
                "</div>"
            ).arg(complexId);
            
            sendResponse(socket, renderTemplate(message));
            return;
        }
        
        // Используем метод updateExpirationDate из DatabaseManager
        std::string expirationStd = newExpiration.isEmpty() ? "" : newExpiration.toStdString();
        std::string result = dbManager->updateExpirationDate(complexId, expirationStd);
        
        // Проверяем результат обновления
        if (result.find("Ошибка") != std::string::npos || 
            result.find("не найден") != std::string::npos) {
            throw std::runtime_error(result);
        }
        
        // Логируем действие
        string clientIp = socket->peerAddress().toString().toStdString();
        string auditMessage = "Updated expiration date for complex: " + complexName.toStdString() + 
                             " (ID: " + std::to_string(complexId) + ") to " + 
                             (newExpiration.isEmpty() ? "не указано" : newExpiration.toStdString());
        
        if (!reason.isEmpty()) {
            auditMessage += ". Reason: " + reason.toStdString();
        }
        
        dbManager->logAudit("web_user", "WEB_UPDATE_EXPIRATION", "complex", 
                           complexIdStr.toStdString(), 
                           auditMessage, clientIp);
        
        QString message = QString(
            "<div class=\"card\" style=\"text-align:center;\">\n"
            "    <h3 style=\"color:#28a745;\">✓ Дата обновлена</h3>\n"
            "    <p>Дата истечения для комплекса <strong>%1</strong> (ID: %2) успешно обновлена.</p>\n"
            "    <p><strong>Новая дата:</strong> %3</p>\n"
            "    <p><strong>Причина:</strong> %4</p>\n"
            "    <div style=\"margin-top: 20px;\">\n"
            "        <a href=\"/complexes\" class=\"btn\" style=\"background:#2979ff; color:white; padding:12px 24px; border-radius:5px; text-decoration:none; margin-right:10px;\">\n"
            "            <i class=\"fas fa-list\"></i> Вернуться к списку\n"
            "        </a>\n"
            "        <a href=\"/update-date-form?id=%2\" class=\"btn\" style=\"background:#17a2b8; color:white; padding:12px 24px; border-radius:5px; text-decoration:none;\">\n"
            "            <i class=\"fas fa-edit\"></i> Редактировать еще раз\n"
            "        </a>\n"
            "    </div>\n"
            "</div>"
        ).arg(escapeHTML(complexName)).arg(complexId).arg(escapeHTML(newExpiration.isEmpty() ? "не указано" : newExpiration)).arg(escapeHTML(reason.isEmpty() ? "не указана" : reason));
        
        sendResponse(socket, renderTemplate(message));
        
    } catch (const std::exception &e) {
        QString message = QString(
            "<div class=\"card\" style=\"text-align:center;\">\n"
            "    <h3 style=\"color:#dc3545;\">✗ Ошибка обновления</h3>\n"
            "    <p>Не удалось обновить дату истечения: %1</p>\n"
            "    <div style=\"margin-top: 20px;\">\n"
            "        <a href=\"/update-date-form?id=%2\" class=\"btn\" style=\"background:#6c757d; color:white; padding:12px 24px; border-radius:5px; text-decoration:none; margin-right:10px;\">\n"
            "            <i class=\"fas fa-redo\"></i> Попробовать снова\n"
            "        </a>\n"
            "        <a href=\"/complexes\" class=\"btn\" style=\"background:#17a2b8; color:white; padding:12px 24px; border-radius:5px; text-decoration:none;\">\n"
            "            <i class=\"fas fa-list\"></i> К списку комплексов\n"
            "        </a>\n"
            "    </div>\n"
            "</div>"
        ).arg(e.what()).arg(complexId);
        
        sendResponse(socket, renderTemplate(message));
    }
}

QString WebServer::getStatisticsJSON()
{
    try {
        // Получаем все комплексы и парсим их в структурированный вид
        std::string result = dbManager->getAllComplexes();
        QList<ComplexData> complexes = parseComplexesFromDB(result);
        
        int total = complexes.size();
        int active = 0;
        
        // Корректно считаем активные
        for (const ComplexData &c : complexes) {
            QString status = c.status.toLower();
            if (status.contains("активен") || 
                status == "active" ||
                status.contains("активный")) {
                active++;
            }
        }
        
        // Получаем истекающие комплексы
        std::string expiringResult = dbManager->getExpiringComplexes(30);
        QString expiringData = QString::fromStdString(expiringResult);
        
        // Парсим истекающие комплексы
        int expiring = 0;
        QStringList expiringLines = expiringData.split('\n');
        
        // Более надежный подсчет истекающих
        for (const QString &line : expiringLines) {
            // Ищем строки, которые начинаются с "ID:" и содержат цифры
            QString trimmedLine = line.trimmed();
            if (trimmedLine.startsWith("ID:")) {
                QString idPart = trimmedLine.mid(3).trimmed();
                // Проверяем, что после "ID:" есть число
                // Используем Qt::SkipEmptyParts для Qt 6
                QStringList parts = idPart.split(' ', Qt::SkipEmptyParts);
                if (!parts.isEmpty()) {
                    bool ok;
                    parts[0].toInt(&ok);
                    if (ok) {
                        expiring++;
                    }
                }
            }
        }
        
        // Подсчет CVE
        int cveCount = 0;
        int criticalCve = 0;
        int openCve = 0;
        try {
            std::string cveResult = dbManager->getAllCVEs();
            QString cveData = QString::fromStdString(cveResult);
            QStringList cveLines = cveData.split('\n');
            
            for (const QString &line : cveLines) {
                // Ищем строки с CVE записями
                if (line.contains("ID:") && line.contains("CVE-")) {
                    cveCount++;
                    
                    QString lineLower = line.toLower();
                    if (lineLower.contains("серьезность: critical") || 
                        line.contains("🔴") ||
                        lineLower.contains("critical")) {
                        criticalCve++;
                    }
                    
                    if (lineLower.contains("статус: open") || 
                        lineLower.contains("статус: открыта") ||
                        lineLower.contains("открыт")) {
                        openCve++;
                    }
                }
            }
        } catch (...) {
            // Оставляем значения по умолчанию
        }
        
        // Подсчет записей аудита
        int auditCount = 0;
        try {
            std::string auditResult = dbManager->getAuditLogs(1000);
            QString auditData = QString::fromStdString(auditResult);
            QStringList auditLines = auditData.split('\n');
            
            for (const QString &line : auditLines) {
                // Ищем строки с ID записей аудита
                if (line.trimmed().startsWith("Запись #")) {
                    auditCount++;
                }
            }
        } catch (...) {
            // Оставляем значение по умолчанию
        }
        
        // Альтернативный метод для аудита (более надежный)
        if (auditCount == 0) {
            try {
                // Получаем все записи аудита и считаем количество записей
                std::string auditResult = dbManager->getAuditLogs(0);
                QString auditData = QString::fromStdString(auditResult);
                QStringList auditLines = auditData.split('\n');
                
                for (const QString &line : auditLines) {
                    if (line.contains("ID:") && !line.contains("ЖУРНАЛ") && 
                        !line.contains("Всего записей:")) {
                        // Проверяем, что это действительно запись с ID
                        int idPos = line.indexOf("ID:");
                        if (idPos != -1) {
                            QString idPart = line.mid(idPos + 3).trimmed();
                            bool ok;
                            idPart.toInt(&ok);
                            if (ok) {
                                auditCount++;
                            }
                        }
                    }
                }
            } catch (...) {
                auditCount = 0;
            }
        }
        
        return QString("{\"total\": %1, \"active\": %2, \"expiring\": %3, \"cve_count\": %4, \"critical_cve\": %5, \"open_cve\": %6, \"audit_count\": %7}")
                .arg(total).arg(active).arg(expiring)
                .arg(cveCount).arg(criticalCve).arg(openCve)
                .arg(auditCount);
        
    } catch (...) {
        return "{\"total\": 0, \"active\": 0, \"expiring\": 0, \"cve_count\": 0, \"critical_cve\": 0, \"open_cve\": 0, \"audit_count\": 0}";
    }
}

QString WebServer::generateCriticalCVEContent()
{
    try {
        std::string result = dbManager->getCriticalCVEs();
        QString data = QString::fromStdString(result);
        
        dbManager->logAudit("web_user", "VIEW_CRITICAL_CVE", "cve", 
                           "0", "Viewed critical CVE vulnerabilities via web");
        
        return QString(
            "<div class=\"card\">\n"
            "    <h2><i class=\"fas fa-exclamation-triangle\"></i> Критические CVE уязвимости</h2>\n"
            "    <p>Список критических и высокоуровневых уязвимостей безопасности.</p>\n"
            "</div>\n"
            "<div class=\"card\">\n"
            "    <div style=\"overflow-x: auto;\">\n"
            "        <pre style=\"background: rgba(10, 25, 47, 0.8); padding: 20px; border-radius: 8px; border: 1px solid #1e3a5f; color: #e0e0e0; white-space: pre-wrap;\">\n"
            "%1\n"
            "        </pre>\n"
            "    </div>\n"
            "</div>"
        ).arg(escapeHTML(data));
        
    } catch (const std::exception &e) {
        return QString(
            "<div class=\"card\" style=\"text-align:center; padding:40px;\">\n"
            "    <h3 style=\"color:#f44336;\">Ошибка загрузки критических CVE</h3>\n"
            "    <p>%1</p>\n"
            "    <a href=\"/cve\" class=\"btn\">Вернуться к списку CVE</a>\n"
            "</div>"
        ).arg(e.what());
    }
}
