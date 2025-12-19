// webserver_content_tables.cpp
#include "webserver.h"
#include <iostream>
#include <QDate>
#include <QUrl>
#include <QDebug>

using namespace std;

QString WebServer::generateExpiringContent(int days)
{
    QString tableRows = generateExpiringTableRows(days);
    
    if (tableRows.isEmpty()) {
        return QString(
            "<div class=\"card\">\n"
            "    <h2><i class=\"fas fa-clock\"></i> Истекающие комплексы</h2>\n"
            "    <p>Комплексы, срок действия которых истекает в течение %1 дней.</p>\n"
            "</div>\n"
            "<div class=\"card\" style=\"text-align: center; padding: 40px;\">\n"
            "    <h3><i class=\"fas fa-check-circle\"></i> Все в порядке!</h3>\n"
            "    <p>Нет комплексов с истекающим сроком в указанный период.</p>\n"
            "</div>"
        ).arg(days);
    } else {
        return QString(
            "<div class=\"card\">\n"
            "    <h2><i class=\"fas fa-clock\"></i> Истекающие комплексы</h2>\n"
            "    <p>Комплексы, срок действия которых истекает в течение %1 дней.</p>\n"
            "</div>\n"
            "<div class=\"card\">\n"
            "    <div style=\"overflow-x: auto;\">\n"
            "        <table style=\"width:100%; border-collapse:collapse; background: rgba(10, 25, 47, 0.8);\">\n"
            "            <thead>\n"
            "                <tr style=\"background: linear-gradient(135deg, #1a237e 0%, #283593 100%);\">\n"
            "                    <th style=\"padding:12px; border:1px solid #1e3a5f; color: white;\">ID</th>\n"
            "                    <th style=\"padding:12px; border:1px solid #1e3a5f; color: white;\">Название</th>\n"
            "                    <th style=\"padding:12px; border:1px solid #1e3a5f; color: white;\">Производитель</th>\n"
            "                    <th style=\"padding:12px; border:1px solid #1e3a5f; color: white;\">Дата истечения</th>\n"
            "                    <th style=\"padding:12px; border:1px solid #1e3a5f; color: white;\">Осталось дней</th>\n"
            "                </tr>\n"
            "            </thead>\n"
            "            <tbody>%2</tbody>\n"
            "        </table>\n"
            "    </div>\n"
            "</div>"
        ).arg(days).arg(tableRows);
    }
}

