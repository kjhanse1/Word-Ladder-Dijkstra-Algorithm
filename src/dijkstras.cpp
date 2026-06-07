#include "dijkstras.h"

vector<int> dijkstra_shortest_path(const Graph& G, int source, vector<int>& previous) {
    vector<int> distances(G.numVertices, INF); // creates vector of length numVertices with every entry initialized to INF
    vector<bool> visited(G.numVertices, false); // creates vector of length numVertices with every entry initialized to false
    priority_queue<pair<int, int>> minHeap; // each pair element is <weight, Vertex>
    
    distances[source] = 0; // distance to the source is 0
    previous[source] = UNDEFINED; // source has no previous vertex
    minHeap.push({0, source}); // add the source to the queue to be visited first

    while (!minHeap.empty()) {
        int sourceVertex = minHeap.top().second; // extract the next vertex to visit
        minHeap.pop(); // remove the vertex from the min heap

        if (visited[sourceVertex]) {continue;} // if we have already visited this source vertex, abort

        visited[sourceVertex] = true; // set the visited flag

        for (const Edge& edge: G[sourceVertex]) { // loop through each edge connected to sourceVertex
            int destinationVertex = edge.dst; // extract the destination vertex of the current edge
            
            if (visited[destinationVertex]) {continue;} // if we have already visited this destination vertex, abort

            int newDistance = distances[sourceVertex] + edge.weight; // calculate the new distance from the source

            if (newDistance < distances[destinationVertex]) { // if the new distance is less than the previous distance
                distances[destinationVertex] = newDistance; // update the distance
                previous[destinationVertex] = sourceVertex; // update the previous vertex
                minHeap.push({-distances[destinationVertex], destinationVertex}); // add the destination vertex to be visited, using the negative of distance to sort
            }
        }
    }

    return distances;

    // Source: https://sites.google.com/view/ics-46-data-structures/homework-9
}

vector<int> extract_shortest_path(const vector<int>& /*distances*/, const vector<int>& previous, int destination) {
    vector<int> path;
    
    int currentVertex = destination;
    
    while (currentVertex >= 0 && currentVertex < previous.size() && currentVertex != UNDEFINED) { // loop through the previous vertices from destination
        path.insert(path.begin(), currentVertex); // insert the current vertex at the front
        currentVertex = previous[currentVertex];
    }

    return path;
}

void print_path(const vector<int>& v, int total) {
    for (int i = 0; i < v.size(); ++i) {cout << v[i] << " ";}
    
    cout << "\nTotal cost is " << total << endl;
}