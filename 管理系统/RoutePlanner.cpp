#include "RoutePlanner.h"
#include <cstdlib>
#include <algorithm>

RoutePlanner::Node::Node(int x_, int y_, int g_, int h_, Node* p)
    : x(x_), y(y_), g(g_), h(h_), parent(p) {}

bool RoutePlanner::NodeComparator::operator()(const Node* a, const Node* b) const {
    return a->f() > b->f();
}

int RoutePlanner::heuristic(int x1, int y1, int x2, int y2) {
    return std::abs(x1 - x2) + std::abs(y1 - y2);
}

std::vector<Point> RoutePlanner::getNeighbors(const Map& map, int x, int y) {
    std::vector<Point> nb;
    const int dx[] = {0, 1, 0, -1};
    const int dy[] = {-1, 0, 1, 0};
    for (int i = 0; i < 4; ++i) {
        int nx = x + dx[i], ny = y + dy[i];
        if (map.isRoad(nx, ny))
            nb.emplace_back(nx, ny);
    }
    return nb;
}

std::queue<Point> RoutePlanner::findPath(const Map& map, int sx, int sy, int ex, int ey) {
    std::vector<std::unique_ptr<Node>> pool;
    std::unordered_map<int, Node*> lookup;
    auto key = [](int x, int y) { return y * 10000 + x; };
    auto makeNode = [&](int x, int y, int g, int h, Node* parent) {
        auto node = std::make_unique<Node>(x, y, g, h, parent);
        Node* ptr = node.get();
        pool.push_back(std::move(node));
        return ptr;
    };

    std::priority_queue<Node*, std::vector<Node*>, NodeComparator> open;
    Node* start = makeNode(sx, sy, 0, heuristic(sx, sy, ex, ey), nullptr);
    open.push(start);
    lookup[key(sx, sy)] = start;

    while (!open.empty()) {
        Node* cur = open.top(); open.pop();
        if (cur->x == ex && cur->y == ey) {
            std::vector<Point> rev;
            for (Node* n = cur; n; n = n->parent)
                rev.emplace_back(n->x, n->y);
            std::reverse(rev.begin(), rev.end());
            std::queue<Point> path;
            for (size_t i = 1; i < rev.size(); ++i) path.push(rev[i]);
            return path;
        }
        for (auto& p : getNeighbors(map, cur->x, cur->y)) {
            int ng = cur->g + 1;
            int k = key(p.x, p.y);
            auto it = lookup.find(k);
            if (it != lookup.end()) {
                if (ng < it->second->g) {
                    it->second->g = ng;
                    it->second->parent = cur;
                }
            } else {
                Node* newNode = makeNode(p.x, p.y, ng, heuristic(p.x, p.y, ex, ey), cur);
                open.push(newNode);
                lookup[k] = newNode;
            }
        }
    }
    return {};
}
