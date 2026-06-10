#pragma once
#ifndef EDGE_H
#define EDGE_H

#include <string>
using namespace std;

class Edge {
private:
    string from;
    string to;
    int weight;

public:
    Edge();
    Edge(string from, string to, int weight);

    string getFrom() const;
    string getTo() const;
    int getWeight() const;
};

#endif