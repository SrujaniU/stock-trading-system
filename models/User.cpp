// #include <string>
// using namespace std;

// class User {
// private:
//     string password;  // Encapsulated

// public:
//     int user_id;
//     string name;
//     string email;
//     string role;
//     double balance;

//     // Constructor
//     User(int uid, string n, string e, string p, string r = "USER", double b = 10000)
//         : user_id(uid), name(n), email(e), password(p), role(r), balance(b) {}

//     // Check password
//     bool checkPassword(string p) {
//         return password == p;
//     }

//     // Getter methods
//     string getName() { return name; }
//     string getRole() { return role; }
// };

#include "User.h"
#include <sstream>

// Default constructor
User::User() {
    user_id = 0;
    name = "";
    email = "";
    password = "";
    role = "USER";
    balance = 10000;
}

// Parameterized constructor
User::User(int id, string n, string e, string p, string r, double b) {
    user_id = id;
    name = n;
    email = e;
    password = p;
    role = r;
    balance = b;
}

// Check if password matches
bool User::checkPassword(string p) {
    return password == p;
}

// Serialize user data to a single line for file storage
string User::serialize() {
    stringstream ss;
    ss << user_id << "," << name << "," << email << "," << password << "," << role << "," << balance;
    return ss.str();
}

// Deserialize a line from file into a User object
User User::deserialize(string line) {
    stringstream ss(line);
    string token;
    int id;
    string n, e, p, r;
    double b;

    getline(ss, token, ','); id = stoi(token);
    getline(ss, n, ',');
    getline(ss, e, ',');
    getline(ss, p, ',');
    getline(ss, r, ',');
    getline(ss, token, ','); b = stod(token);

    return User(id, n, e, p, r, b);
}
