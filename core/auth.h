#ifndef AUTH_H
#define AUTH_H

#include <string>

using namespace std;

class Authentication {
public:
    static int authenticate(const string& username, const string& password) {
        // Простая аутентификация для демонстрации
        if (username == "admin" && password == "admin123") {
            return 1; // Администратор
        } else if (username == "client" && password == "client123") {
            return 2; // Клиент
        }
        return -1; // Неверные credentials
    }
    
    static string getRoleName(int role) {
        return (role == 1) ? "Администратор" : "Клиент";
    }
};

#endif
