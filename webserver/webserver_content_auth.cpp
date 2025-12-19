#include "webserver.h"
#include <iostream>
#include <QDate>
#include <QUrl>

using namespace std;

QString WebServer::generateRegisterFormContent()
{
    return QString(R"(
        <div class="card" style="max-width: 500px; margin: 0 auto;">
            <h2><i class="fas fa-user-plus"></i> Регистрация</h2>
            <form method="post" action="/register">
                <div class="form-group">
                    <label style="color: #e0e0e0;">Имя пользователя</label>
                    <input type="text" name="username" required 
                           style="width: 100%; padding: 10px; border-radius: 5px; background: rgba(10, 25, 47, 0.8); border: 1px solid #1e3a5f; color: #e0e0e0;">
                </div>
                <div class="form-group">
                    <label style="color: #e0e0e0;">Email</label>
                    <input type="email" name="email" required 
                           style="width: 100%; padding: 10px; border-radius: 5px; background: rgba(10, 25, 47, 0.8); border: 1px solid #1e3a5f; color: #e0e0e0;">
                </div>
                <div class="form-group">
                    <label style="color: #e0e0e0;">Пароль</label>
                    <input type="password" name="password" required 
                           style="width: 100%; padding: 10px; border-radius: 5px; background: rgba(10, 25, 47, 0.8); border: 1px solid #1e3a5f; color: #e0e0e0;">
                </div>
                <button type="submit" class="btn" style="background: #28a745; color: white; padding: 12px 30px; border: none; border-radius: 5px; cursor: pointer; width: 100%;">
                    <i class="fas fa-user-plus"></i> Зарегистрироваться
                </button>
            </form>
        </div>
    )");
}

QString WebServer::generateLoginFormContent()
{
    return QString(R"(
        <div class="card" style="max-width: 400px; margin: 0 auto;">
            <h2><i class="fas fa-sign-in-alt"></i> Вход в систему</h2>
            <form method="post" action="/login">
                <div class="form-group">
                    <label style="color: #e0e0e0;">Имя пользователя</label>
                    <input type="text" name="username" required 
                           style="width: 100%; padding: 10px; border-radius: 5px; background: rgba(10, 25, 47, 0.8); border: 1px solid #1e3a5f; color: #e0e0e0;">
                </div>
                <div class="form-group">
                    <label style="color: #e0e0e0;">Пароль</label>
                    <input type="password" name="password" required 
                           style="width: 100%; padding: 10px; border-radius: 5px; background: rgba(10, 25, 47, 0.8); border: 1px solid #1e3a5f; color: #e0e0e0;">
                </div>
                <button type="submit" class="btn" style="background: #2979ff; color: white; padding: 12px 30px; border: none; border-radius: 5px; cursor: pointer; width: 100%;">
                    <i class="fas fa-sign-in-alt"></i> Войти
                </button>
            </form>
        </div>
    )");
}