QString WebServer::generateAllComplexesContent()
{
    QString tableRows = generateTableRows();
    
    if (tableRows.isEmpty()) {
        return QString(
            "<div class=\"card\">\n"
            "    <h2><i class=\"fas fa-list\"></i> Все комплексы безопасности</h2>\n"
            "    <p>Полный список всех security-комплексов в системе.</p>\n"
            "    \n"
            "    <div style=\"display: flex; gap: 10px; margin: 20px 0; flex-wrap: wrap;\">\n"
            "        <a href=\"/add-form\" class=\"btn\" style=\"background:#28a745; color:white; padding:12px 24px; border-radius:5px; text-decoration:none;\">\n"
            "            <i class=\"fas fa-plus-circle\"></i> Добавить новый\n"
            "        </a>\n"
            "        <a href=\"/delete-form\" class=\"btn\" style=\"background:#dc3545; color:white; padding:12px 24px; border-radius:5px; text-decoration:none;\">\n"
            "            <i class=\"fas fa-trash-alt\"></i> Удалить комплекс\n"
            "        </a>\n"
            "        <a href=\"/export-form\" class=\"btn\" style=\"background:#17a2b8; color:white; padding:12px 24px; border-radius:5px; text-decoration:none;\">\n"
            "            <i class=\"fas fa-download\"></i> Экспорт в файл\n"
            "        </a>\n"
            "        <a href=\"/expiring\" class=\"btn\" style=\"background:#ff9800; color:white; padding:12px 24px; border-radius:5px; text-decoration:none;\">\n"
            "            <i class=\"fas fa-clock\"></i> Истекающие\n"
            "        </a>\n"
            "    </div>\n"
            "</div>\n"
            "<div class=\"card\" style=\"text-align: center; padding: 40px;\">\n"
            "    <h3><i class=\"fas fa-database\"></i> Нет данных</h3>\n"
            "    <a href=\"/add-form\" style=\"display:inline-block; background:#28a745; color:white; padding:12px 30px; border-radius:5px; text-decoration:none; margin-top:20px;\">\n"
            "        <i class=\"fas fa-plus-circle\"></i> Добавить первый комплекс\n"
            "    </a>\n"
            "</div>"
        );
    } else {
        return QString(
            "<div class=\"card\">\n"
            "    <h2><i class=\"fas fa-list\"></i> Все комплексы безопасности</h2>\n"
            "    <p>Полный список всех security-комплексов в системе.</p>\n"
            "    \n"
            "    <div style=\"display: flex; gap: 10px; margin: 20px 0; flex-wrap: wrap;\">\n"
            "        <a href=\"/add-form\" class=\"btn\" style=\"background:#28a745; color:white; padding:12px 24px; border-radius:5px; text-decoration:none;\">\n"
            "            <i class=\"fas fa-plus-circle\"></i> Добавить новый\n"
            "        </a>\n"
            "        <a href=\"/delete-form\" class=\"btn\" style=\"background:#dc3545; color:white; padding:12px 24px; border-radius:5px; text-decoration:none;\">\n"
            "            <i class=\"fas fa-trash-alt\"></i> Удалить комплекс\n"
            "        </a>\n"
            "        <a href=\"/export-form\" class=\"btn\" style=\"background:#17a2b8; color:white; padding:12px 24px; border-radius:5px; text-decoration:none;\">\n"
            "            <i class=\"fas fa-download\"></i> Экспорт в файл\n"
            "        </a>\n"
            "        <a href=\"/expiring\" class=\"btn\" style=\"background:#ff9800; color:white; padding:12px 24px; border-radius:5px; text-decoration:none;\">\n"
            "            <i class=\"fas fa-clock\"></i> Истекающие\n"
            "        </a>\n"
            "    </div>\n"
            "</div>\n"
            "<div class=\"card\">\n"
            "    <h3><i class=\"fas fa-table\"></i> Таблица комплексов</h3>\n"
            "    <div style=\"display: flex; justify-content: space-between; align-items: center; margin-bottom: 20px;\">\n"
            "        <div style=\"color: #e0e0e0;\">\n"
            "            <strong>Всего записей:</strong> %1\n"
            "        </div>\n"
            "        <form method=\"post\" action=\"/export\" style=\"display:inline;\">\n"
            "            <button type=\"submit\" class=\"btn\" style=\"background:#6c757d; color:white; padding:10px 20px; border-radius:5px; border:none; cursor:pointer;\">\n"
            "                <i class=\"fas fa-file-download\"></i> Быстрый экспорт\n"
            "            </button>\n"
            "        </form>\n"
            "    </div>\n"
            "    <div style=\"overflow-x: auto; margin-top: 20px;\">\n"
            "        <table style=\"width:100%; border-collapse:collapse; background: rgba(10, 25, 47, 0.8);\">\n"
            "            <thead>\n"
            "                <tr style=\"background: linear-gradient(135deg, #1a237e 0%, #283593 100%);\">\n"
            "                    <th style=\"padding:12px; border:1px solid #1e3a5f; text-align:left; color: white;\">ID</th>\n"
            "                    <th style=\"padding:12px; border:1px solid #1e3a5f; text-align:left; color: white;\">Название</th>\n"
            "                    <th style=\"padding:12px; border:1px solid #1e3a5f; text-align:left; color: white;\">Производитель</th>\n"
            "                    <th style=\"padding:12px; border:1px solid #1e3a5f; text-align:left; color: white;\">Модель</th>\n"
            "                    <th style=\"padding:12px; border:1px solid #1e3a5f; text-align:left; color: white;\">IP адрес</th>\n"
            "                    <th style=\"padding:12px; border:1px solid #1e3a5f; text-align:left; color: white;\">Версия</th>\n"
            "                    <th style=\"padding:12px; border:1px solid #1e3a5f; text-align:left; color: white;\">Статус</th>\n"
            "                    <th style=\"padding:12px; border:1px solid #1e3a5f; text-align:left; color: white;\">Истекает</th>\n"
            "                </tr>\n"
            "            </thead>\n"
            "            <tbody>\n"
            "                %2\n"
            "            </tbody>\n"
            "        </table>\n"
            "    </div>\n"
            "</div>"
        ).arg(QString::number(tableRows.count("<tr>")))
         .arg(tableRows);
    }
}

