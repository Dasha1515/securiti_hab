#include "webserver.h"
#include <iostream>
#include <QDate>
#include <QUrl>
#include <QRegularExpression> 

using namespace std;

QString WebServer::generateHomeContent()
{
    return QString(R"(
        <div class="card">
            <h2><i class="fas fa-tachometer-alt"></i> Панель управления</h2>
            <p>Добро пожаловать в систему управления комплексами безопасности.</p>
        </div>
        
        <div class="card">
            <h3><i class="fas fa-list"></i> Все комплексы</h3>
            <p>Просмотр всех security-комплексов в системе с детальной информацией.</p>
            <a href="/complexes" style="display:inline-block; background:#2979ff; color:white; padding:10px 20px; border-radius:5px; text-decoration:none; margin-top:10px;">
                <i class="fas fa-list"></i> Просмотреть все
            </a>
        </div>
        
        <div class="card">
            <h3><i class="fas fa-plus-circle"></i> Добавить комплекс</h3>
            <p>Добавление нового комплекса безопасности в систему.</p>
            <a href="/add-form" style="display:inline-block; background:#28a745; color:white; padding:10px 20px; border-radius:5px; text-decoration:none; margin-top:10px;">
                <i class="fas fa-plus-circle"></i> Добавить новый
            </a>
        </div>
        
        <div class="card">
            <h3><i class="fas fa-trash-alt"></i> Удалить комплекс</h3>
            <p>Удаление комплекса безопасности из системы по ID.</p>
            <a href="/delete-form" style="display:inline-block; background:#dc3545; color:white; padding:10px 20px; border-radius:5px; text-decoration:none; margin-top:10px;">
                <i class="fas fa-trash-alt"></i> Удалить комплекс
            </a>
        </div>
        
        <div class="card">
            <h3><i class="fas fa-download"></i> Экспорт данных</h3>
            <p>Сохраните все комплексы безопасности в текстовый файл.</p>
            <a href="/export-form" style="display:inline-block; background:#17a2b8; color:white; padding:10px 20px; border-radius:5px; text-decoration:none; margin-top:10px;">
                <i class="fas fa-download"></i> Экспорт в файл
            </a>
        </div>
        
        <div class="card">
            <h3><i class="fas fa-clock"></i> Истекающие сроки</h3>
            <p>Мониторинг комплексов с истекающими лицензиями или подписками.</p>
            <a href="/expiring" style="display:inline-block; background:#ff9800; color:white; padding:10px 20px; border-radius:5px; text-decoration:none; margin-top:10px;">
                <i class="fas fa-clock"></i> Проверить истекающие
            </a>
        </div>
        
        <div class="card">
            <h3><i class="fas fa-search"></i> Поиск</h3>
            <p>Поиск конкретных комплексов по названию, производителю, модели или IP.</p>
            <a href="/search" style="display:inline-block; background:#4caf50; color:white; padding:10px 20px; border-radius:5px; text-decoration:none; margin-top:10px;">
                <i class="fas fa-search"></i> Начать поиск
            </a>
        </div>
        
        <div class="card">
            <h3><i class="fas fa-bug"></i> CVE Уязвимости</h3>
            <p>Управление уязвимостями безопасности (Common Vulnerabilities and Exposures).</p>
            <a href="/cve" style="display:inline-block; background:#d9534f; color:white; padding:10px 20px; border-radius:5px; text-decoration:none; margin-top:10px;">
                <i class="fas fa-bug"></i> Управление CVE
            </a>
        </div>
        
        <div class="card">
            <h3><i class="fas fa-history"></i> Журнал аудита</h3>
            <p>Просмотр истории всех действий в системе: кто, что, когда и с какими параметрами сделал.</p>
            <a href="/audit" style="display:inline-block; background:#607d8b; color:white; padding:10px 20px; border-radius:5px; text-decoration:none; margin-top:10px;">
                <i class="fas fa-history"></i> Просмотреть аудит
            </a>
        </div>
      
    )");
}

