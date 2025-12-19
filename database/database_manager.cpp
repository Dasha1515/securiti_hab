#include <iostream>
#include <cstring>
#include <libpq-fe.h>
#include <string>
#include <chrono>
#include <sstream>
#include <iomanip>
#include "database_manager.h"
#include "../core/constants.h"
#include "../core/config.h"

using namespace std;

DatabaseManager::DatabaseManager() : connection(nullptr) {}

DatabaseManager::~DatabaseManager() {
    cleanup();
}

void DatabaseManager::cleanup() {
    if (connection) {
        PQfinish(connection);
        connection = nullptr;
    }
}

bool DatabaseManager::connect(const string& conninfo) {
    connection = PQconnectdb(conninfo.c_str());
    if (PQstatus(connection) != CONNECTION_OK) {
        cerr << "Ошибка подключения к базе данных: " << PQerrorMessage(connection) << endl;
        cleanup();
        return false;
    }
    cout << "Успешное подключение к базе данных!" << endl;
    return true;
}

bool DatabaseManager::createTables() {
    const char* query = "CREATE TABLE IF NOT EXISTS security_complexes ("
                       "id SERIAL PRIMARY KEY,"
                       "name VARCHAR(100) NOT NULL,"
                       "vendor VARCHAR(100),"
                       "model VARCHAR(100),"
                       "ip_address INET,"
                       "firmware_version VARCHAR(50),"
                       "status VARCHAR(20),"
                       "expiration_date DATE,"
                       "created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP)";
    
    PGresult* res = PQexec(connection, query);
    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        cerr << "Ошибка создания таблиц: " << PQerrorMessage(connection) << endl;
        PQclear(res);
        return false;
    }
    PQclear(res);
    cout << "Таблицы успешно созданы!" << endl;
    return true;
}

bool DatabaseManager::createAuditTable() {
    const char* query = "CREATE TABLE IF NOT EXISTS audit_log ("
                       "id SERIAL PRIMARY KEY,"
                       "timestamp TIMESTAMP DEFAULT CURRENT_TIMESTAMP,"
                       "username VARCHAR(50) NOT NULL,"
                       "ip_address VARCHAR(45),"
                       "action VARCHAR(50) NOT NULL,"
                       "entity_type VARCHAR(50),"
                       "entity_id VARCHAR(50),"
                       "details TEXT)";
    
    PGresult* res = PQexec(connection, query);
    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        cerr << "Ошибка создания таблицы аудита: " << PQerrorMessage(connection) << endl;
        PQclear(res);
        return false;
    }
    PQclear(res);
    
    const char* indexQuery = "CREATE INDEX IF NOT EXISTS idx_audit_timestamp "
                            "ON audit_log(timestamp DESC)";
    PGresult* idxRes = PQexec(connection, indexQuery);
    if (PQresultStatus(idxRes) != PGRES_COMMAND_OK) {
        cerr << "Ошибка создания индекса: " << PQerrorMessage(connection) << endl;
    }
    PQclear(idxRes);
    
    cout << "Таблица аудита успешно создана!" << endl;
    return true;
}

string DatabaseManager::logAudit(const string& username, const string& action, 
                               const string& entity_type, const string& entity_id,
                               const string& details, const string& ip) {
    const char* query = "INSERT INTO audit_log (username, ip_address, action, "
                       "entity_type, entity_id, details) "
                       "VALUES ($1, $2, $3, $4, $5, $6)";
    
    const char* params[6];
    params[0] = username.c_str();
    params[1] = ip.empty() ? nullptr : ip.c_str();
    params[2] = action.c_str();
    params[3] = entity_type.empty() ? nullptr : entity_type.c_str();
    params[4] = entity_id.empty() ? nullptr : entity_id.c_str();
    params[5] = details.empty() ? nullptr : details.c_str();
    
    PGresult* res = PQexecParams(connection, query, 6, NULL, params, NULL, NULL, 0);
    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        cerr << "Ошибка записи в аудит: " << PQerrorMessage(connection) << endl;
        PQclear(res);
        return "ERROR";
    }
    
    PQclear(res);
    
    time_t now = time(0);
    tm* tm = localtime(&now);
    char timestamp[20];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm);
    
    cout << "[AUDIT] " << timestamp << " | " << username << " | " << action 
         << " | " << entity_type << " | " << entity_id << " | " << details << endl;
    
    return "OK";
}