QString WebServer::generateTableRows()
{
    try {
        std::string result = dbManager->getAllComplexes();
        QList<ComplexData> complexes = parseComplexesFromDB(result);
        
        QString rows;
        for (const ComplexData &c : complexes) {
            QString statusColor = "#bbdefb";
            if (c.status.toLower().contains("активен") || c.status.toLower() == "active") {
                statusColor = "#4caf50";
            } else if (c.status.toLower().contains("неактивен") || c.status.toLower() == "inactive") {
                statusColor = "#f44336";
            } else if (c.status.toLower().contains("техобслуживание") || c.status.toLower() == "maintenance") {
                statusColor = "#ff9800";
            }
            
            QString expirationStyle = "";
            if (!c.expiration.isEmpty() && c.expiration != "не указано") {
                QDate expDate = QDate::fromString(c.expiration, "yyyy-MM-dd");
                if (expDate.isValid() && expDate < QDate::currentDate()) {
                    expirationStyle = "style=\"color: #f44336; font-weight: bold;\"";
                } else if (expDate.isValid() && expDate.daysTo(QDate::currentDate()) <= 7) {
                    expirationStyle = "style=\"color: #ff9800; font-weight: bold;\"";
                }
            }
            
            // Кнопка обновления даты
            QString updateButton = QString(
                "<div style=\"display: flex; align-items: center; gap: 5px;\">"
                "   <span>%1</span>"
                "   <a href=\"/update-date-form?id=%2\" title=\"Обновить дату\" "
                "      style=\"color:#2196f3; text-decoration:none; font-size:14px; margin-left:5px;\">"
                "      <i class=\"fas fa-edit\"></i>"
                "   </a>"
                "</div>"
            ).arg(escapeHTML(c.expiration.isEmpty() ? "не указано" : c.expiration)).arg(c.id);
            
            rows += QString(
                "<tr>\n"
                "    <td style=\"padding:12px; border:1px solid #1e3a5f; color: #e0e0e0;\">%1</td>\n"
                "    <td style=\"padding:12px; border:1px solid #1e3a5f; color: #e0e0e0;\"><strong>%2</strong></td>\n"
                "    <td style=\"padding:12px; border:1px solid #1e3a5f; color: #e0e0e0;\">%3</td>\n"
                "    <td style=\"padding:12px; border:1px solid #1e3a5f; color: #e0e0e0;\">%4</td>\n"
                "    <td style=\"padding:12px; border:1px solid #1e3a5f; color: #e0e0e0;\">%5</td>\n"
                "    <td style=\"padding:12px; border:1px solid #1e3a5f; color: #e0e0e0;\">%6</td>\n"
                "    <td style=\"padding:12px; border:1px solid #1e3a5f; color:%7; font-weight:bold;\">%8</td>\n"
                "    <td style=\"padding:12px; border:1px solid #1e3a5f; color: #e0e0e0;\" %9>%10</td>\n"
                "</tr>"
            ).arg(c.id)
              .arg(escapeHTML(c.name))
              .arg(escapeHTML(c.vendor))
              .arg(escapeHTML(c.model))
              .arg(escapeHTML(c.ip))
              .arg(escapeHTML(c.version))
              .arg(statusColor)
              .arg(escapeHTML(c.status))
              .arg(expirationStyle)
              .arg(updateButton);
        }
        
        return rows;
        
    } catch (const std::exception &e) {
        qDebug() << "Error generating table rows:" << e.what();
        return "";
    }
}

