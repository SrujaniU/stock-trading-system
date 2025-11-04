// #pragma once
// #include <string>
// using namespace std;

// class User {
// public:
//     int user_id;
//     string name;
//     string email;
//     string password;
//     string role;
//     double balance;

//     User() {}
//     User(int id, string n, string e, string p, string r, double b=10000)
//         : user_id(id), name(n), email(e), password(p), role(r), balance(b) {}

//     bool checkPassword(string p) {
//         return password == p;
//     }

//     string serialize() {
//         return to_string(user_id) + "|" + name + "|" + email + "|" + password + "|" + role + "|" + to_string(balance);
//     }

//     static User deserialize(string line) {
//         User u;
//         size_t pos = 0;
//         string token;
//         int field = 0;

//         while ((pos = line.find("|")) != string::npos) {
//             token = line.substr(0, pos);
//             if (field == 0) u.user_id = stoi(token);
//             else if (field == 1) u.name = token;
//             else if (field == 2) u.email = token;
//             else if (field == 3) u.password = token;
//             else if (field == 4) u.role = token;

//             line.erase(0, pos + 1);
//             field++;
//         }
//         u.balance = stod(line);
//         return u;
//     }
// };

#pragma once
#include <string>
using namespace std;

class User {
public:
    int user_id;
    string name;
    string email;
    string password;
    string role;
    double balance;

    // Constructors
    User();
    User(int id, string n, string e, string p, string r, double b=10000);

    // Methods
    bool checkPassword(string p);
    string serialize();
    static User deserialize(string line);

    // Accessor methods for safe read access
    string getName() { return name; }
    string getRole() { return role; }
    double getBalance() { return balance; }
    void setBalance(double b) { balance = b; }
};