QString WebServer::generateAddFormContent()
{
    return QString(R"(
        <div class="card">
            <h2><i class="fas fa-plus-circle"></i> Добавить новый комплекс безопасности</h2>
            <p>Заполните форму для добавления нового комплекса в систему.</p>
            
            <form method="post" action="/add" style="margin-top: 20px;">
                <div style="display: grid; grid-template-columns: repeat(auto-fit, minmax(300px, 1fr)); gap: 20px;">
                    <div class="form-group">
                        <label style="display: block; margin-bottom: 8px; color: #e0e0e0;">
                            <i class="fas fa-tag"></i> Название *
                        </label>
                        <input type="text" name="name" required 
                               style="width: 100%; padding: 10px; border-radius: 5px; background: rgba(10, 25, 47, 0.8); border: 1px solid #1e3a5f; color: #e0e0e0;">
                    </div>
                    
                    <div class="form-group">
                        <label style="display: block; margin-bottom: 8px; color: #e0e0e0;">
                            <i class="fas fa-industry"></i> Производитель
                        </label>
                        <input type="text" name="vendor" 
                               style="width: 100%; padding: 10px; border-radius: 5px; background: rgba(10, 25, 47, 0.8); border: 1px solid #1e3a5f; color: #e0e0e0;">
                    </div>
                </div>
                
                <div style="display: grid; grid-template-columns: repeat(auto-fit, minmax(300px, 1fr)); gap: 20px; margin-top: 20px;">
                    <div class="form-group">
                        <label style="display: block; margin-bottom: 8px; color: #e0e0e0;">
                            <i class="fas fa-microchip"></i> Модель
                        </label>
                        <input type="text" name="model" 
                               style="width: 100%; padding: 10px; border-radius: 5px; background: rgba(10, 25, 47, 0.8); border: 1px solid #1e3a5f; color: #e0e0e0;">
                    </div>
                    
                    <div class="form-group">
                        <label style="display: block; margin-bottom: 8px; color: #e0e0e0;">
                            <i class="fas fa-network-wired"></i> IP-адрес
                        </label>
                        <input type="text" name="ip" 
                               style="width: 100%; padding: 10px; border-radius: 5px; background: rgba(10, 25, 47, 0.8); border: 1px solid #1e3a5f; color: #e0e0e0;"
                               placeholder="192.168.1.1">
                    </div>
                </div>
                
                <div style="display: grid; grid-template-columns: repeat(auto-fit, minmax(300px, 1fr)); gap: 20px; margin-top: 20px;">
                    <div class="form-group">
                        <label style="display: block; margin-bottom: 8px; color: #e0e0e0;">
                            <i class="fas fa-code-branch"></i> Версия ПО
                        </label>
                        <input type="text" name="version" 
                               style="width: 100%; padding: 10px; border-radius: 5px; background: rgba(10, 25, 47, 0.8); border: 1px solid #1e3a5f; color: #e0e0e0;">
                    </div>
                    
                    <div class="form-group">
                        <label style="display: block; margin-bottom: 8px; color: #e0e0e0;">
                            <i class="fas fa-circle"></i> Статус
                        </label>
                        <select name="status" style="width: 100%; padding: 10px; border-radius: 5px; background: rgba(10, 25, 47, 0.8); border: 1px solid #1e3a5f; color: #e0e0e0;">
                            <option value="active">Активен</option>
                            <option value="inactive">Неактивен</option>
                            <option value="maintenance">Техобслуживание</option>
                        </select>
                    </div>
                </div>
                
                <div style="margin-top: 20px; max-width: 300px;">
                    <div class="form-group">
                        <label style="display: block; margin-bottom: 8px; color: #e0e0e0;">
                            <i class="fas fa-calendar-alt"></i> Дата истечения
                        </label>
                        <input type="date" name="expiration" 
                               style="width: 100%; padding: 10px; border-radius: 5px; background: rgba(10, 25, 47, 0.8); border: 1px solid #1e3a5f; color: #e0e0e0;">
                    </div>
                </div>
                
                <div style="margin-top: 30px;">
                    <button type="submit" class="btn" style="background: #28a745; color: white; padding: 12px 30px; border: none; border-radius: 5px; cursor: pointer;">
                        <i class="fas fa-save"></i> Добавить комплекс
                    </button>
                    <a href="/complexes" style="display: inline-block; background: #6c757d; color: white; padding: 12px 30px; border-radius: 5px; text-decoration: none; margin-left: 10px;">
                        <i class="fas fa-times"></i> Отмена
                    </a>
                </div>
            </form>
        </div>
    )");
}

QString WebServer::generateDeleteFormContent()
{
    return QString(R"(
        <div class="card">
            <h2><i class="fas fa-trash-alt"></i> Удаление комплекса</h2>
            <p>Удаление комплекса безопасности из системы по ID.</p>
            
            <form method="post" action="/delete" style="margin-top: 20px;">
                <div style="max-width: 400px;">
                    <div class="form-group">
                        <label style="display: block; margin-bottom: 8px; color: #e0e0e0;">
                            <i class="fas fa-key"></i> ID комплекса *
                        </label>
                        <input type="number" name="id" required 
                               min="1" 
                               style="width: 100%; padding: 10px; border-radius: 5px; background: rgba(10, 25, 47, 0.8); border: 1px solid #1e3a5f; color: #e0e0e0;"
                               placeholder="Введите ID комплекса">
                    </div>
                    
                    <div style="margin-top: 30px;">
                        <button type="submit" class="btn" style="background: #dc3545; color: white; padding: 12px 30px; border: none; border-radius: 5px; cursor: pointer;">
                            <i class="fas fa-trash-alt"></i> Удалить комплекс
                        </button>
                        <a href="/complexes" style="display: inline-block; background: #6c757d; color: white; padding: 12px 30px; border-radius: 5px; text-decoration: none; margin-left: 10px;">
                            <i class="fas fa-times"></i> Отмена
                        </a>
                    </div>
                </div>
            </form>
        </div>
    )");
}

QString WebServer::generateExportFormContent()
{
    return QString(R"(
        <div class="card">
            <h2><i class="fas fa-download"></i> Экспорт данных</h2>
            <p>Сохраните все комплексы безопасности в текстовый файл.</p>
            
            <div style="display: flex; gap: 20px; margin: 30px 0;">
                <div style="flex: 1; background: linear-gradient(135deg, #1e3a5f 0%, #2d4f8a 100%); color: white; padding: 25px; border-radius: 10px;">
                    <h3 style="margin-top: 0; color: #4caf50;">
                        <i class="fas fa-file-text"></i> TXT формат
                    </h3>
                    <p>Простой текстовый файл с удобным форматированием.</p>
                    <ul style="padding-left: 20px;">
                        <li>Включает все данные о комплексах</li>
                        <li>Удобное форматирование</li>
                        <li>Подсчет оставшихся дней</li>
                        <li>Маркировка просроченных</li>
                    </ul>
                    <form method="post" action="/export" style="margin-top: 20px;">
                        <button type="submit" class="btn" style="background: #28a745; color: white; padding: 12px 30px; border: none; border-radius: 5px; cursor: pointer; width: 100%;">
                            <i class="fas fa-download"></i> Экспортировать в TXT
                        </button>
                    </form>
                </div>
                
                <div style="flex: 1; background: linear-gradient(135deg, #2d4f8a 0%, #3d5afe 100%); color: white; padding: 25px; border-radius: 10px;">
                    <h3 style="margin-top: 0; color: #2196f3;">
                        <i class="fas fa-info-circle"></i> Информация
                    </h3>
                    <p>Что будет включено в экспорт:</p>
                    <ul style="padding-left: 20px;">
                        <li>ID и название каждого комплекса</li>
                        <li>Производитель и модель</li>
                        <li>IP-адрес и версия ПО</li>
                        <li>Текущий статус</li>
                        <li>Дата истечения срока</li>
                        <li>Остаток дней (если указана дата)</li>
                        <li>Метка просроченных комплексов</li>
                    </ul>
                    <p style="margin-top: 20px; font-size: 0.9rem; color: #bbdefb;">
                        <i class="fas fa-clock"></i> Файл создается на сервере в реальном времени
                    </p>
                </div>
            </div>
            
            <div style="background: rgba(41, 121, 255, 0.1); padding: 20px; border-radius: 8px; border-left: 4px solid #2979ff; margin-top: 20px;">
                <h4 style="margin-top: 0; color: #2979ff;">
                    <i class="fas fa-lightbulb"></i> Примечания:
                </h4>
                <ul style="margin: 10px 0; padding-left: 20px;">
                    <li>Файл будет загружен автоматически</li>
                    <li>Имя файла содержит дату экспорта</li>
                    <li>Данные всегда актуальны (экспорт в реальном времени)</li>
                    <li>Для массового экспорта используйте этот инструмент</li>
                    <li>Файл можно открыть в любом текстовом редакторе</li>
                </ul>
            </div>
            
            <div style="margin-top: 30px; display: flex; gap: 10px;">
                <a href="/complexes" class="btn" style="background: #6c757d; color: white; padding: 12px 30px; border-radius: 5px; text-decoration: none;">
                    <i class="fas fa-arrow-left"></i> Назад к списку
                </a>
                <a href="/" class="btn" style="background: #17a2b8; color: white; padding: 12px 30px; border-radius: 5px; text-decoration: none;">
                    <i class="fas fa-home"></i> На главную
                </a>
            </div>
        </div>
        
        <div class="card" style="background: linear-gradient(135deg, #1a237e 0%, #283593 100%); color: white; margin-top: 20px;">
            <h3 style="margin-top: 0;">
                <i class="fas fa-history"></i> История экспортов
            </h3>
            <p>Последние экспорты:</p>
            <ul style="padding-left: 20px;">
                <li>%1 - текущий экспорт (готов к загрузке)</li>
                <li>Последний экспорт: Недавно не выполнялся</li>
                <li>Всего экспортов в этой сессии: 1</li>
            </ul>
        </div>
    )").arg(QDateTime::currentDateTime().toString("dd.MM.yyyy HH:mm"));
}

