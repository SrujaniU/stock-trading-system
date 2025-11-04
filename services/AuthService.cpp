// #include "../models/User.cpp"
// #include "../exceptions/AuthErrors.cpp"
// #include <vector>
// #include <iostream>
// using namespace std;

// class AuthService {
// private:
//     vector<User> users;  // Store registered users

// public:
//     AuthService() {}

//     // Register new user
//     void registerUser(int id, string name, string email, string password, string role="USER") {
//         for (auto &u : users) {
//             if (u.email == email) throw DuplicateEmailError("Email already registered!");
//         }
//         User newUser(id, name, email, password, role);
//         users.push_back(newUser);
//         cout << "✅ User Registered: " << name << " (" << role << ")" << endl;
//     }

//     // Login user
//     User loginUser(string email, string password) {
//         for (auto &u : users) {
//             if (u.email == email && u.checkPassword(password))
//                 return u;
//         }
//         throw InvalidLoginError("Invalid email or password!");
//     }
// };

#include "AuthService.h"

void AuthService::loadUsers() {
    users.clear();
    vector<string> lines = FileHandler::readFromFile(filename);
    for (string line : lines) users.push_back(User::deserialize(line));
}

void AuthService::saveUsers() {
    vector<string> lines;
    for (User &u : users) lines.push_back(u.serialize());
    FileHandler::saveToFile(filename, lines);
}

AuthService::AuthService() { loadUsers(); }

void AuthService::registerUser(int id, string name, string email, string password, string role) {
    for (auto &u : users) if (u.email == email) throw runtime_error("Email already registered!");
    users.push_back(User(id, name, email, password, role));
    saveUsers();
    cout << "✅ User Registered: " << name << " (" << role << ")" << endl;
}

User AuthService::loginUser(string email, string password) {
    loadUsers();
    for (auto &u : users) if (u.email == email && u.checkPassword(password)) return u;
    throw runtime_error("Invalid email or password!");
}

void AuthService::updateUser(User &u) {
    for (auto &usr : users) if (usr.user_id == u.user_id) { usr = u; saveUsers(); return; }
}