QString WebServer::generateSearchTableRows(const QString &searchTerm)
{
    try {
        std::string result = dbManager->searchComplexes(searchTerm.toStdString());
        QString data = QString::fromStdString(result);
        QStringList lines = data.split('\n');
        
        QString rows;
        for (const QString &line : lines) {
            if (line.contains("ID:") && line.contains("|")) {
                ComplexData c;
                QStringList parts = line.split(" | ");
                
                for (const QString &part : parts) {
                    if (part.startsWith("ID:")) c.id = part.mid(3).trimmed();
                    else if (part.startsWith("Название:")) c.name = part.mid(9).trimmed();
                    else if (part.startsWith("Производитель:")) c.vendor = part.mid(14).trimmed();
                    else if (part.startsWith("Модель:")) c.model = part.mid(7).trimmed();
                    else if (part.startsWith("IP:")) c.ip = part.mid(3).trimmed();
                    else if (part.startsWith("Версия:")) c.version = part.mid(7).trimmed();
                    else if (part.startsWith("Статус:")) c.status = part.mid(7).trimmed();
                    else if (part.startsWith("Истекает:")) {
                        c.expiration = part.mid(9).trimmed();
                        if (c.expiration.contains("(")) {
                            c.expiration = c.expiration.section("(", 0, 0).trimmed();
                        }
                    }
                }
                
                if (!c.id.isEmpty()) {
                    QString statusColor = "#bbdefb";
                    if (c.status.toLower().contains("активен") || c.status.toLower() == "active") {
                        statusColor = "#4caf50";
                    } else if (c.status.toLower().contains("неактивен") || c.status.toLower() == "inactive") {
                        statusColor = "#f44336";
                    }
                    
                    rows += QString(
                        "<tr>\n"
                        "    <td style=\"padding:12px; border:1px solid #1e3a5f; color: #e0e0e0;\">%1</td>\n"
                        "    <td style=\"padding:12px; border:1px solid #1e3a5f; color: #e0e0e0;\"><strong>%2</strong></td>\n"
                        "    <td style=\"padding:12px; border:1px solid #1e3a5f; color: #e0e0e0;\">%3</td>\n"
                        "    <td style=\"padding:12px; border:1px solid #1e3a5f; color: #e0e0e0;\">%4</td>\n"
                        "    <td style=\"padding:12px; border:1px solid #1e3a5f; color: #e0e0e0;\">%5</td>\n"
                        "    <td style=\"padding:12px; border:1px solid #1e3a5f; color:%6; font-weight:bold;\">%7</td>\n"
                        "    <td style=\"padding:12px; border:1px solid #1e3a5f; color: #e0e0e0;\">%8</td>\n"
                        "</tr>"
                    ).arg(c.id)
                      .arg(escapeHTML(c.name))
                      .arg(escapeHTML(c.vendor))
                      .arg(escapeHTML(c.model))
                      .arg(escapeHTML(c.ip))
                      .arg(statusColor)
                      .arg(escapeHTML(c.status))
                      .arg(escapeHTML(c.expiration));
                }
            }
        }
        
        return rows;
        
    } catch (const std::exception &e) {
        qDebug() << "Error generating search table rows:" << e.what();
        return "";
    }
}

