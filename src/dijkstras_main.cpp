#include "dijkstras.h"

int main() {
    vector<string> fileNames = {"src/small.txt", "src/medium.txt", "src/large.txt", "src/largest.txt"};

    for (const string& fileName : fileNames) {
        cout << "\nFILE: " << fileName << endl << endl;
        
        Graph G;
        file_to_graph(fileName, G);
        
        // int shortestPath = dijkstra_shortest_path(G, 
    }

    return 0;
}