string DatabaseManager::getAuditLogs(int limit) {
    string query = "SELECT id, timestamp, username, ip_address, action, "
                  "entity_type, entity_id, details "
                  "FROM audit_log "
                  "ORDER BY timestamp DESC "
                  "LIMIT " + to_string(limit);
    
    PGresult* res = PQexec(connection, query.c_str());
    
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        string error = "Ошибка получения аудита: " + string(PQerrorMessage(connection));
        PQclear(res);
        return error;
    }
    
    string result;
    int rows = PQntuples(res);
    
    if (rows == 0) {
        result = "=== ЖУРНАЛ АУДИТА ПУСТ ===\n";
    } else {
        result = "=== ЖУРНАЛ АУДИТА (последние " + to_string(rows) + " записей) ===\n\n";
        
        for (int i = 0; i < rows; i++) {
            result += "Запись #" + string(PQgetvalue(res, i, 0)) + "\n";
            result += "  Время: " + string(PQgetvalue(res, i, 1)) + "\n";
            result += "  Пользователь: " + string(PQgetvalue(res, i, 2)) + "\n";
            
            if (!PQgetisnull(res, i, 3)) {
                result += "  IP-адрес: " + string(PQgetvalue(res, i, 3)) + "\n";
            }
            
            result += "  Действие: " + string(PQgetvalue(res, i, 4)) + "\n";
            
            if (!PQgetisnull(res, i, 5)) {
                result += "  Тип объекта: " + string(PQgetvalue(res, i, 5)) + "\n";
            }
            
            if (!PQgetisnull(res, i, 6)) {
                result += "  ID объекта: " + string(PQgetvalue(res, i, 6)) + "\n";
            }
            
            if (!PQgetisnull(res, i, 7)) {
                result += "  Детали: " + string(PQgetvalue(res, i, 7)) + "\n";
            }
            
            result += "  ------------------------------------\n";
        }
    }
    
    PQclear(res);
    return result;
}

string DatabaseManager::addComplex(const string& name, const string& vendor, const string& model, 
                                 const string& ip, const string& version, const string& status,
                                 const string& expirationDate) {
    
    if (!expirationDate.empty() && !Constants::isValidDateFormat(expirationDate)) {
        return "Ошибка: Некорректный формат даты. Используйте ГГГГ-ММ-ДД";
    }
    
    const char* query = "INSERT INTO security_complexes (name, vendor, model, ip_address, firmware_version, status, expiration_date) "
                       "VALUES ($1, $2, $3, $4, $5, $6, $7) RETURNING id";
    
    const char* params[7];
    params[0] = name.c_str();
    params[1] = vendor.c_str();
    params[2] = model.c_str();
    params[3] = ip.c_str();
    params[4] = version.c_str();
    params[5] = status.c_str();
    params[6] = expirationDate.empty() ? nullptr : expirationDate.c_str();
    
    PGresult* res = PQexecParams(connection, query, 7, NULL, params, NULL, NULL, 0);
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        string error = "Ошибка добавления: " + string(PQerrorMessage(connection));
        PQclear(res);
        return error;
    }
    
    string newId = string(PQgetvalue(res, 0, 0));
    string result = "Комплекс добавлен с ID: " + newId;
    PQclear(res);
    
    logAudit("admin", "ADD_COMPLEX", "complex", newId, 
             "Добавлен: " + name + ", Производитель: " + vendor + ", Модель: " + model);
    
    return result;
}

string DatabaseManager::getAllComplexes() {
    const char* query = "SELECT id, name, vendor, model, ip_address, firmware_version, status, "
                       "expiration_date FROM security_complexes ORDER BY id";
    
    PGresult* res = PQexec(connection, query);
    
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        string error = "Ошибка запроса: " + string(PQerrorMessage(connection));
        PQclear(res);
        return error;
    }
    
    string result;
    int rows = PQntuples(res);
    
    if (rows == 0) {
        result = "Комплексы не найдены\n";
    } else {
        result = "=== СПИСОК ВСЕХ КОМПЛЕКСОВ ===\n";
        result += "Всего комплексов: " + to_string(rows) + "\n\n";
        
        for (int i = 0; i < rows; i++) {
            result += "ID: " + string(PQgetvalue(res, i, 0)) + "\n";
            result += "  Название: " + string(PQgetvalue(res, i, 1)) + "\n";
            result += "  Производитель: " + string(PQgetvalue(res, i, 2)) + "\n";
            result += "  Модель: " + string(PQgetvalue(res, i, 3)) + "\n";
            result += "  IP: " + string(PQgetvalue(res, i, 4)) + "\n";
            result += "  Версия: " + string(PQgetvalue(res, i, 5)) + "\n";
            result += "  Статус: " + string(PQgetvalue(res, i, 6)) + "\n";
            
            string expirationDate = PQgetisnull(res, i, 7) ? "" : string(PQgetvalue(res, i, 7));
            result += "  Истекает: " + Constants::formatDateForDisplay(expirationDate);
            
            if (!expirationDate.empty()) {
                int daysLeft = calculateDaysUntil(expirationDate);
                if (daysLeft >= 0) {
                    result += " (осталось дней: " + to_string(daysLeft) + ")";
                } else {
                    result += " (срок истек " + to_string(-daysLeft) + " дней назад)";
                }
            }
            result += "\n";
            result += "  ------------------------------------\n";
        }
    }
    
    PQclear(res);
    return result;
}

