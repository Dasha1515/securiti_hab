#include "webserver.h"
#include <iostream>
#include <QDate>
#include <QUrl>

using namespace std;

QList<WebServer::ComplexData> WebServer::parseComplexesFromDB(const std::string &dbResult)
{
    QList<ComplexData> complexes;
    QString data = QString::fromStdString(dbResult);
    QStringList lines = data.split('\n');
    
    ComplexData current;
    bool inRecord = false;
    
    for (const QString &line : lines) {
        QString trimmed = line.trimmed();
        
        if (trimmed.isEmpty() || trimmed.contains("===") || 
            trimmed.contains("Всего комплексов:") || trimmed.contains("СПИСОК")) {
            continue;
        }
        
        if (trimmed.startsWith("ID:")) {
            if (inRecord && !current.id.isEmpty()) {
                complexes.append(current);
            }
            
            inRecord = true;
            current = ComplexData();
            current.id = trimmed.mid(3).trimmed();
        }
        else if (inRecord) {
            if (trimmed.startsWith("Название:")) current.name = trimmed.mid(9).trimmed();
            else if (trimmed.startsWith("Производитель:")) current.vendor = trimmed.mid(14).trimmed();
            else if (trimmed.startsWith("Модель:")) current.model = trimmed.mid(7).trimmed();
            else if (trimmed.startsWith("IP:")) current.ip = trimmed.mid(3).trimmed();
            else if (trimmed.startsWith("Версия:")) current.version = trimmed.mid(7).trimmed();
            else if (trimmed.startsWith("Статус:")) current.status = trimmed.mid(7).trimmed();
            else if (trimmed.startsWith("Истекает:")) {
                current.expiration = trimmed.mid(9).trimmed();
                if (current.expiration.contains("(")) {
                    current.expiration = current.expiration.section("(", 0, 0).trimmed();
                }
            }
        }
    }
    
    if (inRecord && !current.id.isEmpty()) {
        complexes.append(current);
    }
    
    return complexes;
}

QString WebServer::escapeHTML(const QString &text)
{
    QString escaped = text;
    escaped.replace("&", "&amp;");
    escaped.replace("<", "&lt;");
    escaped.replace(">", "&gt;");
    escaped.replace("\"", "&quot;");
    escaped.replace("'", "&#39;");
    return escaped;
}