QString WebServer::generateExpiringTableRows(int days)
{
    try {
        std::string result = dbManager->getExpiringComplexes(days);
        QString data = QString::fromStdString(result);
        QStringList lines = data.split('\n');
        
        QString rows;
        ComplexData c;
        int daysLeft = 0;
        bool inRecord = false;
        
        for (const QString &line : lines) {
            QString trimmed = line.trimmed();
            
            if (trimmed.isEmpty() || trimmed.contains("===") || 
                trimmed.contains("Период проверки:")) {
                continue;
            }
            
            if (trimmed.startsWith("ID:")) {
                if (inRecord && !c.id.isEmpty()) {
                    QString urgencyColor = "#e0e0e0";
                    if (daysLeft <= 7) urgencyColor = "#f44336";
                    else if (daysLeft <= 14) urgencyColor = "#ff9800";
                    
                    rows += QString(
                        "<tr>\n"
                        "    <td style=\"padding:12px; border:1px solid #1e3a5f; color:%6;\">%1</td>\n"
                        "    <td style=\"padding:12px; border:1px solid #1e3a5f; color: #e0e0e0;\">%2</td>\n"
                        "    <td style=\"padding:12px; border:1px solid #1e3a5f; color: #e0e0e0;\">%3</td>\n"
                        "    <td style=\"padding:12px; border:1px solid #1e3a5f; color: #e0e0e0;\">%4</td>\n"
                        "    <td style=\"padding:12px; border:1px solid #1e3a5f; color:%6; font-weight:bold;\">%5 дней</td>\n"
                        "</tr>"
                    ).arg(c.id)
                      .arg(escapeHTML(c.name))
                      .arg(escapeHTML(c.vendor))
                      .arg(escapeHTML(c.expiration))
                      .arg(daysLeft)
                      .arg(urgencyColor);
                }
                
                inRecord = true;
                c = ComplexData();
                c.id = trimmed.mid(3).trimmed().section(' ', 0, 0);
                daysLeft = 0;
            }
            else if (inRecord) {
                if (trimmed.startsWith("Название:")) c.name = trimmed.mid(9).trimmed();
                else if (trimmed.startsWith("Производитель:")) c.vendor = trimmed.mid(14).trimmed();
                else if (trimmed.startsWith("Истекает:")) c.expiration = trimmed.mid(9).trimmed();
                else if (trimmed.startsWith("Осталось дней:")) {
                    QString daysStr = trimmed.mid(14).trimmed();
                    daysLeft = daysStr.toInt();
                }
            }
        }
        
        if (inRecord && !c.id.isEmpty()) {
            QString urgencyColor = "#e0e0e0";
            if (daysLeft <= 7) urgencyColor = "#f44336";
            else if (daysLeft <= 14) urgencyColor = "#ff9800";
            
            rows += QString(
                "<tr>\n"
                "    <td style=\"padding:12px; border:1px solid #1e3a5f; color:%6;\">%1</td>\n"
                "    <td style=\"padding:12px; border:1px solid #1e3a5f; color: #e0e0e0;\">%2</td>\n"
                "    <td style=\"padding:12px; border:1px solid #1e3a5f; color: #e0e0e0;\">%3</td>\n"
                "    <td style=\"padding:12px; border:1px solid #1e3a5f; color: #e0e0e0;\">%4</td>\n"
                "    <td style=\"padding:12px; border:1px solid #1e3a5f; color:%6; font-weight:bold;\">%5 дней</td>\n"
                "</tr>"
            ).arg(c.id)
              .arg(escapeHTML(c.name))
              .arg(escapeHTML(c.vendor))
              .arg(escapeHTML(c.expiration))
              .arg(daysLeft)
              .arg(urgencyColor);
        }
        
        return rows;
        
    } catch (const std::exception &e) {
        qDebug() << "Error generating expiring table rows:" << e.what();
        return "";
    }
}