string DatabaseManager::searchComplexes(const string& searchTerm) {
    string query = "SELECT id, name, vendor, model, ip_address, firmware_version, status, "
                  "expiration_date FROM security_complexes "
                  "WHERE name ILIKE $1 OR vendor ILIKE $1 OR model ILIKE $1 "
                  "ORDER BY id";
    
    string searchPattern = "%" + searchTerm + "%";
    const char* params[1] = {searchPattern.c_str()};
    
    PGresult* res = PQexecParams(connection, query.c_str(), 1, NULL, params, NULL, NULL, 0);
    
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        string error = "Ошибка поиска: " + string(PQerrorMessage(connection));
        PQclear(res);
        return error;
    }
    
    string result;
    int rows = PQntuples(res);
    
    if (rows == 0) {
        result = "По запросу '" + searchTerm + "' ничего не найдено\n";
    } else {
        result = "=== РЕЗУЛЬТАТЫ ПОИСКА: '" + searchTerm + "' ===\n";
        result += "Найдено комплексов: " + to_string(rows) + "\n\n";
        
        for (int i = 0; i < rows; i++) {
            result += "ID: " + string(PQgetvalue(res, i, 0)) + " | ";
            result += "Название: " + string(PQgetvalue(res, i, 1)) + " | ";
            result += "Производитель: " + string(PQgetvalue(res, i, 2)) + " | ";
            result += "Модель: " + string(PQgetvalue(res, i, 3)) + " | ";
            result += "IP: " + string(PQgetvalue(res, i, 4)) + " | ";
            result += "Версия: " + string(PQgetvalue(res, i, 5)) + " | ";
            result += "Статус: " + string(PQgetvalue(res, i, 6)) + " | ";
            
            string expirationDate = PQgetisnull(res, i, 7) ? "" : string(PQgetvalue(res, i, 7));
            result += "Истекает: " + Constants::formatDateForDisplay(expirationDate);
            
            if (!expirationDate.empty()) {
                int daysLeft = calculateDaysUntil(expirationDate);
                if (daysLeft >= 0) {
                    result += " (" + to_string(daysLeft) + " дн.)";
                } else {
                    result += " (истек)";
                }
            }
            result += "\n";
        }
    }
    
    PQclear(res);
    return result;
}

string DatabaseManager::updateComplexStatus(int id, const string& status) {
    string oldStatus = "";
    const char* selectQuery = "SELECT status FROM security_complexes WHERE id = $1";
    string id_str = to_string(id);
    const char* selectParams[1] = {id_str.c_str()};
    
    PGresult* selectRes = PQexecParams(connection, selectQuery, 1, NULL, selectParams, NULL, NULL, 0);
    if (PQresultStatus(selectRes) == PGRES_TUPLES_OK && PQntuples(selectRes) > 0) {
        oldStatus = string(PQgetvalue(selectRes, 0, 0));
    }
    PQclear(selectRes);
    
    const char* query = "UPDATE security_complexes SET status = $1 WHERE id = $2";
    const char* params[2] = {status.c_str(), id_str.c_str()};
    
    PGresult* res = PQexecParams(connection, query, 2, NULL, params, NULL, NULL, 0);
    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        string error = "Ошибка обновления: " + string(PQerrorMessage(connection));
        PQclear(res);
        return error;
    }
    
    int affected = atoi(PQcmdTuples(res));
    if (affected == 0) {
        string error = "Ошибка: Комплекс с ID " + to_string(id) + " не найден";
        PQclear(res);
        return error;
    }
    
    string result = "Статус комплекса " + to_string(id) + " обновлен на: " + status;
    PQclear(res);
    
    logAudit("admin", "UPDATE_STATUS", "complex", to_string(id), 
             "Статус изменен: " + oldStatus + " → " + status);
    
    return result;
}

string DatabaseManager::updateExpirationDate(int id, const string& expirationDate) {
    if (!expirationDate.empty() && !Constants::isValidDateFormat(expirationDate)) {
        return "Ошибка: Некорректный формат даты. Используйте ГГГГ-ММ-ДД";
    }
    
    string oldDate = "";
    const char* selectQuery = "SELECT expiration_date FROM security_complexes WHERE id = $1";
    string id_str = to_string(id);
    const char* selectParams[1] = {id_str.c_str()};
    
    PGresult* selectRes = PQexecParams(connection, selectQuery, 1, NULL, selectParams, NULL, NULL, 0);
    if (PQresultStatus(selectRes) == PGRES_TUPLES_OK && PQntuples(selectRes) > 0) {
        if (!PQgetisnull(selectRes, 0, 0)) {
            oldDate = string(PQgetvalue(selectRes, 0, 0));
        } else {
            oldDate = "не указано";
        }
    }
    PQclear(selectRes);
    
    const char* query;
    const char* params[2];
    
    if (expirationDate.empty()) {
        query = "UPDATE security_complexes SET expiration_date = NULL WHERE id = $1";
        params[0] = id_str.c_str();
        params[1] = nullptr;
    } else {
        query = "UPDATE security_complexes SET expiration_date = $1 WHERE id = $2";
        params[0] = expirationDate.c_str();
        params[1] = id_str.c_str();
    }
    
    PGresult* res;
    if (expirationDate.empty()) {
        res = PQexecParams(connection, query, 1, NULL, params, NULL, NULL, 0);
    } else {
        res = PQexecParams(connection, query, 2, NULL, params, NULL, NULL, 0);
    }
    
    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        string error = "Ошибка обновления даты: " + string(PQerrorMessage(connection));
        PQclear(res);
        return error;
    }
    
    int affected = atoi(PQcmdTuples(res));
    if (affected == 0) {
        string error = "Ошибка: Комплекс с ID " + to_string(id) + " не найден";
        PQclear(res);
        return error;
    }
    
    string newDate = expirationDate.empty() ? "не указано" : expirationDate;
    string result = "Дата истечения комплекса " + to_string(id) + " ";
    result += expirationDate.empty() ? "удалена" : "обновлена на: " + expirationDate;
    
    PQclear(res);
    
    logAudit("admin", "UPDATE_EXPIRATION", "complex", to_string(id), 
             "Дата изменена: " + oldDate + " → " + newDate);
    
    return result;
}

