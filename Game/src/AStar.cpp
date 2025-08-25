#include "AStar.hpp"

AStar::AStar(int width, int height) {
    grid = std::make_unique<AStarGrid>(width, height);
}

AStar::~AStar() {
}

PathfindingResult AStar::findPath(Vector2i start, Vector2i target, 
                                 std::function<bool(Vector2i)> isWalkable) {
    PathfindingResult result;
    
    // Reset grid
    grid->reset();
    
    // Get start and target nodes
    AStarNode* startNode = grid->getNode(start);
    AStarNode* targetNode = grid->getNode(target);
    
    if (!startNode || !targetNode || !isWalkable(start) || !isWalkable(target)) {
        return result;
    }
    
    std::vector<AStarNode*> openSet;
    std::vector<AStarNode*> closedSet;
    
    openSet.push_back(startNode);
    startNode->inOpenSet = true;
    
    while (!openSet.empty()) {
        // Get node with lowest fCost
        AStarNode* currentNode = getLowestFCostNode(openSet);
        
        // Remove from open set and add to closed set
        removeFromVector(openSet, currentNode);
        currentNode->inOpenSet = false;
        closedSet.push_back(currentNode);
        currentNode->inClosedSet = true;
        
        // Check if we reached the target
        if (currentNode->position == target) {
            result.path = retracePath(startNode, targetNode);
            result.pathFound = true;
            return result;
        }
        
        // Check neighbors
        std::vector<Vector2i> neighbors = getNeighbors(currentNode->position);
        for (Vector2i neighborPos : neighbors) {
            AStarNode* neighbor = grid->getNode(neighborPos);
            
            if (!neighbor || !isWalkable(neighborPos) || neighbor->inClosedSet) {
                continue;
            }
            
            int newGCost = currentNode->gCost + calculateDistance(currentNode->position, neighborPos);
            
            if (newGCost < neighbor->gCost || !neighbor->inOpenSet) {
                neighbor->gCost = newGCost;
                neighbor->hCost = calculateHCost(neighborPos, target);
                neighbor->calculateFCost();
                neighbor->parent = currentNode;
                
                if (!neighbor->inOpenSet) {
                    openSet.push_back(neighbor);
                    neighbor->inOpenSet = true;
                }
            }
        }
    }
    
    return result; // No path found
}

int AStar::calculateHCost(Vector2i from, Vector2i to) {
    return std::abs(from.x - to.x) + std::abs(from.y - to.y);
}

int AStar::calculateDistance(Vector2i from, Vector2i to) {
    return std::abs(from.x - to.x) + std::abs(from.y - to.y);
}

std::vector<Vector2i> AStar::getNeighbors(Vector2i position) {
    std::vector<Vector2i> neighbors;
    
    // 4-directional movement
    Vector2i directions[] = {
        Vector2i(0, -1),  // Up
        Vector2i(1, 0),   // Right
        Vector2i(0, 1),   // Down
        Vector2i(-1, 0)   // Left
    };
    
    for (Vector2i dir : directions) {
        Vector2i neighbor = Vector2i(position.x + dir.x, position.y + dir.y);
        if (neighbor.x >= 0 && neighbor.x < grid->width && 
            neighbor.y >= 0 && neighbor.y < grid->height) {
            neighbors.push_back(neighbor);
        }
    }
    
    return neighbors;
}

std::vector<Vector2i> AStar::retracePath(AStarNode* startNode, AStarNode* endNode) {
    std::vector<Vector2i> path;
    AStarNode* currentNode = endNode;
    
    while (currentNode != startNode) {
        path.push_back(currentNode->position);
        currentNode = currentNode->parent;
    }
    
    std::reverse(path.begin(), path.end());
    return path;
}

AStarNode* AStar::getLowestFCostNode(const std::vector<AStarNode*>& nodeList) {
    AStarNode* lowestNode = nodeList[0];
    
    for (AStarNode* node : nodeList) {
        if (node->fCost < lowestNode->fCost || 
            (node->fCost == lowestNode->fCost && node->hCost < lowestNode->hCost)) {
            lowestNode = node;
        }
    }
    
    return lowestNode;
}

void AStar::removeFromVector(std::vector<AStarNode*>& vec, AStarNode* node) {
    vec.erase(std::remove(vec.begin(), vec.end(), node), vec.end());
}

bool AStar::containsNode(const std::vector<AStarNode*>& vec, AStarNode* node) {
    return std::find(vec.begin(), vec.end(), node) != vec.end();
}
