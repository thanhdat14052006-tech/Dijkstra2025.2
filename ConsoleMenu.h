#pragma once
#ifndef CONSOLEMENU_H
#define CONSOLEMENU_H
#include "MapGraph.h"
#include "Visualizer.h"
#include <string>
using namespace std;

class ConsoleMenu {
private:
    MapGraph graph;
    string   currentFile;

    void menuMain();
    void menuFindPath();
    void menuManage();       // menu quản lý đồ thị
    void menuAddVertex();
    void menuRemoveVertex();
    void menuAddEdge();
    void menuRemoveEdge();

    string prompt(const string& msg);
    int    promptInt(const string& msg);
    void   pause();
    void   clearScreen();

public:
    ConsoleMenu();
    void run();
};

#endif