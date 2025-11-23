#include <iostream>
#include <vector>
#include <chrono>
#include <functional>

enum NodeState {
    Start = 'S',
    End = 'E',
    ClosedList = 'C',
    OpenedList = 'O',
    Path = 'P',
    Wall = '/',
    Neutral = '0'
};

struct Node {
    int X;
    int Y;
    int GWeight;
    NodeState State;

    Node() : Node(0, 0, -1, NodeState::Neutral) { }

    Node(int x, int y, int weight, NodeState _state) : X(x), Y(y), GWeight(weight), State(_state) { }

    bool operator==(Node &other) {
        return X == other.X && Y == other.Y;
    }
};

int Distance(int x1, int x2, int y1, int y2) {
    return sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}

void RemoveNodeFromVector(std::vector<Node*>& v, Node& nodeToRemove) {
    for (auto it = v.begin(); it != v.end();) {
        if (**it == nodeToRemove) {
            it = v.erase(it);
        }
        else {
            it++;
        }
    }
}

bool NodeVectorContains(std::vector<Node*>& v, Node& nodeToSearch) {
    for (auto it = v.begin(); it != v.end(); it++) {
        if (**it == nodeToSearch) {
            return true;
        }
    }
    return false;
}

void Render(std::vector<Node>& Grid, int SizeX, int SizeY) {
    system("cls");
    for (int X = 0; X < SizeX; X++) {
        for (int Y = 0; Y < SizeY; Y++) {
            const int Index = X * SizeY + Y;
            std::cout << (char)Grid[Index].State;
        }
        std::cout << "\n";
    }
}

void AStar(std::vector<Node>& graph, int sizeX, int sizeY, Node start, Node end) {
    std::vector<Node*> closedList;
    std::vector<Node*> openedList;
    bool targetIsFound = false;
    Node* startPtr = &start;
    openedList.push_back(startPtr);
    start.GWeight = 0;

    while (openedList.size() != 0 && !targetIsFound) {
        //On sort l'élément le moins coûteux de l’openedList.
        Node* leastCostNode = nullptr;
        int leastCostNodeWeight = INT_MAX;
        for (int i = 0; i < openedList.size(); i++) {
            int coordWeight = openedList[i]->GWeight + Distance(openedList[i]->X, end.X, openedList[i]->Y, end.Y);
            if (coordWeight < leastCostNodeWeight) {
                leastCostNode = openedList[i];
                leastCostNodeWeight = coordWeight;
            }
        }

        //Cette condition ne sera jamais vrai mais visualstudio me boude
        if (leastCostNode == nullptr) {
            return;
        }

        RemoveNodeFromVector(openedList, *leastCostNode);

        //On récupère les voisins de l'élément le moins coûteux.
        std::vector<Node*> neighbours;
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if (i == 0 && j == 0) {
                    continue;
                }
                int neighbourIndex = (leastCostNode->X + i) * sizeY + (leastCostNode->Y + j);
                if (neighbourIndex < graph.size() && neighbourIndex >= 0 && !NodeVectorContains(closedList, graph[neighbourIndex])) {
                    neighbours.push_back(&graph[neighbourIndex]);
                }
            }
        }

        //On ajoute les voisins à l’openedList.
        for (Node* neighbour : neighbours) {
            if (neighbour->State == NodeState::Wall) {
                continue;
            }
            if (*neighbour == end) {
                targetIsFound = true;
            }
            neighbour->GWeight = leastCostNode->GWeight + Distance(leastCostNode->X, neighbour->X, leastCostNode->Y, neighbour->Y);
            if (!NodeVectorContains(openedList, *neighbour)) {
                openedList.push_back(neighbour);
            }
        }
        closedList.push_back(leastCostNode);
    }
    
    for (Node* node : openedList) {
        if (*node == start || *node == end) {
            continue;
        }
        node->State = NodeState::OpenedList;
    }
    for (Node* node : closedList) {
        if (*node == start || *node == end) {
            continue;
        }
        node->State = NodeState::ClosedList;
    }

    //Création du chemin retour
    std::vector<Node*> path;

    if (targetIsFound)
    {
        bool pathFound = false;
        path.push_back(&end);
        while (!pathFound)
        {
            Node* currentNode = path.back();

            Node* nextNode;
            float minCost = -1;

            for (int x = -1; x <= 1; x++)
            {
                for (int y = -1; y <= 1; y++)
                {
                    if (x == 0 && y == 0) continue;

                    int neighbourIndex = (currentNode->X + x) * sizeY + (currentNode->Y + y);

                    //Vérification que l'index est dans la grille.
                    if (neighbourIndex < sizeX * sizeY && neighbourIndex >= 0)
                    {
                        Node* neighbourNode = &graph[neighbourIndex];

                        if (std::find(closedList.begin(), closedList.end(), neighbourNode) == closedList.end()) continue; // Ignorer si neighbour n'est pas dans la closedList

                        if (neighbourNode->State == NodeState::Wall || std::find(path.begin(), path.end(), neighbourNode) != path.end())
                        {
                            continue;
                        }

                        if (minCost < 0 || (Distance(neighbourNode->X, end.X, neighbourNode->Y, end.Y) + neighbourNode->GWeight) < minCost)
                        {
                            nextNode = neighbourNode;
                            minCost = Distance(neighbourNode->X, end.X, neighbourNode->Y, end.Y) + neighbourNode->GWeight;
                        }
                    }
                }
            }

            if (minCost == -1)//Ne devrait être vrai dans aucun cas.
            {
                break;
            }

            path.push_back(nextNode);
            nextNode->State = NodeState::Path;
            if (*nextNode == start)
            {
                pathFound = true;
            }
        }
    }

    Render(graph, sizeX, sizeY);
}