string DatabaseManager::getExpiringComplexes(int daysThreshold) {
    string query = "SELECT id, name, vendor, expiration_date, status "
                  "FROM security_complexes "
                  "WHERE expiration_date IS NOT NULL "
                  "AND expiration_date BETWEEN CURRENT_DATE AND CURRENT_DATE + INTERVAL '1 day' * $1 "
                  "ORDER BY expiration_date";
    
    string thresholdStr = to_string(daysThreshold);
    const char* params[1] = {thresholdStr.c_str()};
    
    PGresult* res = PQexecParams(connection, query.c_str(), 1, NULL, params, NULL, NULL, 0);
    
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        string error = "Ошибка запроса: " + string(PQerrorMessage(connection));
        PQclear(res);
        return error;
    }
    
    string result;
    int rows = PQntuples(res);
    
    if (rows == 0) {
        result = "Нет комплексов с истекающим сроком в течение " + 
                to_string(daysThreshold) + " дней\n";
    } else {
        result = "=== КОМПЛЕКСЫ С ИСТЕКАЮЩИМ СРОКОМ ===\n";
        result += "Период проверки: " + to_string(daysThreshold) + " дней\n";
        result += "Найдено: " + to_string(rows) + " комплексов\n\n";
        
        for (int i = 0; i < rows; i++) {
            string id = PQgetvalue(res, i, 0);
            string name = PQgetvalue(res, i, 1);
            string vendor = PQgetvalue(res, i, 2);
            string expirationDate = PQgetvalue(res, i, 3);
            string status = PQgetvalue(res, i, 4);
            
            int daysLeft = calculateDaysUntil(expirationDate);
            
            string urgency = "";
            if (daysLeft <= 7) urgency = "СРОЧНО!";
            else if (daysLeft <= 14) urgency = "ВНИМАНИЕ";
            else urgency = " ⚪";
            
            result += "ID: " + id + urgency + "\n";
            result += "  Название: " + name + "\n";
            result += "  Производитель: " + vendor + "\n";
            result += "  Истекает: " + expirationDate + "\n";
            result += "  Осталось дней: " + to_string(daysLeft) + "\n";
            result += "  Статус: " + status + "\n";
            
            if (daysLeft <= 7) {
                result += "  ⚠️  ТРЕБУЕТСЯ НЕМЕДЛЕННОЕ ВНИМАНИЕ!\n";
            } else if (daysLeft <= 30) {
                result += "  ⚠️  Требуется обновление в ближайшее время\n";
            }
            
            result += "  ------------------------------------\n";
        }
        
        query = "SELECT COUNT(*) FROM security_complexes "
                "WHERE expiration_date IS NOT NULL "
                "AND expiration_date < CURRENT_DATE";
        
        PGresult* expiredRes = PQexec(connection, query.c_str());
        if (PQresultStatus(expiredRes) == PGRES_TUPLES_OK) {
            int expiredCount = atoi(PQgetvalue(expiredRes, 0, 0));
            if (expiredCount > 0) {
                result += "\n⚠️  ВНИМАНИЕ: Имеется " + to_string(expiredCount) + 
                         " просроченных комплексов!\n";
                result += "   Используйте команду поиска для их обнаружения.\n";
            }
        }
        PQclear(expiredRes);
    }
    
    PQclear(res);
    return result;
}

string DatabaseManager::deleteComplex(int id) {
    string name = "";
    const char* selectQuery = "SELECT name FROM security_complexes WHERE id = $1";
    string id_str = to_string(id);
    const char* selectParams[1] = {id_str.c_str()};
    
    PGresult* selectRes = PQexecParams(connection, selectQuery, 1, NULL, selectParams, NULL, NULL, 0);
    if (PQresultStatus(selectRes) == PGRES_TUPLES_OK && PQntuples(selectRes) > 0) {
        name = string(PQgetvalue(selectRes, 0, 0));
    }
    PQclear(selectRes);
    
    const char* query = "DELETE FROM security_complexes WHERE id = $1";
    const char* params[1] = {id_str.c_str()};
    
    PGresult* res = PQexecParams(connection, query, 1, NULL, params, NULL, NULL, 0);
    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        string error = "Ошибка удаления: " + string(PQerrorMessage(connection));
        PQclear(res);
        return error;
    }
    
    int affected = atoi(PQcmdTuples(res));
    if (affected == 0) {
        string error = "Ошибка: Комплекс с ID " + to_string(id) + " не найден";
        PQclear(res);
        return error;
    }
    
    string result = "Комплекс " + to_string(id) + " успешно удален";
    PQclear(res);
    
    logAudit("admin", "DELETE_COMPLEX", "complex", to_string(id), 
             "Удален комплекс: " + name);
    
    return result;
}

