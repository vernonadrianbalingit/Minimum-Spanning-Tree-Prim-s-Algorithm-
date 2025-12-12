#include "graph.h"
#include <fstream>
#include <iostream>

// Load the graph from a file
bool Graph::loadGraphFromFile(const std::string& filename) {
  std::ifstream infile(filename);
  if (!infile.is_open()) {
    return false;
  }
  
  int numEdges;
  infile >> numNodes >> numEdges;
  if (infile.fail()) {
    return false;
  }
  
  
  // Implement the adjacency matrix setup
  
  
  // Comment this line before submission
  // std::cout << "TODO: Implement adjacency matrix initialization here.\n";
  
  // we will initialize adjacency matrix here
  adjMatrix.resize(numNodes, std::vector<int>(numNodes, INF));
  
  // Set the diagonal to 0
  for (int i = 0; i < numNodes; i++) {
    adjMatrix[i][i] = 0;
  }
  
  // Read edges and populate adjacency matrix
  for (int i = 0; i < numEdges; i++) {
    int u, v, w;
    infile >> u >> v >> w;
    if (infile.fail() || u < 1 || v < 1 || u > numNodes || v > numNodes) {
      return false;
    }
    // Adjust for 0-based indexing
    u -= 1;
    v -= 1;
    adjMatrix[u][v] = w;
    adjMatrix[v][u] = w; // Undirected graph
  }
  
  infile.close();
  return true;
}

// Prim's algorithm to find the MST
int Graph::primMST(std::vector<int>& mstStart, std::vector<int>& mstEnd) {
  // Placeholder for visited nodes and minimum weight initialization
  // std::cout << "TODO: Implement Prim's algorithm here.\n";
  
  // Steps:
  // 1. Initialize visited array and minWeight array
  // 2. Start from node 1
  // 3. Use a loop to find the minimum weight edge at each step
  // 4. Update MST edges (mstStart and mstEnd vectors)
  // 5. Return the total cost of the MST
  
  // Placeholder output
  //mstStart.push_back(1);
  //mstEnd.push_back(2);
  //std::cout << "TODO: Replace placeholder MST output with the actual MST.\n";
  
  if (numNodes == 0) {
    return 0; // No nodes, no MST
  }
  
  std::vector<bool> visited(numNodes, false);
  std::vector<int> mEdge(numNodes, INF);
  std::vector<int> parent(numNodes, -1);
  
  // Start from the first node known as village 1
  mEdge[0] = 0;
  
  // Min-heap that will choose the edges that have the min wight
  std::priority_queue<std::pair<int,int>, std::vector<std::pair<int,int>>, std::greater<>> pq;
  pq.push({0, 0});
  
  int totalCost = 0;
  int visitedCount = 0;
  
  while (!pq.empty()) {
    auto [weight, u] = pq.top();
    pq.pop();
    
    if (visited[u]) continue;
    
    visited[u] = true;
    visitedCount++;
    
    //If the parent with the array [u] != -1 thenn we have a good mst edge
    if (parent[u] != -1) {
      mstStart.push_back(parent[u] + 1); // go back to the -1 index wayd
      mstEnd.push_back(u + 1);
      totalCost += weight;
    }
    
    // Update neighbors
    for (int v = 0; v < numNodes; v++) {
      int edgeWeight = adjMatrix[u][v];
      if (edgeWeight != INF && !visited[v] && edgeWeight < mEdge[v]) {
        mEdge[v] = edgeWeight;
        parent[v] = u;
        pq.push({edgeWeight, v});
      }
    }
  }
  
  // If visitedCount != numNodes then we mayu ahve a disconnected graph
  if (visitedCount != numNodes) {
   // std::cout << "Warning: The graph is disconnected. MST does not include all nodes.\n";
  } else {
   // std::cout << "Minimum Spanning Tree:\n";
    for (size_t i = 0; i < mstStart.size(); i++) {
     // std::cout << "Connecting village " << mstStart[i] << " to village " << mstEnd[i] << "\n";
    }
   // std::cout << "Total Cost: " << totalCost << "\n";
  }
  
  
  return totalCost;
  //return 0; // TODO: Return the actual total cost of the MST
}
