#include "Node.h"

Node::Node() {
    name = "";
    distance = 0;
}

Node::Node(string name, int distance) {
    this->name = name;
    this->distance = distance;
}

string Node::getName() const {
    return name;
}

int Node::getDistance() const {
    return distance;
}

bool Node::operator>(const Node& other) const {
    return distance > other.distance;
}