int DatabaseManager::calculateDaysUntil(const string& dateStr) {
    if (dateStr.empty()) return -1;
    
    try {
        tm tm = {};
        istringstream ss(dateStr);
        ss >> get_time(&tm, "%Y-%m-%d");
        
        if (ss.fail()) return -1;
        
        time_t expTime = mktime(&tm);
        
        time_t now = time(nullptr);
        
        double diff = difftime(expTime, now);
        
        return static_cast<int>(diff / (60 * 60 * 24));
    } catch (...) {
        return -1;
    }
}

bool DatabaseManager::createUsersTable() {
    const char* query = "CREATE TABLE IF NOT EXISTS users ("
                       "id SERIAL PRIMARY KEY,"
                       "username VARCHAR(20) UNIQUE NOT NULL,"
                       "email VARCHAR(100) UNIQUE NOT NULL,"
                       "password_hash VARCHAR(64) NOT NULL,"
                       "created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,"
                       "last_login TIMESTAMP)";
    
    PGresult* res = PQexec(connection, query);
    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        cerr << "Ошибка создания таблицы пользователей: " << PQerrorMessage(connection) << endl;
        PQclear(res);
        return false;
    }
    PQclear(res);
    cout << "Таблица пользователей успешно создана!" << endl;
    return true;
}

bool DatabaseManager::userExists(const string& username, const string& email) {
    const char* query = "SELECT COUNT(*) FROM users WHERE username = $1 OR email = $2";
    const char* params[2] = {username.c_str(), email.c_str()};
    
    PGresult* res = PQexecParams(connection, query, 2, NULL, params, NULL, NULL, 0);
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        cerr << "Ошибка проверки пользователя: " << PQerrorMessage(connection) << endl;
        PQclear(res);
        return false;
    }
    
    int count = atoi(PQgetvalue(res, 0, 0));
    PQclear(res);
    return count > 0;
}

string DatabaseManager::addUser(const string& username, const string& email, const string& password_hash) {
    if (userExists(username, email)) {
        return "Ошибка: Пользователь с таким именем или email уже существует";
    }
    
    if (username.length() < 3 || username.length() > 20) {
        return "Ошибка: Имя пользователя должно быть от 3 до 20 символов";
    }
    
    const char* query = "INSERT INTO users (username, email, password_hash) "
                       "VALUES ($1, $2, $3) RETURNING id";
    
    const char* params[3];
    params[0] = username.c_str();
    params[1] = email.c_str();
    params[2] = password_hash.c_str();
    
    PGresult* res = PQexecParams(connection, query, 3, NULL, params, NULL, NULL, 0);
    
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        string error = "Ошибка добавления пользователя: " + string(PQerrorMessage(connection));
        PQclear(res);
        return error;
    }
    
    string newId = PQgetvalue(res, 0, 0);
    
    string result = "Пользователь '" + username + "' успешно зарегистрирован с ID: " + newId;
    PQclear(res);
    
    logAudit(username, "REGISTER", "user", newId, 
             "Зарегистрирован с email: " + email);
    
    return result;
}

string DatabaseManager::validateUser(const string& username, const string& password_hash) {
    const char* query = "SELECT id, username, email FROM users WHERE username = $1 AND password_hash = $2";
    const char* params[2] = {username.c_str(), password_hash.c_str()};
    
    PGresult* res = PQexecParams(connection, query, 2, NULL, params, NULL, NULL, 0);
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        string error = "Ошибка проверки пользователя: " + string(PQerrorMessage(connection));
        PQclear(res);
        return error;
    }
    
    int rows = PQntuples(res);
    if (rows == 0) {
        logAudit(username, "LOGIN_FAILED", "user", "", 
                 "Неудачная попытка входа (неверный пароль)");
        
        PQclear(res);
        return "Ошибка: Неверное имя пользователя или пароль";
    }
    
    string id = PQgetvalue(res, 0, 0);
    string updateQuery = "UPDATE users SET last_login = CURRENT_TIMESTAMP WHERE id = $1";
    const char* updateParams[1] = {id.c_str()};
    PGresult* updateRes = PQexecParams(connection, updateQuery.c_str(), 1, NULL, updateParams, NULL, NULL, 0);
    if (updateRes) {
        PQclear(updateRes);
    }
    
    string result = "OK:";
    result += PQgetvalue(res, 0, 0);
    result += ":";
    result += PQgetvalue(res, 0, 1);
    result += ":";
    result += PQgetvalue(res, 0, 2);
    
    logAudit(username, "LOGIN_SUCCESS", "user", id, 
             "Успешный вход в систему");
    
    PQclear(res);
    return result;
}

string DatabaseManager::getUserByEmail(const string& email) {
    const char* query = "SELECT id, username, email, created_at FROM users WHERE email = $1";
    const char* params[1] = {email.c_str()};
    
    PGresult* res = PQexecParams(connection, query, 1, NULL, params, NULL, NULL, 0);
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        string error = "Ошибка поиска пользователя: " + string(PQerrorMessage(connection));
        PQclear(res);
        return error;
    }
    
    int rows = PQntuples(res);
    if (rows == 0) {
        PQclear(res);
        return "Пользователь с email '" + email + "' не найден";
    }
    
    string result = "ID: " + string(PQgetvalue(res, 0, 0)) + "\n";
    result += "Имя пользователя: " + string(PQgetvalue(res, 0, 1)) + "\n";
    result += "Email: " + string(PQgetvalue(res, 0, 2)) + "\n";
    result += "Дата регистрации: " + string(PQgetvalue(res, 0, 3));
    
    PQclear(res);
    return result;
}