QString WebServer::generateProfileContent()
{
    return QString(R"(
        <div class="card">
            <h2><i class="fas fa-user-circle"></i> Профиль пользователя</h2>
            <p>Информация о вашем аккаунте.</p>
        </div>
    )");
}

QString WebServer::generateNotFoundContent()
{
    return QString(R"(
        <div class="card" style="text-align: center; padding: 40px;">
            <h2 style="color: #e74c3c; font-size: 4rem; margin: 0;">404</h2>
            <h3>Страница не найдена</h3>
            <a href="/" style="display:inline-block; background:#2979ff; color:white; padding:12px 30px; border-radius:5px; text-decoration:none; margin:10px;">
                <i class="fas fa-home"></i> На главную
            </a>
        </div>
    )");
}

QString WebServer::generateCVEListContent()
{
    QString tableRows = generateCVETableRows();
    
    QString html = QString(R"(
        <div class="card">
            <h2><i class="fas fa-bug"></i> CVE Уязвимости</h2>
            <p>Управление уязвимостями безопасности (Common Vulnerabilities and Exposures).</p>
            
            <div style="display: flex; gap: 10px; margin: 20px 0; flex-wrap: wrap;">
                <a href="/add-cve-form" class="btn" style="background:#d9534f; color:white; padding:12px 24px; border-radius:5px; text-decoration:none;">
                    <i class="fas fa-plus-circle"></i> Добавить CVE
                </a>
                <a href="/critical-cve" class="btn" style="background:#f0ad4e; color:white; padding:12px 24px; border-radius:5px; text-decoration:none;">
                    <i class="fas fa-exclamation-triangle"></i> Критические CVE
                </a>
                <a href="/complexes" class="btn" style="background:#5bc0de; color:white; padding:12px 24px; border-radius:5px; text-decoration:none;">
                    <i class="fas fa-server"></i> К комплексам
                </a>
                <a href="/audit" class="btn" style="background:#607d8b; color:white; padding:12px 24px; border-radius:5px; text-decoration:none;">
                    <i class="fas fa-history"></i> Аудит
                </a>
            </div>
            
            <div id="cveErrorMessage" style="display: none; margin-top: 20px; padding: 15px; background: rgba(255, 71, 87, 0.1); border-left: 4px solid #dc3545; border-radius: 5px;">
                <h4 style="color: #dc3545; margin: 0;"><i class="fas fa-exclamation-triangle"></i> Обнаружены проблемы с данными CVE</h4>
                <p id="cveErrorText" style="margin: 10px 0; color: #e0e0e0;"></p>
            </div>
        </div>
    )");
    
    if (tableRows.isEmpty()) {
        html += QString(R"(
            <div class="card" style="text-align: center; padding: 40px;">
                <h3><i class="fas fa-database"></i> Нет данных об уязвимостях</h3>
                <a href="/add-cve-form" style="display:inline-block; background:#d9534f; color:white; padding:12px 30px; border-radius:5px; text-decoration:none; margin-top:20px;">
                    <i class="fas fa-plus-circle"></i> Добавить первую CVE
                </a>
            </div>
        )");
    } else {
        QString errorMessage = "";
        QStringList rows = tableRows.split("</tr>");
        
        for (const QString &row : rows) {
            if (row.contains("ID:") && row.contains("|")) {
                if (!row.contains("CVE-") && !row.contains("CVE_") && !row.contains("cve-")) {
                    errorMessage += "• Обнаружены записи с некорректным форматом CVE ID<br>";
                    break;
                }
                
                if (row.contains("CVSS:")) {
                    QString cvssPart = row.section("CVSS:", 1).section("<", 0, 0).trimmed();
                    bool ok;
                    double cvssScore = cvssPart.toDouble(&ok);
                    if (!ok || cvssScore < 0 || cvssScore > 10) {
                        errorMessage += "• Обнаружены некорректные значения CVSS (допустимый диапазон: 0.0-10.0)<br>";
                        break;
                    }
                }
            }
        }
        
        if (!errorMessage.isEmpty()) {
            html += QString(R"(
                <script>
                    document.addEventListener('DOMContentLoaded', function() {
                        document.getElementById('cveErrorMessage').style.display = 'block';
                        document.getElementById('cveErrorText').innerHTML = '%1';
                        
                        setTimeout(function() {
                            alert("ВНИМАНИЕ: В данных CVE обнаружены некорректные записи. Проверьте формат ввода CVE ID и значения CVSS.");
                        }, 500);
                    });
                </script>
            )").arg(errorMessage);
        }
        
        html += QString(R"(
            <div class="card">
                <h3><i class="fas fa-table"></i> Список CVE уязвимостей</h3>
                <div style="display: flex; justify-content: space-between; align-items: center; margin-bottom: 20px;">
                    <div style="color: #e0e0e0;">
                        <strong>Всего уязвимостей:</strong> %1
                    </div>
                    <div style="display: flex; gap: 10px;">
                        <a href="/critical-cve" class="btn" style="background:#f0ad4e; color:white; padding:10px 20px; border-radius:5px; text-decoration:none;">
                            <i class="fas fa-filter"></i> Показать критические
                        </a>
                        <a href="/audit" class="btn" style="background:#607d8b; color:white; padding:10px 20px; border-radius:5px; text-decoration:none;">
                            <i class="fas fa-history"></i> Аудит
                        </a>
                    </div>
                </div>
                <div style="overflow-x: auto; margin-top: 20px;">
                    <table style="width:100%; border-collapse:collapse; background: rgba(10, 25, 47, 0.8);">
                        <thead>
                            <tr style="background: linear-gradient(135deg, #8B0000 0%, #B22222 100%);">
                                <th style="padding:12px; border:1px solid #1e3a5f; text-align:left; color: white;">ID</th>
                                <th style="padding:12px; border:1px solid #1e3a5f; text-align:left; color: white;">CVE ID</th>
                                <th style="padding:12px; border:1px solid #1e3a5f; text-align:left; color: white;">Серьезность</th>
                                <th style="padding:12px; border:1px solid #1e3a5f; text-align:left; color: white;">CVSS</th>
                                <th style="padding:12px; border:1px solid #1e3a5f; text-align:left; color: white;">Описание</th>
                                <th style="padding:12px; border:1px solid #1e3a5f; text-align:left; color: white;">Статус</th>
                                <th style="padding:12px; border:1px solid #1e3a5f; text-align:left; color: white;">Действия</th>
                            </tr>
                        </thead>
                        <tbody>
                            %2
                        </tbody>
                    </table>
                </div>
                
                <div style="margin-top: 20px; padding: 15px; background: rgba(255, 193, 7, 0.1); border-left: 4px solid #ffc107; border-radius: 5px;">
                    <h4 style="color: #ffc107; margin: 0;"><i class="fas fa-info-circle"></i> Требования к формату ввода:</h4>
                    <ul style="margin: 10px 0; padding-left: 20px; color: #e0e0e0;">
                        <li><strong>CVE ID:</strong> Должен соответствовать формату CVE-YYYY-NNNNN (например: CVE-2024-12345)</li>
                        <li><strong>CVSS Score:</strong> Должен быть в диапазоне от 0.0 до 10.0</li>
                        <li><strong>Дата:</strong> Должна быть в формате YYYY-MM-DD</li>
                        <li><strong>ID комплекса:</strong> Должен быть положительным числом или 0 (если не привязан)</li>
                    </ul>
                </div>
            </div>
        )").arg(QString::number(tableRows.count("<tr>"))).arg(tableRows);
    }
    
    return html;
}

