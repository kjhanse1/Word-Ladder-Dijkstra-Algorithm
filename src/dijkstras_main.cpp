#include "dijkstras.h"

int main() {
    vector<string> fileNames = {"src/small.txt", "src/medium.txt", "src/large.txt", "src/largest.txt"};

    for (const string& fileName : fileNames) {
        cout << "\nFILE: " << fileName << endl << endl;

        Graph G;
        file_to_graph(fileName, G);

        cout << "after file to graph" << endl;
        
        vector<int> previous(G.numVertices, UNDEFINED);
        vector<int> distances = dijkstra_shortest_path(G, 0, previous);

        for (int i = 0; i < G.numVertices; ++i) {
            vector<int> path = extract_shortest_path(distances, previous, i);
            
            for (int vertex: path) {cout << vertex << " ";}
            
            cout << "\nTotal cost is " << distances[i] << "\n";
        }
    }

    return 0;
}
