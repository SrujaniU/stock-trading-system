#include <exception>
#include <string>
using namespace std;

// Duplicate email
class DuplicateEmailError : public exception {
    string msg;
public:
    DuplicateEmailError(string m) : msg(m) {}
    const char* what() const noexcept override { return msg.c_str(); }
};

// Invalid login
class InvalidLoginError : public exception {
    string msg;
public:
    InvalidLoginError(string m) : msg(m) {}
    const char* what() const noexcept override { return msg.c_str(); }
};