string DatabaseManager::getUserByUsername(const string& username) {
    const char* query = "SELECT id, username, email, created_at, last_login FROM users WHERE username = $1";
    const char* params[1] = {username.c_str()};
    
    PGresult* res = PQexecParams(connection, query, 1, NULL, params, NULL, NULL, 0);
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        string error = "Ошибка поиска пользователя: " + string(PQerrorMessage(connection));
        PQclear(res);
        return error;
    }
    
    int rows = PQntuples(res);
    if (rows == 0) {
        PQclear(res);
        return "Пользователь '" + username + "' не найден";
    }
    
    string result = "ID: " + string(PQgetvalue(res, 0, 0)) + "\n";
    result += "Имя пользователя: " + string(PQgetvalue(res, 0, 1)) + "\n";
    result += "Email: " + string(PQgetvalue(res, 0, 2)) + "\n";
    result += "Дата регистрации: " + string(PQgetvalue(res, 0, 3)) + "\n";
    
    if (!PQgetisnull(res, 0, 4)) {
        result += "Последний вход: " + string(PQgetvalue(res, 0, 4));
    } else {
        result += "Последний вход: никогда";
    }
    
    PQclear(res);
    return result;
}

string DatabaseManager::addCVEManual(const string& cve_id, int complex_id, const string& severity,
                                   double cvss_score, const string& description,
                                   const string& affected_versions, const string& mitigation,
                                   const string& status, const string& reported_by,
                                   const string& notes) {
    
    if (cve_id.find("CVE-") != 0 || cve_id.length() < 10) {
        return "Ошибка: Неверный формат CVE ID. Должен быть: CVE-YYYY-NNNN...";
    }
    
    const char* query = "INSERT INTO cve_vulnerabilities (cve_id, complex_id, severity, "
                       "cvss_score, description, affected_versions, mitigation, "
                       "status, reported_by, notes) "
                       "VALUES ($1, $2, $3, $4, $5, $6, $7, $8, $9, $10) RETURNING id";
    
    string complex_id_str = complex_id > 0 ? to_string(complex_id) : "";
    
    string cvss_score_str;
    if (cvss_score > 0) {
        std::stringstream ss;
        ss.imbue(std::locale("C"));
        ss << std::fixed << std::setprecision(1) << cvss_score;
        cvss_score_str = ss.str();
    }
    
    const char* params[10];
    params[0] = cve_id.c_str();
    params[1] = complex_id > 0 ? complex_id_str.c_str() : nullptr;
    params[2] = severity.c_str();
    params[3] = cvss_score > 0 ? cvss_score_str.c_str() : nullptr;
    params[4] = description.c_str();
    params[5] = affected_versions.empty() ? nullptr : affected_versions.c_str();
    params[6] = mitigation.empty() ? nullptr : mitigation.c_str();
    params[7] = status.empty() ? "open" : status.c_str();
    params[8] = reported_by.empty() ? "manual" : reported_by.c_str();
    params[9] = notes.empty() ? nullptr : notes.c_str();
    
    PGresult* res = PQexecParams(connection, query, 10, NULL, params, NULL, NULL, 0);
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        string error = "Ошибка добавления CVE: " + string(PQerrorMessage(connection));
        PQclear(res);
        return error;
    }
    
    string newId = string(PQgetvalue(res, 0, 0));
    string result = "CVE уязвимость " + cve_id + " добавлена с ID: " + newId;
    PQclear(res);
    
    string auditDetails = "CVE: " + cve_id + ", Серьезность: " + severity;
    if (complex_id > 0) {
        auditDetails += ", Комплекс ID: " + to_string(complex_id);
    }
    logAudit("admin", "ADD_CVE", "cve", cve_id, auditDetails);
    
    return result;
}

