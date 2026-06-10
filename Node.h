#pragma once
#ifndef NODE_H
#define NODE_H

#include <string>
using namespace std;

class Node {
private:
    string name;
    int distance;

public:
    Node();
    Node(string name, int distance);

    string getName() const;
    int getDistance() const;

    bool operator>(const Node& other) const;
};

#endif