QString WebServer::generateCVEFormContent()
{
    QString html;
    
    html += "<div class=\"card\">\n";
    html += "    <h2><i class=\"fas fa-plus-circle\"></i> Добавить новую CVE уязвимость</h2>\n";
    html += "    <p>Заполните форму для добавления новой CVE уязвимости в систему.</p>\n";
    html += "    \n";
    html += "    <div id=\"cveFormError\" style=\"display: none; margin-bottom: 20px; padding: 15px; background: rgba(255, 71, 87, 0.1); border-left: 4px solid #dc3545; border-radius: 5px;\">\n";
    html += "        <h4 style=\"color: #dc3545; margin: 0;\"><i class=\"fas fa-exclamation-triangle\"></i> Ошибка ввода данных</h4>\n";
    html += "        <p id=\"cveFormErrorText\" style=\"margin: 10px 0; color: #e0e0e0;\"></p>\n";
    html += "    </div>\n";
    html += "    \n";
    html += "    <div style=\"margin-bottom: 20px; padding: 15px; background: rgba(33, 150, 243, 0.1); border-left: 4px solid #2196f3; border-radius: 5px;\">\n";
    html += "        <h4 style=\"color: #2196f3; margin: 0;\"><i class=\"fas fa-lightbulb\"></i> Правила заполнения формы:</h4>\n";
    html += "        <ul style=\"margin: 10px 0; padding-left: 20px; color: #e0e0e0;\">\n";
    html += "            <li>Все поля, помеченные *, обязательны для заполнения</li>\n";
    html += "            <li>CVE ID должен соответствовать формату: CVE-YYYY-NNNNN (например: CVE-2024-12345)</li>\n";
    html += "            <li>CVSS Score должен быть числом от 0.0 до 10.0</li>\n";
    html += "            <li>Для ID комплекса введите 0, если уязвимость не привязана к конкретному комплексу</li>\n";
    html += "            <li><strong>Дата обнаружения не отображается в таблице CVE</strong></li>\n";
    html += "        </ul>\n";
    html += "    </div>\n";
    html += "    \n";
    html += "    <form method=\"post\" action=\"/add-cve\" id=\"cveForm\" style=\"margin-top: 20px;\">\n";
    
    // Основная информация
    html += "    <div style=\"display: grid; grid-template-columns: repeat(auto-fit, minmax(300px, 1fr)); gap: 20px; margin-bottom: 20px;\">\n";
    
    html += "        <div class=\"form-group\">\n";
    html += "            <label style=\"display: block; margin-bottom: 8px; color: #e0e0e0;\">\n";
    html += "                <i class=\"fas fa-bug\"></i> CVE ID *\n";
    html += "            </label>\n";
    html += "            <input type=\"text\" name=\"cve_id\" required \n";
    html += "                   style=\"width: 100%; padding: 10px; border-radius: 5px; background: rgba(10, 25, 47, 0.8); border: 1px solid #1e3a5f; color: #e0e0e0;\"\n";
    html += "                   placeholder=\"CVE-2024-12345\"\n";
    html += "                   title=\"Формат: CVE-ГГГГ-НОМЕР\">\n";
    html += "        </div>\n";
    
    html += "        <div class=\"form-group\">\n";
    html += "            <label style=\"display: block; margin-bottom: 8px; color: #e0e0e0;\">\n";
    html += "                <i class=\"fas fa-server\"></i> ID Комплекса\n";
    html += "            </label>\n";
    html += "            <input type=\"number\" name=\"complex_id\" \n";
    html += "                   style=\"width: 100%; padding: 10px; border-radius: 5px; background: rgba(10, 25, 47, 0.8); border: 1px solid #1e3a5f; color: #e0e0e0;\"\n";
    html += "                   placeholder=\"0 (если не привязано)\"\n";
    html += "                   min=\"0\" value=\"0\">\n";
    html += "            <small style=\"color: #8a9bb2; font-size: 12px;\">0 = не привязана к конкретному комплексу</small>\n";
    html += "        </div>\n";
    html += "    </div>\n";
    
    // Серьезность и CVSS
    html += "    <div style=\"display: grid; grid-template-columns: repeat(auto-fit, minmax(300px, 1fr)); gap: 20px; margin-bottom: 20px;\">\n";
    
    html += "        <div class=\"form-group\">\n";
    html += "            <label style=\"display: block; margin-bottom: 8px; color: #e0e0e0;\">\n";
    html += "                <i class=\"fas fa-exclamation-triangle\"></i> Серьезность *\n";
    html += "            </label>\n";
    html += "            <select name=\"severity\" required \n";
    html += "                    style=\"width: 100%; padding: 10px; border-radius: 5px; background: rgba(10, 25, 47, 0.8); border: 1px solid #1e3a5f; color: #e0e0e0;\">\n";
    html += "                <option value=\"critical\">Критическая</option>\n";
    html += "                <option value=\"high\">Высокая</option>\n";
    html += "                <option value=\"medium\" selected>Средняя</option>\n";
    html += "                <option value=\"low\">Низкая</option>\n";
    html += "                <option value=\"info\">Информационная</option>\n";
    html += "            </select>\n";
    html += "        </div>\n";
    
    html += "        <div class=\"form-group\">\n";
    html += "            <label style=\"display: block; margin-bottom: 8px; color: #e0e0e0;\">\n";
    html += "                <i class=\"fas fa-chart-line\"></i> CVSS Score *\n";
    html += "            </label>\n";
    html += "            <input type=\"number\" name=\"cvss_score\" required step=\"0.1\" min=\"0.0\" max=\"10.0\" \n";
    html += "                   style=\"width: 100%; padding: 10px; border-radius: 5px; background: rgba(10, 25, 47, 0.8); border: 1px solid #1e3a5f; color: #e0e0e0;\"\n";
    html += "                   placeholder=\"7.5\" value=\"7.5\">\n";
    html += "            <small style=\"color: #8a9bb2; font-size: 12px;\">Диапазон: 0.0 - 10.0</small>\n";
    html += "        </div>\n";
    html += "    </div>\n";
    
    // Описание
    html += "    <div class=\"form-group\" style=\"margin-bottom: 20px;\">\n";
    html += "        <label style=\"display: block; margin-bottom: 8px; color: #e0e0e0;\">\n";
    html += "            <i class=\"fas fa-align-left\"></i> Описание *\n";
    html += "        </label>\n";
    html += "        <textarea name=\"description\" required rows=\"4\" \n";
    html += "                  style=\"width: 100%; padding: 10px; border-radius: 5px; background: rgba(10, 25, 47, 0.8); border: 1px solid #1e3a5f; color: #e0e0e0;\"\n";
    html += "                  placeholder=\"Подробное описание уязвимости...\"></textarea>\n";
    html += "    </div>\n";
    
    // Затронутые версии
    html += "    <div style=\"display: grid; grid-template-columns: repeat(auto-fit, minmax(300px, 1fr)); gap: 20px; margin-bottom: 20px;\">\n";
    
    html += "        <div class=\"form-group\">\n";
    html += "            <label style=\"display: block; margin-bottom: 8px; color: #e0e0e0;\">\n";
    html += "                <i class=\"fas fa-code-branch\"></i> Затронутые версии\n";
    html += "            </label>\n";
    html += "            <input type=\"text\" name=\"affected_versions\" \n";
    html += "                   style=\"width: 100%; padding: 10px; border-radius: 5px; background: rgba(10, 25, 47, 0.8); border: 1px solid #1e3a5f; color: #e0e0e0;\"\n";
    html += "                   placeholder=\"1.0.0 - 1.5.0, 2.0.0-beta1\">\n";
    html += "        </div>\n";
    
    html += "        <div class=\"form-group\">\n";
    html += "            <label style=\"display: block; margin-bottom: 8px; color: #e0e0e0;\">\n";
    html += "                <i class=\"fas fa-shield-alt\"></i> Статус *\n";
    html += "            </label>\n";
    html += "            <select name=\"status\" required \n";
    html += "                    style=\"width: 100%; padding: 10px; border-radius: 5px; background: rgba(10, 25, 47, 0.8); border: 1px solid #1e3a5f; color: #e0e0e0;\">\n";
    html += "                <option value=\"open\">Открыта</option>\n";
    html += "                <option value=\"in_progress\">В работе</option>\n";
    html += "                <option value=\"mitigated\">Устранена</option>\n";
    html += "                <option value=\"false_positive\">Ложноположительная</option>\n";
    html += "                <option value=\"wont_fix\">Не будет исправлена</option>\n";
    html += "            </select>\n";
    html += "        </div>\n";
    html += "    </div>\n";
    
    // Способы устранения
    html += "    <div class=\"form-group\" style=\"margin-bottom: 20px;\">\n";
    html += "        <label style=\"display: block; margin-bottom: 8px; color: #e0e0e0;\">\n";
    html += "            <i class=\"fas fa-tools\"></i> Способы устранения\n";
    html += "        </label>\n";
    html += "        <textarea name=\"mitigation\" rows=\"3\" \n";
    html += "                  style=\"width: 100%; padding: 10px; border-radius: 5px; background: rgba(10, 25, 47, 0.8); border: 1px solid #1e3a5f; color: #e0e0e0;\"\n";
    html += "                  placeholder=\"Обновитесь до версии 1.6.0 или примените патч...\"></textarea>\n";
    html += "    </div>\n";
    
    // Информация о репортере
    html += "    <div style=\"display: grid; grid-template-columns: repeat(auto-fit, minmax(300px, 1fr)); gap: 20px; margin-bottom: 20px;\">\n";
    
    html += "        <div class=\"form-group\">\n";
    html += "            <label style=\"display: block; margin-bottom: 8px; color: #e0e0e0;\">\n";
    html += "                <i class=\"fas fa-user-shield\"></i> Обнаружено\n";
    html += "            </label>\n";
    html += "            <input type=\"text\" name=\"reported_by\" \n";
    html += "                   style=\"width: 100%; padding: 10px; border-radius: 5px; background: rgba(10, 25, 47, 0.8); border: 1px solid #1e3a5f; color: #e0e0e0;\"\n";
    html += "                   placeholder=\"Security Team, CNA, etc.\">\n";
    html += "        </div>\n";
    
    html += "        <div class=\"form-group\">\n";
    html += "            <label style=\"display: block; margin-bottom: 8px; color: #e0e0e0;\">\n";
    html += "                <i class=\"fas fa-calendar-alt\"></i> Дата обнаружения\n";
    html += "            </label>\n";
    html += "            <input type=\"date\" name=\"discovered_date\" \n";
    html += "                   style=\"width: 100%; padding: 10px; border-radius: 5px; background: rgba(10, 25, 47, 0.8); border: 1px solid #1e3a5f; color: #e0e0e0;\"\n";
    html += "                   value=\"" + QDate::currentDate().toString("yyyy-MM-dd") + "\">\n";
    html += "        </div>\n";
    html += "    </div>\n";
    
    // Дополнительные заметки
    html += "    <div class=\"form-group\" style=\"margin-bottom: 30px;\">\n";
    html += "        <label style=\"display: block; margin-bottom: 8px; color: #e0e0e0;\">\n";
    html += "            <i class=\"fas fa-sticky-note\"></i> Дополнительные заметки\n";
    html += "        </label>\n";
    html += "        <textarea name=\"notes\" rows=\"3\" \n";
    html += "                  style=\"width: 100%; padding: 10px; border-radius: 5px; background: rgba(10, 25, 47, 0.8); border: 1px solid #1e3a5f; color: #e0e0e0;\"\n";
    html += "                  placeholder=\"Любая дополнительная информация...\"></textarea>\n";
    html += "    </div>\n";
    
    // Кнопки отправки
    html += "    <div style=\"margin-top: 30px; display: flex; gap: 10px;\">\n";
    html += "        <button type=\"submit\" class=\"btn\" style=\"background: #d9534f; color: white; padding: 12px 30px; border: none; border-radius: 5px; cursor: pointer; font-weight: bold;\">\n";
    html += "            <i class=\"fas fa-save\"></i> Добавить CVE\n";
    html += "        </button>\n";
    html += "        \n";
    html += "        <button type=\"button\" onclick=\"validateCVEForm()\" class=\"btn\" style=\"background: #f0ad4e; color: white; padding: 12px 30px; border: none; border-radius: 5px; cursor: pointer;\">\n";
    html += "            <i class=\"fas fa-check\"></i> Проверить форму\n";
    html += "        </button>\n";
    html += "        \n";
    html += "        <a href=\"/cve\" class=\"btn\" style=\"background: #6c757d; color: white; padding: 12px 30px; border-radius: 5px; text-decoration: none; display: inline-flex; align-items: center; justify-content: center;\">\n";
    html += "            <i class=\"fas fa-times\"></i> Отмена\n";
    html += "        </a>\n";
    html += "    </div>\n";
    html += "    </form>\n";
    html += "</div>\n";
    
    // JavaScript для валидации
    html += "<script>\n";
    html += "function validateCVEForm() {\n";
    html += "    const form = document.getElementById('cveForm');\n";
    html += "    const errorDiv = document.getElementById('cveFormError');\n";
    html += "    const errorText = document.getElementById('cveFormErrorText');\n";
    html += "    \n";
    html += "    errorDiv.style.display = 'none';\n";
    html += "    \n";
    html += "    // Проверка CVE ID формата\n";
    html += "    const cveId = form.querySelector('[name=\"cve_id\"]').value;\n";
    html += "    const cveRegex = /^CVE-\\d{4}-\\d{4,}$/;\n";
    html += "    if (!cveRegex.test(cveId)) {\n";
    html += "        errorText.textContent = 'CVE ID должен быть в формате: CVE-ГГГГ-НОМЕР (например: CVE-2024-12345)';\n";
    html += "        errorDiv.style.display = 'block';\n";
    html += "        return false;\n";
    html += "    }\n";
    html += "    \n";
    html += "    // Проверка CVSS Score\n";
    html += "    const cvssScore = parseFloat(form.querySelector('[name=\"cvss_score\"]').value);\n";
    html += "    if (isNaN(cvssScore) || cvssScore < 0 || cvssScore > 10) {\n";
    html += "        errorText.textContent = 'CVSS Score должен быть числом от 0.0 до 10.0';\n";
    html += "        errorDiv.style.display = 'block';\n";
    html += "        return false;\n";
    html += "    }\n";
    html += "    \n";
    html += "    // Проверка ID комплекса\n";
    html += "    const complexId = parseInt(form.querySelector('[name=\"complex_id\"]').value);\n";
    html += "    if (isNaN(complexId) || complexId < 0) {\n";
    html += "        errorText.textContent = 'ID комплекса должен быть положительным числом или 0';\n";
    html += "        errorDiv.style.display = 'block';\n";
    html += "        return false;\n";
    html += "    }\n";
    html += "    \n";
    html += "    alert('Форма заполнена корректно! Можно отправлять.');\n";
    html += "    return true;\n";
    html += "}\n";
    html += "\n";
    html += "// Добавляем обработчик на отправку формы\n";
    html += "document.getElementById('cveForm').addEventListener('submit', function(e) {\n";
    html += "    if (!validateCVEForm()) {\n";
    html += "        e.preventDefault();\n";
    html += "        return false;\n";
    html += "    }\n";
    html += "    return true;\n";
    html += "});\n";
    html += "\n";
    html += "// Подсказки при фокусе\n";
    html += "document.querySelector('[name=\"cve_id\"]').addEventListener('focus', function() {\n";
    html += "    this.style.borderColor = '#00e5ff';\n";
    html += "    this.style.boxShadow = '0 0 0 2px rgba(0, 229, 255, 0.2)';\n";
    html += "});\n";
    html += "\n";
    html += "document.querySelector('[name=\"cve_id\"]').addEventListener('blur', function() {\n";
    html += "    this.style.borderColor = '#1e3a5f';\n";
    html += "    this.style.boxShadow = 'none';\n";
    html += "});\n";
    html += "</script>\n";
    
    return html;
}
// webserver_content_generate.cpp - добавьте этот метод в конец файла:

