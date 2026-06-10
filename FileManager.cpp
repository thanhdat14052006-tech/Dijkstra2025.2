#include "FileManager.h"
#include <fstream>
#include <filesystem>
#include <iostream>
using namespace std;
namespace fs = filesystem;

bool FileManager::exists(const string& path) {
    return fs::exists(path);
}