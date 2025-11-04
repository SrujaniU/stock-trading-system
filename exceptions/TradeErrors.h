#pragma once
#include <exception>
#include <string>
using namespace std;

class InsufficientBalanceError : public exception {
    string message;
public:
    InsufficientBalanceError(string msg) : message(msg) {}
    const char* what() const noexcept override { return message.c_str(); }
};

class InsufficientStockError : public exception {
    string message;
public:
    InsufficientStockError(string msg) : message(msg) {}
    const char* what() const noexcept override { return message.c_str(); }
};

class NotOwnedStockError : public exception {
    string message;
public:
    NotOwnedStockError(string msg) : message(msg) {}
    const char* what() const noexcept override { return message.c_str(); }
};
