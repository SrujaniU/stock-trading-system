#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

class FileHandler {
public:
    static void saveToFile(const string &filename, const vector<string> &lines);
    static vector<string> readFromFile(const string &filename);
};
