#pragma once
#ifndef VISUALIZER_H
#define VISUALIZER_H
#include "MapGraph.h"

class Visualizer {
public:
    static void drawGraph(const MapGraph& graph);
    static void drawPath(const MapGraph& graph, const DijkstraResult& result);
};

#endif