std::vector<Node> InitGrid(int sizeX, int sizeY, int startX, int startY, int endX, int endY, std::vector<int> wallsX, std::vector<int> wallsY) {
    Node templateNode;
    std::vector<Node> result = std::vector<Node>(sizeX * sizeY, templateNode);

    for (int y = 0; y < sizeY; y++) {
        for (int x = 0; x < sizeX; x++) {
            result[x * sizeY + y].X = x;
            result[x * sizeY + y].Y = y;
        }
    }

    //Initialisation des murs
    for (int i = 0; i < wallsX.size(); i++) {
        if (wallsX[i] <= sizeX && wallsY[i] <= sizeY && wallsX[i] >= 0 && wallsY[i] >= 0) {
            result[wallsX[i] * sizeY + wallsY[i]].State = NodeState::Wall;
        }
    }

    //Initialisation du point de départ
    result[startX * sizeY + startY].State = NodeState::Start;

    //Initialisation du point d'arrivée
    result[endX * sizeY + endY].State = NodeState::End;

    return result;
}

int main()
{
    int sizeX;
    int sizeY;
    std::cout << "SizeX =" << std::endl;
    std::cin >> sizeX;
    std::cout << "SizeY =" << std::endl;
    std::cin >> sizeY;

    int startX;
    int startY;
    int endX;
    int endY;
    std::cout << "Start coordinates (Y then X) :" << std::endl;
    std::cin >> startX >> startY;
    std::cout << "End coordinates (Y then X) :" << std::endl;
    std::cin >> endX >> endY;

    if (startX == endX && startY == endY) {
        std::cout << "Error : Start coordinates cannot be the same as End coordinates.";
        return 0;
    }

    bool wallsInGrid;
    std::vector<int> wallsX;
    std::vector<int> wallsY;
    std::cout << "Do you want walls in your map? (if yes type '1' else type '0')" << std::endl;
    std::cin >> wallsInGrid;
    if (wallsInGrid) {
        while (wallsInGrid) {
            int tempX;
            int tempY;
            std::cout << "Wall coordinates (Y then X) :" << std::endl;
            std::cin >> tempX >> tempY;

            wallsX.push_back(tempX);
            wallsY.push_back(tempY);

            std::cout << "Do you want to add more walls? (if yes type '1' else type '0')" << std::endl;
            std::cin >> wallsInGrid;
        }
    }

    std::vector<Node> grid = InitGrid(sizeX, sizeY, startX, startY, endX, endY, wallsX, wallsY);

    AStar(grid, sizeX, sizeY, grid[startX * sizeY + startY], grid[endX * sizeY + endY]);
}
