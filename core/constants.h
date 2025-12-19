#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <string>

namespace Constants {

    static const int MAX_BUFFER_SIZE = 4096;
    static const int DEFAULT_EXPIRATION_DAYS = 30;
    

    static inline bool isValidDateFormat(const std::string& date) {
        if (date.empty()) return true;
        if (date.length() != 10) return false;
        if (date[4] != '-' || date[7] != '-') return false;
        
        for (int i = 0; i < 10; i++) {
            if (i == 4 || i == 7) continue;
            if (!isdigit(date[i])) return false;
        }
        
        int year = std::stoi(date.substr(0, 4));
        int month = std::stoi(date.substr(5, 2));
        int day = std::stoi(date.substr(8, 2));
        
        if (year < 2000 || year > 2100) return false;
        if (month < 1 || month > 12) return false;
        if (day < 1 || day > 31) return false;
        
        return true;
    }
    
    static inline std::string formatDateForDisplay(const std::string& date) {
        if (date.empty()) return "не указано";
        return date;
    }
    

    namespace Texts {
        static const std::string HOME_TITLE = "Панель управления";
        static const std::string COMPLEXES_TITLE = "Все комплексы безопасности";
        static const std::string SEARCH_TITLE = "Поиск комплексов";
        static const std::string EXPIRING_TITLE = "Истекающие комплексы";
        static const std::string HEALTH_TITLE = "Состояние системы";
    }
}

#endif