string DatabaseManager::getAllCVEs() {
    const char* query = "SELECT cv.id, cv.cve_id, cv.complex_id, sc.name, cv.severity, "
                       "cv.cvss_score, cv.description, cv.affected_versions, "
                       "cv.mitigation, cv.status, cv.discovered_date, "
                       "cv.mitigated_date, cv.reported_by, cv.notes "
                       "FROM cve_vulnerabilities cv "
                       "LEFT JOIN security_complexes sc ON cv.complex_id = sc.id "
                       "ORDER BY cv.cvss_score DESC NULLS LAST, cv.discovered_date DESC";
    
    PGresult* res = PQexec(connection, query);
    
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        string error = "Ошибка запроса CVE: " + string(PQerrorMessage(connection));
        PQclear(res);
        return error;
    }
    
    string result;
    int rows = PQntuples(res);
    
    if (rows == 0) {
        result = "CVE уязвимости не найдены\n";
    } else {
        result = "=== СПИСОК ВСЕХ CVE УЯЗВИМОСТЕЙ ===\n";
        result += "Всего уязвимостей: " + to_string(rows) + "\n\n";
        
        for (int i = 0; i < rows; i++) {
            string id = PQgetvalue(res, i, 0);
            string cve_id = PQgetvalue(res, i, 1);
            string complex_id = PQgetisnull(res, i, 2) ? "" : PQgetvalue(res, i, 2);
            string complex_name = PQgetisnull(res, i, 3) ? "" : PQgetvalue(res, i, 3);
            string severity = PQgetvalue(res, i, 4);
            string cvss_score = PQgetisnull(res, i, 5) ? "N/A" : PQgetvalue(res, i, 5);
            string description = PQgetvalue(res, i, 6);
            string affected_versions = PQgetisnull(res, i, 7) ? "" : PQgetvalue(res, i, 7);
            string mitigation = PQgetisnull(res, i, 8) ? "" : PQgetvalue(res, i, 8);
            string status = PQgetvalue(res, i, 9);
            string discovered_date = PQgetvalue(res, i, 10);
            string mitigated_date = PQgetisnull(res, i, 11) ? "" : PQgetvalue(res, i, 11);
            string reported_by = PQgetvalue(res, i, 12);
            string notes = PQgetisnull(res, i, 13) ? "" : PQgetvalue(res, i, 13);
            
            string severity_icon = "⚪";
            if (severity == "critical" || severity == "CRITICAL") severity_icon = "";
            else if (severity == "high" || severity == "HIGH") severity_icon = "";
            else if (severity == "medium" || severity == "MEDIUM") severity_icon = "";
            else if (severity == "low" || severity == "LOW") severity_icon = "";
            
            result += "ID: " + id + " | " + severity_icon + " " + cve_id + " | ";
            result += "Серьезность: " + severity + " | ";
            result += "CVSS: " + cvss_score + "\n";
            
            if (!complex_id.empty()) {
                result += "  Комплекс: [" + complex_id + "] " + complex_name + "\n";
            }
            
            result += "  Описание: " + description.substr(0, 100) + 
                     (description.length() > 100 ? "..." : "") + "\n";
            
            if (!affected_versions.empty()) {
                result += "  Затронутые версии: " + affected_versions + "\n";
            }
            
            result += "  Статус: " + status + " | ";
            result += "Обнаружена: " + discovered_date + " | ";
            result += "Источник: " + reported_by + "\n";
            
            if (!mitigation.empty()) {
                result += "  Меры по устранению: " + mitigation.substr(0, 80) + 
                         (mitigation.length() > 80 ? "..." : "") + "\n";
            }
            
            if (!mitigated_date.empty()) {
                result += "  Устранена: " + mitigated_date + "\n";
            }
            
            result += "  ------------------------------------\n";
        }
    }
    
    PQclear(res);
    return result;
}

string DatabaseManager::getCVEsByComplex(int complex_id) {
    const char* query = "SELECT id, cve_id, severity, cvss_score, description, "
                       "status, discovered_date, mitigated_date "
                       "FROM cve_vulnerabilities "
                       "WHERE complex_id = $1 "
                       "ORDER BY cvss_score DESC NULLS LAST";
    
    string id_str = to_string(complex_id);
    const char* params[1] = {id_str.c_str()};
    
    PGresult* res = PQexecParams(connection, query, 1, NULL, params, NULL, NULL, 0);
    
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        string error = "Ошибка запроса CVE для комплекса: " + string(PQerrorMessage(connection));
        PQclear(res);
        return error;
    }
    
    string result;
    int rows = PQntuples(res);
    
    if (rows == 0) {
        result = "Для комплекса ID " + to_string(complex_id) + " CVE уязвимостей не найдено\n";
    } else {
        result = "=== CVE УЯЗВИМОСТИ ДЛЯ КОМПЛЕКСА ID " + to_string(complex_id) + " ===\n";
        result += "Найдено уязвимостей: " + to_string(rows) + "\n\n";
        
        for (int i = 0; i < rows; i++) {
            result += "ID: " + string(PQgetvalue(res, i, 0)) + " | ";
            result += "CVE: " + string(PQgetvalue(res, i, 1)) + " | ";
            result += "Серьезность: " + string(PQgetvalue(res, i, 2)) + " | ";
            
            string cvss = PQgetisnull(res, i, 3) ? "N/A" : string(PQgetvalue(res, i, 3));
            result += "CVSS: " + cvss + " | ";
            result += "Статус: " + string(PQgetvalue(res, i, 5)) + "\n";
            
            string desc = string(PQgetvalue(res, i, 4));
            result += "  " + desc.substr(0, 60) + 
                     (desc.length() > 60 ? "..." : "") + "\n";
            
            result += "  Обнаружена: " + string(PQgetvalue(res, i, 6));
            
            if (!PQgetisnull(res, i, 7)) {
                result += " | Устранена: " + string(PQgetvalue(res, i, 7));
            }
            result += "\n  ------------------------------------\n";
        }
    }
    
    PQclear(res);
    return result;
}

