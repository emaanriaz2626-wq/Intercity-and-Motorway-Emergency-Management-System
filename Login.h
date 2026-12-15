#ifndef LOGIN_H
#define LOGIN_H

#include <string>

const int MAX_USERS = 20;

struct User {
    std::string username;
    std::string password;
    std::string role;
};

class LoginSystem {
private:
    User users[MAX_USERS];
    int count;
    std::string filePath;

    int findUser(const std::string& username) const;   // linear search

public:
    LoginSystem(const std::string& path);
    void load();
    bool save() const;
    // Gives 3 attempts. On success fills username and role.
    bool login(std::string& username, std::string& role);
    bool addUser(const std::string& username, const std::string& password,
                 const std::string& role);
};

#endif
