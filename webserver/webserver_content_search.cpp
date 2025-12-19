#include "webserver.h"
#include <iostream>
#include <QDate>
#include <QUrl>

using namespace std;

QString WebServer::generateSearchForm()
{
    QString html;
    
    html += "<div class=\"card\">";
    html += "<h2><i class=\"fas fa-search\"></i> Поиск комплексов безопасности</h2>";
    
    html += "<form method=\"get\" action=\"/search\" style=\"margin: 20px 0;\">";
    html += "<div style=\"display: flex; gap: 10px; align-items: center; margin-bottom: 20px;\">";
    html += "<input type=\"text\" name=\"q\" placeholder=\"Введите поисковый запрос...\" ";
    html += "style=\"padding:12px; width:100%; max-width:400px; border-radius:5px; background: rgba(10, 25, 47, 0.8); border: 1px solid #1e3a5f; color: #e0e0e0;\">";
    html += "<button type=\"submit\" class=\"btn\" ";
    html += "style=\"background:#2979ff; color:white; padding:12px 24px; border-radius:5px; border:none; cursor:pointer;\">";
    html += "<i class=\"fas fa-search\"></i> Искать";
    html += "</button>";
    html += "</div>";
    html += "</form>";
    
    html += "<div class=\"card\" style=\"margin-top: 30px; background: linear-gradient(135deg, #1a237e 0%, #283593 100%); color: white;\">";
    html += "<h3 style=\"margin-top: 0; display: flex; align-items: center; gap: 10px;\">";
    html += "<i class=\"fas fa-info-circle\"></i> Поисковая справка";
    html += "</h3>";
    
    html += "<div style=\"display: grid; grid-template-columns: repeat(auto-fit, minmax(250px, 1fr)); gap: 15px; margin: 15px 0;\">";
    
    html += "<div style=\"background: rgba(255,255,255,0.1); padding: 15px; border-radius: 8px; border-left: 4px solid #4caf50;\">";
    html += "<h4 style=\"margin-top: 0; color: #4caf50;\">";
    html += "<i class=\"fas fa-tag\"></i> Название";
    html += "</h4>";
    html += "<p style=\"margin: 5px 0;\">Полное или частичное название комплекса.</p>";
    html += "<p style=\"margin: 5px 0; font-size: 0.9rem; color: #bbdefb;\">";
    html += "Пример: <code>firewall</code>, <code>антивирус</code>";
    html += "</p>";
    html += "</div>";
    
    html += "<div style=\"background: rgba(255,255,255,0.1); padding: 15px; border-radius: 8px; border-left: 4px solid #2196f3;\">";
    html += "<h4 style=\"margin-top: 0; color: #2196f3;\">";
    html += "<i class=\"fas fa-industry\"></i> Производитель";
    html += "</h4>";
    html += "<p style=\"margin: 5px 0;\">Название компании-производителя.</p>";
    html += "<p style=\"margin: 5px 0; font-size: 0.9rem; color: #bbdefb;\">";
    html += "Пример: <code>Cisco</code>, <code>Kaspersky</code>, <code>Palo Alto</code>";
    html += "</p>";
    html += "</div>";
    
    html += "<div style=\"background: rgba(255,255,255,0.1); padding: 15px; border-radius: 8px; border-left: 4px solid #ff9800;\">";
    html += "<h4 style=\"margin-top: 0; color: #ff9800;\">";
    html += "<i class=\"fas fa-microchip\"></i> Модель";
    html += "</h4>";
    html += "<p style=\"margin: 5px 0;\">Конкретная модель устройства.</p>";
    html += "<p style=\"margin: 5px 0; font-size: 0.9rem; color: #bbdefb;\">";
    html += "Пример: <code>ASA 5500</code>, <code>FortiGate 100F</code>";
    html += "</p>";
    html += "</div>";
    
    html += "<div style=\"background: rgba(255,255,255,0.1); padding: 15px; border-radius: 8px; border-left: 4px solid #9c27b0;\">";
    html += "<h4 style=\"margin-top: 0; color: #9c27b0;\">";
    html += "<i class=\"fas fa-network-wired\"></i> IP-адрес";
    html += "</h4>";
    html += "<p style=\"margin: 5px 0;\">Часть или полный IP-адрес.</p>";
    html += "<p style=\"margin: 5px 0; font-size: 0.9rem; color: #bbdefb;\">";
    html += "Пример: <code>192.168</code>, <code>10.0.1</code>";
    html += "</p>";
    html += "</div>";
    
    html += "</div>";
    
    html += "<div style=\"margin-top: 20px; background: rgba(0,0,0,0.2); padding: 15px; border-radius: 8px;\">";
    html += "<h4 style=\"margin-top: 0; color: #ffeb3b;\">";
    html += "<i class=\"fas fa-lightbulb\"></i> Советы по поиску:";
    html += "</h4>";
    html += "<ul style=\"margin: 10px 0; padding-left: 20px;\">";
    html += "<li>Поиск не чувствителен к регистру</li>";
    html += "<li>Можно использовать частичные совпадения</li>";
    html += "<li>Ищет одновременно по всем параметрам</li>";
    html += "<li>Для точного поиска используйте больше символов</li>";
    html += "<li>Можно комбинировать несколько слов через пробел</li>";
    html += "</ul>";
    html += "</div>";
    
    html += "<div style=\"margin-top: 15px; padding: 10px; background: rgba(76, 175, 80, 0.2); border-radius: 5px;\">";
    html += "<strong><i class=\"fas fa-example\"></i> Примеры запросов:</strong><br>";
    html += "• \"cisco firewall\" - найдет все Cisco файрволлы<br>";
    html += "• \"192.168.1\" - найдет устройства в подсети<br>";
    html += "• \"active\" - покажет все активные комплексы<br>";
    html += "• \"2024\" - поиск по году в дате истечения";
    html += "</div>";
    
    html += "</div>";
    html += "</div>";
    
    return html;
}

