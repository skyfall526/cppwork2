#include "Map.h"

bool Map::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return false;
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(file, line))
        if (!line.empty()) lines.push_back(line);
    if (lines.empty()) return false;
    width = lines[0].size();
    height = lines.size();
    for (const auto& l : lines) if (l.size() != width) return false;
    loadFromData(lines);
    return true;
}

void Map::loadFromData(const std::vector<std::string>& data) {
    height = data.size();
    width = height ? data[0].size() : 0;
    grid.resize(height, std::vector<char>(width));
    for (int y = 0; y < height; ++y)
        for (int x = 0; x < width; ++x)
            grid[y][x] = data[y][x];
}

bool Map::isInside(int x, int y) const { return x >= 0 && x < width && y >= 0 && y < height; }
bool Map::isRoad(int x, int y) const {
    return isInside(x, y) && (grid[y][x] == '.' || grid[y][x] == 'C');
}
bool Map::isObstacle(int x, int y) const { return isInside(x, y) && grid[y][x] == '#'; }
bool Map::isChargingStation(int x, int y) const { return isInside(x, y) && grid[y][x] == 'C'; }