QString WebServer::generateCVETableRows()
{
    try {
        std::string result = dbManager->getAllCVEs();
        QString data = QString::fromStdString(result);
        QStringList lines = data.split('\n');
        
        QString rows;
        int rowCount = 0;
        QString currentStatus = "";
        
        for (int i = 0; i < lines.size(); i++) {
            QString line = lines[i];
            
            if (line.contains("ID:") && line.contains("|")) {
                QStringList parts = line.split(" | ");
                
                QString id, cveId, severity, cvss, description;
                
                // Сбрасываем статус для новой записи
                currentStatus = "";
                
                for (const QString &part : parts) {
                    QString trimmedPart = part.trimmed();
                    
                    if (trimmedPart.startsWith("ID:")) {
                        id = trimmedPart.mid(3).trimmed().section(' ', 0, 0);
                    } else if (trimmedPart.contains("CVE-")) {
                        // Ищем CVE ID в части строки
                        QStringList words = trimmedPart.split(' ');
                        for (const QString &word : words) {
                            if (word.contains("CVE-")) {
                                cveId = word;
                                break;
                            }
                        }
                    } else if (trimmedPart.startsWith("Серьезность:")) {
                        severity = trimmedPart.mid(12).trimmed();
                    } else if (trimmedPart.startsWith("CVSS:")) {
                        cvss = trimmedPart.mid(5).trimmed();
                    } else if (trimmedPart.startsWith("Описание:")) {
                        description = trimmedPart.mid(9).trimmed();
                        if (description.length() > 50) {
                            description = description.left(50) + "...";
                        }
                    } else if (trimmedPart.startsWith("Статус:")) {
                        // Получаем статус из текущей строки
                        currentStatus = trimmedPart.mid(7).section('|', 0, 0).trimmed();
                    }
                }
                
                // Если статус не найден в текущей строке, ищем в следующих строках
                if (currentStatus.isEmpty()) {
                    for (int j = i + 1; j < lines.size() && j < i + 5; j++) {
                        QString nextLine = lines[j].trimmed();
                        if (nextLine.startsWith("Статус:")) {
                            currentStatus = nextLine.mid(7).section('|', 0, 0).trimmed();
                            break;
                        }
                        // Если нашли новую запись, прерываем поиск
                        if (nextLine.startsWith("ID:") || nextLine.contains("===")) {
                            break;
                        }
                    }
                }
                
                // Если статус все еще пустой, устанавливаем значение по умолчанию
                if (currentStatus.isEmpty()) {
                    currentStatus = "open";
                }
                
                if (!id.isEmpty()) {
                    QString severityColor = "#e0e0e0";
                    if (severity.toLower() == "critical" || severity.contains("критическая", Qt::CaseInsensitive)) 
                        severityColor = "#f44336";
                    else if (severity.toLower() == "high" || severity.contains("высокая", Qt::CaseInsensitive)) 
                        severityColor = "#ff9800";
                    else if (severity.toLower() == "medium" || severity.contains("средняя", Qt::CaseInsensitive)) 
                        severityColor = "#ffeb3b";
                    else if (severity.toLower() == "low" || severity.contains("низкая", Qt::CaseInsensitive)) 
                        severityColor = "#4caf50";
                    else if (severity.toLower() == "info" || severity.contains("информационная", Qt::CaseInsensitive)) 
                        severityColor = "#2196f3";
                    
                    QString statusColor = "#e0e0e0";
                    QString displayStatus = currentStatus;
                    
                    // Определяем цвет и отображаемое название статуса
                    if (currentStatus.toLower() == "open" || currentStatus.contains("открыта", Qt::CaseInsensitive)) {
                        statusColor = "#f44336";
                        displayStatus = "Открыта";
                    } else if (currentStatus.toLower() == "in_progress" || currentStatus.contains("в работе", Qt::CaseInsensitive)) {
                        statusColor = "#2196f3";
                        displayStatus = "В работе";
                    } else if (currentStatus.toLower() == "mitigated" || currentStatus.contains("устранена", Qt::CaseInsensitive)) {
                        statusColor = "#4caf50";
                        displayStatus = "Устранена";
                    } else if (currentStatus.toLower() == "false_positive" || currentStatus.contains("ложноположительная", Qt::CaseInsensitive)) {
                        statusColor = "#9c27b0";
                        displayStatus = "Ложноположительная";
                    } else if (currentStatus.toLower() == "wont_fix" || currentStatus.contains("не будет исправлена", Qt::CaseInsensitive)) {
                        statusColor = "#607d8b";
                        displayStatus = "Не будет исправлена";
                    }
                    
                    rows += QString(
                        "<tr>\n"
                        "    <td style=\"padding:12px; border:1px solid #1e3a5f; color: #e0e0e0;\">%1</td>\n"
                        "    <td style=\"padding:12px; border:1px solid #1e3a5f; color: #e0e0e0; font-weight:bold;\">%2</td>\n"
                        "    <td style=\"padding:12px; border:1px solid #1e3a5f; color:%3; font-weight:bold;\">%4</td>\n"
                        "    <td style=\"padding:12px; border:1px solid #1e3a5f; color: #e0e0e0;\">%5</td>\n"
                        "    <td style=\"padding:12px; border:1px solid #1e3a5f; color: #e0e0e0; max-width:200px;\">%6</td>\n"
                        "    <td style=\"padding:12px; border:1px solid #1e3a5f; color:%7; font-weight:bold;\">%8</td>\n"
                        "    <td style=\"padding:12px; border:1px solid #1e3a5f; color: #e0e0e0;\">\n"
                        "        <a href=\"/cve-details?id=%1\" style=\"color:#2196f3; margin-right:10px;\" title=\"Подробнее\">\n"
                        "            <i class=\"fas fa-eye\"></i>\n"
                        "        </a>\n"
                        "        <form method=\"post\" action=\"/delete-cve\" style=\"display:inline;\">\n"
                        "            <input type=\"hidden\" name=\"id\" value=\"%1\">\n"
                        "            <button type=\"submit\" onclick=\"return confirm('Удалить CVE %2?')\" \n"
                        "                    style=\"background:none; border:none; color:#f44336; cursor:pointer; padding:0; margin-left:5px;\" title=\"Удалить\">\n"
                        "                <i class=\"fas fa-trash\"></i>\n"
                        "            </button>\n"
                        "        </form>\n"
                        "    </td>\n"
                        "</tr>"
                    ).arg(id)
                      .arg(cveId.isEmpty() ? "CVE-N/A" : cveId)
                      .arg(severityColor)
                      .arg(severity.isEmpty() ? "Не указана" : severity)
                      .arg(cvss.isEmpty() ? "0.0" : cvss)
                      .arg(description.isEmpty() ? "Уязвимость безопасности" : escapeHTML(description))
                      .arg(statusColor)
                      .arg(displayStatus);
                    
                    rowCount++;
                }
            }
        }
        
        return rows;
        
    } catch (const std::exception &e) {
        qDebug() << "Error generating CVE table rows:" << e.what();
        return "";
    }
}

