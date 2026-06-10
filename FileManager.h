#pragma once
#ifndef FILEMANAGER_H
#define FILEMANAGER_H
#include <string>
using namespace std;

class FileManager {
public:
    static bool exists(const string& path);
};

#endif