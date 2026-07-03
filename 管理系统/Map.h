#pragma once
#include <vector>
#include <string>
#include <fstream>
#include <iostream>

struct Point {
    int x, y;
    Point(int x_ = 0, int y_ = 0) : x(x_), y(y_) {}
    bool operator==(const Point& o) const { return x == o.x && y == o.y; }
};

class Map {
private:
    int width, height;
    std::vector<std::vector<char>> grid;
public:
    Map() : width(0), height(0) {}
    bool loadFromFile(const std::string& filename);
    void loadFromData(const std::vector<std::string>& data);
    bool isInside(int x, int y) const;
    bool isRoad(int x, int y) const;            // '.' 或 'C'
    bool isObstacle(int x, int y) const;        // '#'
    bool isChargingStation(int x, int y) const; // 'C'
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    const std::vector<std::vector<char>>& getGrid() const { return grid; }
};
