// #pragma once
// #include "../models/User.h"
// #include "../utils/FileHandler.h"
// #include <vector>
// #include <iostream>
// using namespace std;

// class AuthService {
// private:
//     vector<User> users;
//     string filename = "data/users.txt";

//     void loadUsers() {
//         users.clear();
//         vector<string> lines = FileHandler::readFromFile(filename);
//         for (string line : lines)
//             users.push_back(User::deserialize(line));
//     }

//     void saveUsers() {
//         vector<string> lines;
//         for (User &u : users)
//             lines.push_back(u.serialize());
//         FileHandler::saveToFile(filename, lines);
//     }

// public:
//     AuthService() { loadUsers(); }

//     void registerUser(int id, string name, string email, string password, string role="USER") {
//         for (auto &u : users) {
//             if (u.email == email) throw runtime_error("Email already registered!");
//         }
//         User newUser(id, name, email, password, role);
//         users.push_back(newUser);
//         saveUsers();
//         cout << "✅ User Registered: " << name << " (" << role << ")" << endl;
//     }

//     User loginUser(string email, string password) {
//         loadUsers();
//         for (auto &u : users) {
//             if (u.email == email && u.checkPassword(password))
//                 return u;
//         }
//         throw runtime_error("Invalid email or password!");
//     }

//     void updateUser(User &u) {
//         for (auto &usr : users) {
//             if (usr.user_id == u.user_id) {
//                 usr = u;
//                 saveUsers();
//                 return;
//             }
//         }
//     }
// };

#pragma once
#include "../models/User.h"
#include "../utils/FileHandler.h"
#include <vector>
#include <iostream>
using namespace std;

class AuthService {
private:
    vector<User> users;
    string filename = "data/users.txt";

    void loadUsers();
    void saveUsers();

public:
    AuthService();

    void registerUser(int id, string name, string email, string password, string role="USER");
    User loginUser(string email, string password);
    void updateUser(User &u);
};
