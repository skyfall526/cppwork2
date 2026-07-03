#pragma once
#include "Map.h"
#include <queue>
#include <memory>
#include <unordered_map>

class RoutePlanner {
public:
    // 标准A*寻路（只走道路，用于卡车）
    static std::queue<Point> findPath(const Map& map, int sx, int sy, int ex, int ey);

private:
    struct Node;
    struct NodeComparator { bool operator()(const Node* a, const Node* b) const; };
    struct Node {
        int x, y, g, h;
        Node* parent;
        Node(int x_, int y_, int g_, int h_, Node* p = nullptr);
        int f() const { return g + h; }
    };
    static int heuristic(int x1, int y1, int x2, int y2);
    static std::vector<Point> getNeighbors(const Map& map, int x, int y);
};
