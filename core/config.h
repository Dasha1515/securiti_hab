#ifndef CONFIG_H
#define CONFIG_H

#include <cstdlib>
#include <string>

namespace Config {

    static const char* DB_HOST = "localhost";  //
    static const int DB_PORT = 5432;
    static const char* DB_NAME = "security_db";
    static const char* DB_USER = "postgres";
    static const char* DB_PASSWORD = "password";
    
    static const char* SERVER_IP = "0.0.0.0";
    static const int SERVER_PORT = 8085;
    static const int MAX_CLIENTS = 10;
    static const int SOCKET_TIMEOUT = 30;
}

#endif
