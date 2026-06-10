#include "MapGraph.h"
#include "Node.h"
#include <bits/stdc++.h>
using namespace std;

// Constructors
MapGraph::MapGraph() : autoSaveEnabled(false) {}

MapGraph::MapGraph(const string& filePath, bool autoSave)
    : dataFilePath(filePath), autoSaveEnabled(autoSave) {
    loadFromFile(filePath);
}

// Quản lý đồ thị
void MapGraph::addVertex(const string& name) {
    if (!hasVertex(name)) {
        vertices.push_back(name);
        adjList[name];
    }
}

void MapGraph::addEdge(const string& from, const string& to, int weight, bool bidirectional) {
    addVertex(from);
    addVertex(to);

    adjList[from].push_back({ to, weight });
    edges.push_back(Edge(from, to, weight));

    if (bidirectional) {
        adjList[to].push_back({ from, weight });
        edges.push_back(Edge(to, from, weight));
    }

    if (autoSaveEnabled && !dataFilePath.empty())
        saveToFile();
}

bool MapGraph::removeVertex(const string& name) {
    if (!hasVertex(name)) return false;

    // Xóa khỏi adjList của các đỉnh khác
    for (auto& [v, nbList] : adjList) {
        nbList.erase(remove_if(nbList.begin(), nbList.end(),
            [&](const pair<string, int>& p) { return p.first == name; }),
            nbList.end());
    }
    // Xóa adjList của đỉnh này
    adjList.erase(name);

    // Xóa khỏi vertices
    vertices.erase(remove(vertices.begin(), vertices.end(), name), vertices.end());

    // Xóa tất cả cạnh liên quan
    edges.erase(remove_if(edges.begin(), edges.end(),
        [&](const Edge& e) { return e.getFrom() == name || e.getTo() == name; }),
        edges.end());

    if (autoSaveEnabled && !dataFilePath.empty()) saveToFile();
    return true;
}

bool MapGraph::removeEdge(const string& from, const string& to) {
    if (!hasVertex(from) || !hasVertex(to)) return false;

    // Xóa trong adjList cả 2 chiều
    auto& nb1 = adjList[from];
    nb1.erase(remove_if(nb1.begin(), nb1.end(),
        [&](const pair<string, int>& p) { return p.first == to; }), nb1.end());

    auto& nb2 = adjList[to];
    nb2.erase(remove_if(nb2.begin(), nb2.end(),
        [&](const pair<string, int>& p) { return p.first == from; }), nb2.end());

    // Xóa trong edges cả 2 chiều
    edges.erase(remove_if(edges.begin(), edges.end(),
        [&](const Edge& e) {
            return (e.getFrom() == from && e.getTo() == to) ||
                (e.getFrom() == to && e.getTo() == from);
        }), edges.end());

    if (autoSaveEnabled && !dataFilePath.empty()) saveToFile();
    return true;
}

bool MapGraph::hasEdge(const string& from, const string& to) const {
    if (!hasVertex(from)) return false;
    for (auto& [nb, w] : adjList.at(from))
        if (nb == to) return true;
    return false;
}

bool MapGraph::hasVertex(const string& name) const {
    return adjList.count(name) > 0;
}

const vector<string>& MapGraph::getVertices() const { return vertices; }
const vector<Edge>& MapGraph::getEdges()    const { return edges; }

// Dijkstra
DijkstraResult MapGraph::dijkstra(const string& start, const string& end) const {
    DijkstraResult result;
    result.found = false;
    result.totalDistance = 0;

    if (!hasVertex(start) || !hasVertex(end)) return result;

    // dist[v] = khoảng cách ngắn nhất từ start đến v
    unordered_map<string, int>    dist;
    unordered_map<string, string> prev;

    for (auto& v : vertices) dist[v] = INT_MAX;
    dist[start] = 0;

    priority_queue<Node, vector<Node>, greater<Node>> pq;
    pq.push(Node(start, 0));

    while (!pq.empty()) {
        Node cur = pq.top(); pq.pop();
        string u = cur.getName();
        int    d = cur.getDistance();

        if (d > dist[u]) continue;
        if (u == end)    break;

        for (auto& [v, w] : adjList.at(u)) {
            int newDist = dist[u] + w;
            if (newDist < dist[v]) {
                dist[v] = newDist;
                prev[v] = u;
                pq.push(Node(v, newDist));
            }
        }
    }

    if (dist[end] == INT_MAX) return result;

    // Trace lại lộ trình
    result.found = true;
    result.totalDistance = dist[end];
    for (string cur = end; cur != start; cur = prev[cur])
        result.path.push_back(cur);
    result.path.push_back(start);
    reverse(result.path.begin(), result.path.end());

    return result;
}

// File I/O 
bool MapGraph::loadFromFile(const string& filePath) {
    ifstream file(filePath);
    if (!file.is_open()) return false;

    // Reset đồ thị cũ
    vertices.clear();
    edges.clear();
    adjList.clear();

    string line, section;
    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        if (line == "VERTICES") { section = "V"; continue; }
        if (line == "EDGES") { section = "E"; continue; }

        if (section == "V") {
            addVertex(line);
        }
        else if (section == "E") {
            istringstream ss(line);
            string from, to;
            int w;
            ss >> from >> to >> w;
            addEdge(from, to, w, true);
        }
    }

    dataFilePath = filePath;
    return true;
}

void MapGraph::saveToFile() const {
    if (dataFilePath.empty()) return;
    ofstream file(dataFilePath);
    if (!file.is_open()) return;

    file << "# Dijkstra Map Data\n";
    file << "VERTICES\n";
    for (auto& v : vertices) file << v << "\n";

    file << "EDGES\n";
    set<pair<string, string>> saved;
    for (auto& e : edges) {
        string a = e.getFrom(), b = e.getTo();
        if (saved.count({ a,b }) || saved.count({ b,a })) continue;
        file << a << " " << b << " " << e.getWeight() << "\n";
        saved.insert({ a, b });
    }
}

string MapGraph::getDataFilePath() const { return dataFilePath; }

bool MapGraph::saveAs(const string& filePath) {
    dataFilePath = filePath;
    saveToFile();
    return true;
}

void MapGraph::setAutoSave(bool enable) { autoSaveEnabled = enable; }