#ifndef DATABASE_MANAGER_H
#define DATABASE_MANAGER_H

#include <libpq-fe.h>
#include <string>

using namespace std;

class DatabaseManager {
private:
    PGconn* connection;
    
public:
    DatabaseManager();
    ~DatabaseManager();
    
    bool connect(const string& conninfo);
    bool createTables();
    
    // Методы для комплексов
    string addComplex(const string& name, const string& vendor, const string& model, 
                     const string& ip, const string& version, const string& status,
                     const string& expirationDate = "");
    
    string getAllComplexes();
    string searchComplexes(const string& searchTerm);
    string updateComplexStatus(int id, const string& status);
    string updateExpirationDate(int id, const string& expirationDate);
    string getExpiringComplexes(int daysThreshold);
    string deleteComplex(int id);
    
    // Методы для пользователей
    string addUser(const string& username, const string& email, const string& password_hash);
    string validateUser(const string& username, const string& password_hash);
    string getUserByEmail(const string& email);
    string getUserByUsername(const string& username);
    bool userExists(const string& username, const string& email);
    bool createUsersTable();
    
    // Методы для CVE уязвимостей
    string addCVEManual(const string& cve_id, int complex_id, const string& severity,
                       double cvss_score, const string& description, 
                       const string& affected_versions, const string& mitigation,
                       const string& status, const string& reported_by,
                       const string& notes);
    
    string getAllCVEs();
    string getCVEsByComplex(int complex_id);
    string getCVEsBySeverity(const string& severity);
    string updateCVEStatus(int cve_id, const string& status);
    string deleteCVE(int cve_id);
    string getCriticalCVEs();
    
    // Методы для журнала аудита
    bool createAuditTable();
    string logAudit(const string& username, const string& action, 
                   const string& entity_type, const string& entity_id,
                   const string& details, const string& ip = "");
    string getAuditLogs(int limit = 100);
    string searchAuditLogs(const string& search_term, 
                          const string& date_from = "",
                          const string& date_to = "");
    

    int calculateDaysUntil(const string& dateStr);
    
private:
    void cleanup();
};

#endif
