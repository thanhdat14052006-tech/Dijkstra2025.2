#include "Edge.h"

Edge::Edge() {
    from = "";
    to = "";
    weight = 0;
}

Edge::Edge(string from, string to, int weight) {
    this->from = from;
    this->to = to;
    this->weight = weight;
}

string Edge::getFrom() const {
    return from;
}
string Edge::getTo() const {
    return to;
}
int Edge::getWeight() const {
    return weight;
}