QString WebServer::generateUpdateDateFormContent(int complexId)
{
    QString complexInfo = "";
    QString currentDate = QDate::currentDate().addDays(365).toString("yyyy-MM-dd"); // Дата по умолчанию: +1 год

    // Если передан ID, попробуем получить информацию о комплексе
    if (complexId > 0) {
        try {
            // Прямой запрос к БД для получения информации о комплексе
            std::string queryResult = dbManager->getAllComplexes();
            QString data = QString::fromStdString(queryResult);

            QString complexName = "Неизвестно";
            QString currentExpiration = "не указано";
            bool found = false;

            QStringList lines = data.split('\n');
            QString currentId = "";

            for (const QString &line : lines) {
                QString trimmedLine = line.trimmed();

                // Ищем строку с ID
                if (trimmedLine.startsWith("ID: ")) {
                    // Извлекаем ID
                    QString idStr = trimmedLine.mid(3).trimmed();
                    // Берем только число (до первого пробела или конца строки)
                    idStr = idStr.split(' ').first().trimmed();

                    if (idStr == QString::number(complexId)) {
                        currentId = idStr;
                        found = true;
                    } else {
                        currentId = "";
                    }
                }

                // Если нашли нужный ID, извлекаем информацию
                if (!currentId.isEmpty() && found) {
                    if (trimmedLine.contains("Название:")) {
                        QStringList parts = trimmedLine.split(':');
                        if (parts.size() > 1) {
                            complexName = parts[1].trimmed();
                            // Убираем лишнее, если есть
                            if (complexName.contains('|')) {
                                complexName = complexName.split('|').first().trimmed();
                            }
                        }
                    }
                    else if (trimmedLine.contains("Истекает:")) {
                        QStringList parts = trimmedLine.split(':');
                        if (parts.size() > 1) {
                            currentExpiration = parts[1].trimmed();
                            // Убираем часть в скобках, если есть
                            if (currentExpiration.contains('(')) {
                                currentExpiration = currentExpiration.split('(').first().trimmed();
                            }

                            // Проверяем, является ли это датой
                            QDate expDate = QDate::fromString(currentExpiration, "yyyy-MM-dd");
                            if (expDate.isValid()) {
                                currentDate = expDate.toString("yyyy-MM-dd");
                            } else if (currentExpiration != "не указано" &&
                                       !currentExpiration.isEmpty() &&
                                       currentExpiration != "N/A") {
                                // Пытаемся найти дату в строке
                                QRegularExpression dateRegex("\\d{4}-\\d{2}-\\d{2}");
                                QRegularExpressionMatch match = dateRegex.match(currentExpiration);
                                if (match.hasMatch()) {
                                    currentDate = match.captured(0);
                                }
                            }
                        }
                    }

                    // Если нашли разделитель, перестаем искать
                    if (trimmedLine.contains("---")) {
                        break;
                    }
                }
            }

            if (found) {
                complexInfo = QString(
                                  "<div style=\"margin-bottom: 20px; padding: 15px; background: rgba(33, 150, 243, 0.1); border-left: 4px solid #2196f3; border-radius: 5px;\">\n"
                                  "    <h4 style=\"color: #2196f3; margin: 0;\"><i class=\"fas fa-info-circle\"></i> Информация о комплексе</h4>\n"
                                  "    <p style=\"margin: 10px 0; color: #e0e0e0;\">\n"
                                  "        <strong>ID:</strong> %1<br>\n"
                                  "        <strong>Название:</strong> %2<br>\n"
                                  "        <strong>Текущая дата истечения:</strong> %3\n"
                                  "    </p>\n"
                                  "</div>"
                                  ).arg(complexId)
                                  .arg(escapeHTML(complexName))
                                  .arg(escapeHTML(currentExpiration.isEmpty() ? "не указано" : currentExpiration));
            } else {
                // Комплекс не найден
                complexInfo = QString(
                                  "<div style=\"margin-bottom: 20px; padding: 15px; background: rgba(255, 71, 87, 0.1); border-left: 4px solid #dc3545; border-radius: 5px;\">\n"
                                  "    <h4 style=\"color: #dc3545; margin: 0;\"><i class=\"fas fa-exclamation-triangle\"></i> Внимание</h4>\n"
                                  "    <p style=\"margin: 10px 0; color: #e0e0e0;\">Комплекс с ID %1 не найден. Проверьте правильность ID и повторите попытку.</p>\n"
                                  "    <a href=\"/complexes\" style=\"display:inline-block; color:#2979ff; margin-top:10px;\">\n"
                                  "        <i class=\"fas fa-list\"></i> Просмотреть список всех комплексов\n"
                                  "    </a>\n"
                                  "</div>"
                                  ).arg(complexId);
            }

        } catch (const std::exception &e) {
            complexInfo = QString(
                              "<div style=\"margin-bottom: 20px; padding: 15px; background: rgba(255, 71, 87, 0.1); border-left: 4px solid #dc3545; border-radius: 5px;\">\n"
                              "    <h4 style=\"color: #dc3545; margin: 0;\"><i class=\"fas fa-exclamation-triangle\"></i> Ошибка загрузки данных</h4>\n"
                              "    <p style=\"margin: 10px 0; color: #e0e0e0;\">Не удалось загрузить информацию о комплексе: %1</p>\n"
                              "</div>"
                              ).arg(e.what());
        }
    } else {
        // Если ID не указан
        complexInfo = QString(
            "<div style=\"margin-bottom: 20px; padding: 15px; background: rgba(255, 193, 7, 0.1); border-left: 4px solid #ffc107; border-radius: 5px;\">\n"
            "    <h4 style=\"color: #ffc107; margin: 0;\"><i class=\"fas fa-info-circle\"></i> Информация</h4>\n"
            "    <p style=\"margin: 10px 0; color: #e0e0e0;\">ID комплекса не указан. Для обновления даты истечения:</p>\n"
            "    <ol style=\"margin: 10px 0; padding-left: 20px;\">\n"
            "        <li>Перейдите в <a href=\"/complexes\" style=\"color:#2196f3;\">список всех комплексов</a></li>\n"
            "        <li>Найдите нужный комплекс в таблице</li>\n"
            "        <li>Нажмите на иконку <i class=\"fas fa-edit\"></i> рядом с датой истечения</li>\n"
            "    </ol>\n"
            "</div>"
            );
    }

    QString html;

    html += "<div class=\"card\">\n";
    html += "    <h2><i class=\"fas fa-calendar-alt\"></i> Обновление даты истечения</h2>\n";
    html += "    <p>Измените дату истечения срока действия комплекса безопасности.</p>\n";
    html += "    \n";
    html += complexInfo + "\n";
    html += "    \n";
    html += "    <form method=\"post\" action=\"/update-date\" style=\"margin-top: 20px;\">\n";
    html += "        <input type=\"hidden\" name=\"complex_id\" value=\"" + QString::number(complexId) + "\">\n";
    html += "        \n";
    html += "        <div style=\"display: grid; grid-template-columns: repeat(auto-fit, minmax(300px, 1fr)); gap: 20px;\">\n";
    html += "            <div class=\"form-group\">\n";
    html += "                <label style=\"display: block; margin-bottom: 8px; color: #e0e0e0;\">\n";
    html += "                    <i class=\"fas fa-calendar-day\"></i> Новая дата истечения *\n";
    html += "                </label>\n";
    html += "                <input type=\"date\" name=\"new_expiration\" required \n";
    html += "                       style=\"width: 100%; padding: 10px; border-radius: 5px; background: rgba(10, 25, 47, 0.8); border: 1px solid #1e3a5f; color: #e0e0e0;\"\n";
    html += "                       value=\"" + currentDate + "\">\n";
    html += "                <small style=\"color: #8a9bb2; font-size: 12px;\">Формат: ГГГГ-ММ-ДД (например: 2024-12-31)</small>\n";
    html += "            </div>\n";
    html += "            \n";
    html += "            <div class=\"form-group\">\n";
    html += "                <label style=\"display: block; margin-bottom: 8px; color: #e0e0e0;\">\n";
    html += "                    <i class=\"fas fa-sticky-note\"></i> Причина изменения\n";
    html += "                </label>\n";
    html += "                <input type=\"text\" name=\"reason\" \n";
    html += "                       style=\"width: 100%; padding: 10px; border-radius: 5px; background: rgba(10, 25, 47, 0.8); border: 1px solid #1e3a5f; color: #e0e0e0;\"\n";
    html += "                       placeholder=\"Продление лицензии, техническое обслуживание...\">\n";
    html += "            </div>\n";
    html += "        </div>\n";
    html += "        \n";
    html += "        <div style=\"margin-top: 30px; display: flex; gap: 10px;\">\n";
    html += "            <button type=\"submit\" class=\"btn\" style=\"background: #2196f3; color: white; padding: 12px 30px; border: none; border-radius: 5px; cursor: pointer;\">\n";
    html += "                <i class=\"fas fa-save\"></i> Обновить дату\n";
    html += "            </button>\n";
    html += "            \n";
    html += "            <a href=\"/complexes\" class=\"btn\" style=\"background: #6c757d; color: white; padding: 12px 30px; border-radius: 5px; text-decoration: none;\">\n";
    html += "                <i class=\"fas fa-times\"></i> Отмена\n";
    html += "            </a>\n";
    html += "            \n";
    html += "            <button type=\"button\" onclick=\"clearExpiration()\" class=\"btn\" style=\"background: #f44336; color: white; padding: 12px 30px; border: none; border-radius: 5px; cursor: pointer;\">\n";
    html += "                <i class=\"fas fa-trash-alt\"></i> Очистить дату\n";
    html += "            </button>\n";
    html += "        </div>\n";
    html += "    </form>\n";
    html += "    \n";
    html += "    <div style=\"margin-top: 30px; padding: 15px; background: rgba(255, 193, 7, 0.1); border-left: 4px solid #ffc107; border-radius: 5px;\">\n";
    html += "        <h4 style=\"color: #ffc107; margin: 0;\"><i class=\"fas fa-lightbulb\"></i> Рекомендации по датам:</h4>\n";
    html += "        <ul style=\"margin: 10px 0; padding-left: 20px; color: #e0e0e0;\">\n";
    html += "            <li>Указывайте реальную дату окончания лицензии или подписки</li>\n";
    html += "            <li>Для удаления даты используйте кнопку \"Очистить дату\"</li>\n";
    html += "            <li>Если дата неизвестна, оставьте поле пустым</li>\n";
    html += "            <li>Все изменения логируются в системе аудита</li>\n";
    html += "            <li>Формат даты: ГГГГ-ММ-ДД (например: 2024-12-31)</li>\n";
    html += "        </ul>\n";
    html += "    </div>\n";
    html += "</div>\n";
    html += "\n";
    html += "<script>\n";
    html += "function clearExpiration() {\n";
    html += "    if (confirm(\"Вы уверены, что хотите очистить дату истечения?\")) {\n";
    html += "        document.querySelector('input[name=\"new_expiration\"]').value = \"\";\n";
    html += "        document.querySelector('form').submit();\n";
    html += "    }\n";
    html += "}\n";
    html += "</script>\n";

    return html;
}