QString WebServer::generateSearchContent(const QString &searchTerm)
{
    QString tableRows = generateSearchTableRows(searchTerm);
    
    QString html;
    
    html += "<div class=\"card\">";
    html += "<h2><i class=\"fas fa-search\"></i> Результаты поиска</h2>";
    html += "<p>Поисковый запрос: <strong>" + escapeHTML(searchTerm) + "</strong></p>";
    
    html += "<div style=\"display: flex; gap: 10px; margin: 20px 0;\">";
    html += "<a href=\"/search\" class=\"btn\" style=\"background:#6c757d; color:white; padding:12px 24px; border-radius:5px; text-decoration:none;\">";
    html += "<i class=\"fas fa-search\"></i> Новый поиск";
    html += "</a>";
    html += "<button onclick=\"toggleSearchHelp()\" class=\"btn\" style=\"background:#17a2b8; color:white; padding:12px 24px; border-radius:5px; border:none; cursor:pointer;\">";
    html += "<i class=\"fas fa-info-circle\"></i> Показать справку";
    html += "</button>";
    html += "</div>";
    html += "</div>";
    
    if (tableRows.isEmpty()) {
        html += "<div class=\"card\" style=\"text-align: center; padding: 40px;\">";
        html += "<h3><i class=\"fas fa-search-minus\"></i> Результатов не найдено</h3>";
        html += "<p>Попробуйте изменить запрос или использовать другие ключевые слова.</p>";
        html += "<p>Используйте кнопку выше для просмотра справки по параметрам поиска.</p>";
        html += "</div>";
    } else {
        html += "<div class=\"card\">";
        html += "<div style=\"overflow-x: auto; margin-top: 20px;\">";
        html += "<table style=\"width:100%; border-collapse:collapse; background: rgba(10, 25, 47, 0.8);\">";
        html += "<thead>";
        html += "<tr style=\"background: linear-gradient(135deg, #1a237e 0%, #283593 100%);\">";
        html += "<th style=\"padding:12px; border:1px solid #1e3a5f; text-align:left; color: white;\">ID</th>";
        html += "<th style=\"padding:12px; border:1px solid #1e3a5f; text-align:left; color: white;\">Название</th>";
        html += "<th style=\"padding:12px; border:1px solid #1e3a5f; text-align:left; color: white;\">Производитель</th>";
        html += "<th style=\"padding:12px; border:1px solid #1e3a5f; text-align:left; color: white;\">Модель</th>";
        html += "<th style=\"padding:12px; border:1px solid #1e3a5f; text-align:left; color: white;\">IP адрес</th>";
        html += "<th style=\"padding:12px; border:1px solid #1e3a5f; text-align:left; color: white;\">Статус</th>";
        html += "<th style=\"padding:12px; border:1px solid #1e3a5f; text-align:left; color: white;\">Истекает</th>";
        html += "</tr>";
        html += "</thead>";
        html += "<tbody>";
        html += tableRows;
        html += "</tbody>";
        html += "</table>";
        html += "</div>";
        html += "</div>";
    }
    
    html += "<script>";
    html += "function toggleSearchHelp() {";
    html += "  var helpSection = document.getElementById('searchHelpSection');";
    html += "  if (helpSection.style.display === 'none' || helpSection.style.display === '') {";
    html += "    helpSection.style.display = 'block';";
    html += "  } else {";
    html += "    helpSection.style.display = 'none';";
    html += "  }";
    html += "}";
    html += "</script>";
    
    return html;
}
