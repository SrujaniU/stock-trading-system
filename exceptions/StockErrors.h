#include <exception>
#include <string>
using namespace std;

// Stock not found
class StockNotFoundError : public exception {
    string msg;
public:
    StockNotFoundError(string m) : msg(m) {}
    const char* what() const noexcept override { return msg.c_str(); }
};

// Invalid stock value (price <0 or quantity <0)
class InvalidStockValueError : public exception {
    string msg;
public:
    InvalidStockValueError(string m) : msg(m) {}
    const char* what() const noexcept override { return msg.c_str(); }
};
