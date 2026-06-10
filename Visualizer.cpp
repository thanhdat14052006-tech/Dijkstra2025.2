#include "Visualizer.h"
#include <bits/stdc++.h>
using namespace std;

// Màu chữ
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define DIM     "\033[2m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"
#define BRED    "\033[1;31m"
#define BGREEN  "\033[1;32m"
#define BYELLOW "\033[1;33m"
#define BBLUE   "\033[1;34m"
#define BCYAN   "\033[1;36m"
#define BWHITE  "\033[1;37m"

//  drawGraph: vẽ danh sách kề có màu
void Visualizer::drawGraph(const MapGraph& graph) {
    auto& verts = graph.getVertices();
    auto& edges = graph.getEdges();

    // Build adjList để hiển thị
    unordered_map<string, vector<pair<string, int>>> adj;
    set<pair<string, string>> seen;
    for (auto& e : edges) {
        string a = e.getFrom(), b = e.getTo();
        string ka = min(a, b), kb = max(a, b);
        if (seen.count({ ka,kb })) continue;
        seen.insert({ ka,kb });
        adj[a].push_back({ b, e.getWeight() });
        adj[b].push_back({ a, e.getWeight() });
    }

    cout << "\n" BOLD BBLUE "  ┌─────────────────────────────────────────────┐\n" RESET;
    cout << BOLD BBLUE "  │            ĐỒ THỊ BẢN ĐỒ (ASCII)            │\n" RESET;
    cout << BOLD BBLUE "  └─────────────────────────────────────────────┘\n\n" RESET;

    for (auto& v : verts) {
        // Tên đỉnh
        cout << "  " BGREEN "◉ " BWHITE << left << setw(14) << v << RESET;
        cout << DIM "──→ " RESET;

        // Các cạnh nối
        auto& neighbors = adj[v];
        // Sắp xếp theo trọng số
        vector<pair<string, int>> sorted_nb = neighbors;
        sort(sorted_nb.begin(), sorted_nb.end(),
            [](auto& a, auto& b) { return a.second < b.second; });

        for (int i = 0; i < (int)sorted_nb.size(); i++) {
            auto& [nb, w] = sorted_nb[i];
            cout << BCYAN << nb << RESET
                << " [" YELLOW << w << "m" RESET "]";
            if (i + 1 < (int)sorted_nb.size())
                cout << DIM "  ·  " RESET;
        }
        if (sorted_nb.empty()) cout << DIM "(chưa có cạnh)" RESET;
        cout << "\n";
    }
    cout << "\n";
}

//  drawPath: vẽ lộ trình dọc xuống
void Visualizer::drawPath(const MapGraph& graph, const DijkstraResult& result) {
    if (!result.found) {
        cout << "\n  " BRED "Không có đường đi!\n" RESET;
        return;
    }

    unordered_map<string, unordered_map<string, int>> wmap;
    for (auto& e : graph.getEdges())
        wmap[e.getFrom()][e.getTo()] = e.getWeight();

    auto& path = result.path;
    int n = path.size();

    cout << "\n";
    cout << BOLD BBLUE "  ╔══════════════════════════════════════════╗\n" RESET;
    cout << BOLD BBLUE "  ║         LỘ TRÌNH NGẮN NHẤT               ║\n" RESET;
    cout << BOLD BBLUE "  ╚══════════════════════════════════════════╝\n\n" RESET;

    int cumDist = 0;
    for (int i = 0; i < n; i++) {

        string nodeColor = (i == 0) ? BGREEN
            : (i == n - 1) ? BRED
            : BCYAN;

        cout << "      " << nodeColor;

        if (i == 0 || i == n - 1) {
            cout << "╔══════════════════╗\n";
            cout << "      ║  " BWHITE << left << setw(16) << path[i]
                << nodeColor << "║\n";
            cout << "      ╚══════════════════╝\n";
        }
        else {
            cout << "┌──────────────────┐\n";
            cout << "      │  " BWHITE << left << setw(16) << path[i]
                << nodeColor << "│\n";
            cout << "      └──────────────────┘\n";
        }
        cout << RESET;

        // Mũi tên + khoảng cách đến điểm tiếp theo
        if (i + 1 < n) {
            int segW = wmap.count(path[i]) && wmap[path[i]].count(path[i + 1])
                ? wmap[path[i]][path[i + 1]]
                : wmap[path[i + 1]][path[i]]; // chiều ngược
            cumDist += segW;

            cout << DIM "             │\n" RESET;
            cout << YELLOW "          " << setw(5) << segW << " m\n" RESET;
            cout << DIM "             │\n" RESET;
            cout << DIM "             ▼\n" RESET;
        }
    }

    // Tổng kết
    cout << "\n";
    cout << BOLD " ┌───────────────────────────────────────┐\n" RESET;
    cout << BOLD " │    Tổng quãng đường: " BYELLOW
        << setw(6) << result.totalDistance << " m " RESET BOLD "        │\n" RESET; 
    cout << BOLD " │    Số chặng        : " BCYAN
        << setw(6) << (n - 1) << " chặng" RESET BOLD "     │\n" RESET;
    cout << BOLD " └───────────────────────────────────────┘\n\n" RESET;
}