QString WebServer::generateCVEDetailsContent(int cveId)
{
    QString idStr = QString::number(cveId);
    
    try {
        std::string result = dbManager->getAllCVEs();
        QString data = QString::fromStdString(result);
        QStringList lines = data.split('\n');
        
        QString cveDetails;
        QString currentRecord;
        bool found = false;
        
        for (int i = 0; i < lines.size(); i++) {
            QString line = lines[i];
            
            if (line.contains("ID: " + idStr + " ") || 
                (line.contains("ID:") && line.contains(idStr) && 
                 !line.contains("ID:1") &&
                 !line.contains("ID:2") &&
                 !line.contains("ID:3") &&
                 !line.contains("ID:4") &&
                 !line.contains("ID:5") &&
                 !line.contains("ID:6") &&
                 !line.contains("ID:7") &&
                 !line.contains("ID:8") &&
                 !line.contains("ID:9"))) {
                
                found = true;
                for (int j = i; j < lines.size() && j < i + 20; j++) {
                    cveDetails += lines[j] + "\n";
                    if (lines[j].contains("---") && j > i) {
                        break;
                    }
                }
                break;
            }
        }
        
        if (found) {
            return QString(
                "<div class=\"card\">\n"
                "    <h2><i class=\"fas fa-eye\"></i> Детали CVE</h2>\n"
                "    <p>Подробная информация о CVE ID %1</p>\n"
                "    <a href=\"/cve\" class=\"btn\" style=\"display:inline-block; background:#6c757d; color:white; padding:10px 20px; border-radius:5px; text-decoration:none; margin:10px 0 20px 0;\">\n"
                "        <i class=\"fas fa-arrow-left\"></i> Назад к списку\n"
                "    </a>\n"
                "</div>\n"
                "<div class=\"card\">\n"
                "    <div style=\"overflow-x: auto;\">\n"
                "        <pre style=\"background: rgba(10, 25, 47, 0.8); padding: 20px; border-radius: 8px; border: 1px solid #1e3a5f; color: #e0e0e0; white-space: pre-wrap;\">\n"
                "%2\n"
                "        </pre>\n"
                "    </div>\n"
                "</div>"
            ).arg(cveId).arg(escapeHTML(cveDetails));
        } else {
            return QString(
                "<div class=\"card\" style=\"text-align:center; padding:40px;\">\n"
                "    <h3 style=\"color:#f44336;\">CVE не найден</h3>\n"
                "    <p>CVE с ID %1 не существует в системе.</p>\n"
                "    <a href=\"/cve\" class=\"btn\">Вернуться к списку CVE</a>\n"
                "</div>"
            ).arg(cveId);
        }
        
    } catch (const std::exception &e) {
        return QString(
            "<div class=\"card\" style=\"text-align:center; padding:40px;\">\n"
            "    <h3 style=\"color:#f44336;\">Ошибка загрузки деталей CVE</h3>\n"
            "    <p>%1</p>\n"
            "    <a href=\"/cve\" class=\"btn\">Вернуться к списку CVE</a>\n"
            "</div>"
        ).arg(e.what());
    }
}
