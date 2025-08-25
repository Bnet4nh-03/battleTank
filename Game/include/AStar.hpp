#pragma once

#include "Common.hpp"
#include <functional>

// A* Pathfinding structures
struct AStarNode {
    Vector2i position;
    int gCost;      // Distance from start
    int hCost;      // Distance to target (heuristic)
    int fCost;      // gCost + hCost
    AStarNode* parent;
    bool inOpenSet;
    bool inClosedSet;
    
    AStarNode() : position(0, 0), gCost(0), hCost(0), fCost(0), 
                  parent(nullptr), inOpenSet(false), inClosedSet(false) {}
    
    AStarNode(Vector2i pos) : position(pos), gCost(0), hCost(0), fCost(0),
                              parent(nullptr), inOpenSet(false), inClosedSet(false) {}
    
    void calculateFCost() { fCost = gCost + hCost; }
};

struct AStarGrid {
    std::vector<std::vector<AStarNode>> nodes;
    int width, height;
    
    AStarGrid(int w, int h) : width(w), height(h) {
        nodes.resize(height);
        for (int y = 0; y < height; y++) {
            nodes[y].resize(width);
            for (int x = 0; x < width; x++) {
                nodes[y][x] = AStarNode(Vector2i(x, y));
            }
        }
    }
    
    AStarNode* getNode(Vector2i pos) {
        if (pos.x >= 0 && pos.x < width && pos.y >= 0 && pos.y < height) {
            return &nodes[pos.y][pos.x];
        }
        return nullptr;
    }
    
    void reset() {
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                nodes[y][x].gCost = 0;
                nodes[y][x].hCost = 0;
                nodes[y][x].fCost = 0;
                nodes[y][x].parent = nullptr;
                nodes[y][x].inOpenSet = false;
                nodes[y][x].inClosedSet = false;
            }
        }
    }
};

struct PathfindingResult {
    std::vector<Vector2i> path;
    bool pathFound;
    
    PathfindingResult() : pathFound(false) {}
};

class AStar {
public:
    AStar(int width, int height);
    ~AStar();
    
    // Main pathfinding function
    PathfindingResult findPath(Vector2i start, Vector2i target, 
                              std::function<bool(Vector2i)> isWalkable);
    
    // Utility functions
    static int calculateHCost(Vector2i from, Vector2i to);
    static int calculateDistance(Vector2i from, Vector2i to);
    
private:
    std::unique_ptr<AStarGrid> grid;
    
    // Helper functions
    std::vector<Vector2i> getNeighbors(Vector2i position);
    std::vector<Vector2i> retracePath(AStarNode* startNode, AStarNode* endNode);
    AStarNode* getLowestFCostNode(const std::vector<AStarNode*>& nodeList);
    void removeFromVector(std::vector<AStarNode*>& vec, AStarNode* node);
    bool containsNode(const std::vector<AStarNode*>& vec, AStarNode* node);
};
