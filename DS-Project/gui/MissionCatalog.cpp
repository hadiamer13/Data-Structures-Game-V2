#include "./MissionCatalog.h"

namespace
{
    const MissionInfo kMissions[10] =
    {
        {"1.1", "Map the City", "Graph representations", "Representation", "Inspect the graph as an adjacency list, adjacency matrix, and edge list."},
        {"1.2", "Scout the Districts", "BFS and DFS", "Selection", "Explore the districts, track the frontier, and identify components or a cycle."},
        {"2.1", "Fastest Escape", "Dijkstra", "Route", "Choose the unsettled vertex with the smallest tentative distance and trace a shortest route."},
        {"2.2", "Toll Trap", "Bellman-Ford", "Route", "Relax edges by pass, account for negative weights, and detect a reachable negative cycle."},
        {"3.1", "Build the Tunnel", "Kruskal and Union-Find", "Selection", "Accept the lightest edges that join different components to build a spanning tree."},
        {"3.2", "Power the District", "Prim", "Selection", "Grow a minimum spanning tree from the start vertex using the cheapest crossing edge."},
        {"4.1", "Schedule the Heist", "Kahn topological sort", "Order", "Produce a valid ordering of the directed acyclic graph."},
        {"4.2", "Crew Assignment", "Bipartite BFS", "Assign", "Two-colour the graph or identify an edge whose endpoints conflict."},
        {"5.1", "Find the Weak Point", "Bridges and articulation points", "Selection", "Identify edges and vertices whose removal increases the number of components."},
        {"5.2", "Escape Capacity", "Edmonds-Karp", "Flow", "Trace augmenting paths and compare maximum flow with a minimum cut."}
    };
}

const MissionInfo* MissionCatalog::missionAt(int index)
{
    return index < 0 || index >= 10 ? nullptr : &kMissions[index];
}

int MissionCatalog::missionCount()
{
    return 10;
}

int MissionCatalog::actAt(int index)
{
    return index < 0 || index >= 10 ? -1 : index / 2;
}
