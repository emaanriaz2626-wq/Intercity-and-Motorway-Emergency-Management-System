#include "Login.h"
#include "Utils.h"
#include <iostream>
#include <fstream>
using namespace std;

LoginSystem::LoginSystem(const string& path) {
    filePath = path;
    count = 0;
}

void LoginSystem::load() {
    count = 0;
    ifstream in(filePath.c_str());
    string line, parts[3];
    while (in && getline(in, line) && count < MAX_USERS) {
        if (line.empty() || line[0] == '#') continue;
        if (splitLine(line, parts, 3) != 3) continue;
        users[count].username = parts[0];
        users[count].password = parts[1];
        users[count].role = parts[2];
        count++;
    }
    if (count == 0) {
        addUser("admin", "admin123", "admin");
        addUser("operator", "op123", "operator");
        save();
    }
}

bool LoginSystem::save() const {
    ofstream out(filePath.c_str());
    if (!out) return false;
    for (int i = 0; i < count; i++)
        out << users[i].username << "|" << users[i].password << "|"
            << users[i].role << "\n";
    return true;
}

int LoginSystem::findUser(const string& username) const {
    for (int i = 0; i < count; i++)
        if (users[i].username == username) return i;
    return -1;
}

bool LoginSystem::login(string& username, string& role) {
    for (int attempt = 1; attempt <= 3; attempt++) {
        cout << "\n----- LOGIN (attempt " << attempt << " of 3) -----" << endl;
        string u = readText("Username: ");
        string p = readText("Password: ");
        int index = findUser(u);
        if (index != -1 && users[index].password == p) {
            username = users[index].username;
            role = users[index].role;
            cout << "Welcome, " << username << " (" << role << ")!" << endl;
            return true;
        }
        cout << "Wrong username or password." << endl;
    }
    cout << "Too many failed attempts. Access denied." << endl;
    return false;
}

bool LoginSystem::addUser(const string& username, const string& password,
                          const string& role) {
    if (count == MAX_USERS || findUser(username) != -1) return false;
    users[count].username = username;
    users[count].password = password;
    users[count].role = role;
    count++;
    return true;
}