string DatabaseManager::getCriticalCVEs() {
    const char* query = "SELECT id, cve_id, complex_id, severity, cvss_score, "
                       "description, status, discovered_date "
                       "FROM cve_vulnerabilities "
                       "WHERE severity IN ('critical', 'CRITICAL', 'high', 'HIGH') "
                       "AND status != 'mitigated' "
                       "ORDER BY cvss_score DESC NULLS LAST, discovered_date DESC";
    
    PGresult* res = PQexec(connection, query);
    
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        string error = "Ошибка запроса критических CVE: " + string(PQerrorMessage(connection));
        PQclear(res);
        return error;
    }
    
    string result;
    int rows = PQntuples(res);
    
    if (rows == 0) {
        result = "Критических/высоких CVE уязвимостей с открытым статусом не найдено\n";
    } else {
        result = "=== КРИТИЧЕСКИЕ/ВЫСОКИЕ CVE УЯЗВИМОСТИ ===\n";
        result += "⚠️  Требуют немедленного внимания: " + to_string(rows) + "\n\n";
        
        for (int i = 0; i < rows; i++) {
            string id = PQgetvalue(res, i, 0);
            string cve_id = PQgetvalue(res, i, 1);
            string complex_id = PQgetisnull(res, i, 2) ? "" : PQgetvalue(res, i, 2);
            string severity = PQgetvalue(res, i, 3);
            string cvss_score = PQgetisnull(res, i, 4) ? "N/A" : PQgetvalue(res, i, 4);
            string description = PQgetvalue(res, i, 5);
            string status = PQgetvalue(res, i, 6);
            string discovered_date = PQgetvalue(res, i, 7);
            
            string urgency = (severity == "critical" || severity == "CRITICAL") ? "СРОЧНО!" : "ВНИМАНИЕ";
            
            result += "ID: " + id + " | " + urgency + "\n";
            result += "  CVE: " + cve_id + " | ";
            result += "Серьезность: " + severity + " | ";
            result += "CVSS: " + cvss_score + "\n";
            
            if (!complex_id.empty()) {
                result += "  Комплекс ID: " + complex_id + "\n";
            }
            
            result += "  Описание: " + description.substr(0, 80) + 
                     (description.length() > 80 ? "..." : "") + "\n";
            result += "  Статус: " + status + " | ";
            result += "Обнаружена: " + discovered_date + "\n";
            result += "  ------------------------------------\n";
        }
    }
    
    PQclear(res);
    return result;
}

string DatabaseManager::updateCVEStatus(int cve_id, const string& status) {
    const char* query;
    const char* params[2];
    string id_str = to_string(cve_id);
    
    if (status == "mitigated") {
        query = "UPDATE cve_vulnerabilities SET status = $1, mitigated_date = CURRENT_DATE WHERE id = $2";
    } else {
        query = "UPDATE cve_vulnerabilities SET status = $1, mitigated_date = NULL WHERE id = $2";
    }
    
    params[0] = status.c_str();
    params[1] = id_str.c_str();
    
    PGresult* res = PQexecParams(connection, query, 2, NULL, params, NULL, NULL, 0);
    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        string error = "Ошибка обновления статуса CVE: " + string(PQerrorMessage(connection));
        PQclear(res);
        return error;
    }
    
    int affected = atoi(PQcmdTuples(res));
    if (affected == 0) {
        string error = "Ошибка: CVE с ID " + to_string(cve_id) + " не найдена";
        PQclear(res);
        return error;
    }
    
    string result = "Статус CVE " + to_string(cve_id) + " обновлен на: " + status;
    if (status == "mitigated") {
        result += " (дата устранения установлена)";
    }
    
    PQclear(res);
    
    logAudit("admin", "UPDATE_CVE_STATUS", "cve", to_string(cve_id), 
             "Новый статус: " + status);
    
    return result;
}

string DatabaseManager::deleteCVE(int cve_id) {
    string cveId = "";
    const char* selectQuery = "SELECT cve_id FROM cve_vulnerabilities WHERE id = $1";
    string id_str = to_string(cve_id);
    const char* selectParams[1] = {id_str.c_str()};
    
    PGresult* selectRes = PQexecParams(connection, selectQuery, 1, NULL, selectParams, NULL, NULL, 0);
    if (PQresultStatus(selectRes) == PGRES_TUPLES_OK && PQntuples(selectRes) > 0) {
        cveId = string(PQgetvalue(selectRes, 0, 0));
    }
    PQclear(selectRes);
    
    const char* query = "DELETE FROM cve_vulnerabilities WHERE id = $1";
    const char* params[1] = {id_str.c_str()};
    
    PGresult* res = PQexecParams(connection, query, 1, NULL, params, NULL, NULL, 0);
    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        string error = "Ошибка удаления CVE: " + string(PQerrorMessage(connection));
        PQclear(res);
        return error;
    }
    
    int affected = atoi(PQcmdTuples(res));
    if (affected == 0) {
        string error = "Ошибка: CVE с ID " + to_string(cve_id) + " не найдена";
        PQclear(res);
        return error;
    }
    
    string result = "CVE " + to_string(cve_id) + " успешно удалена";
    PQclear(res);
    
    logAudit("admin", "DELETE_CVE", "cve", cveId, 
             "Удалена CVE уязвимость");
    
    return result;
}
