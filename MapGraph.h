#pragma once
#ifndef MAPGRAPH_H
#define MAPGRAPH_H

#include <bits/stdc++.h>

#include "Edge.h"
#include "Node.h"

using namespace std;

struct DijkstraResult {
    bool found;
    int totalDistance;
    vector<string> path;
};

class MapGraph {
private:
    // Danh sách kề: vertex -> list of (neighbor, weight)
    unordered_map<string, vector<pair<string, int>>> adjList;
    vector<string> vertices;
    vector<Edge> edges;
    // File I/O 
    string dataFilePath;
    bool   autoSaveEnabled;

    void saveToFile() const;
public:
    MapGraph();
    explicit MapGraph(const string& filePath, bool autoSave = true);

    // Quản lý đồ thị
    void addVertex(const string& name);
    bool removeVertex(const string& name);
    void addEdge(const string& from, const string& to, int weight, bool bidirectional = true);
    bool removeEdge(const string& from, const string& to);
    bool hasVertex(const string& name) const;
    bool hasEdge(const string& from, const string& to) const;

    const vector<string>& getVertices() const;
    const vector<Edge>& getEdges()    const;

    // Thuật toán Dijkstra
    DijkstraResult dijkstra(const string& start, const string& end) const;

    // File I/O (public) 
    bool loadFromFile(const string& filePath);
    bool saveAs(const string& filePath);
    void setAutoSave(bool enable);
    string getDataFilePath() const;
};

#endif