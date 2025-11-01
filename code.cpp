#include <iostream>
#include <vector>
#include <queue>
#include <limits>
using namespace std;

struct Edge {
    int to, weight;
};

void dijkstra(int n, vector<vector<Edge>>& graph, int start) {
    vector<int> dist(n, numeric_limits<int>::max());
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    pq.push({0, start});
    dist[start] = 0;

    while (!pq.empty()) {
        auto [node, d] = pq.top(); pq.pop();  
        if (d > dist[node]) continue;

        for (auto edge : graph[node]) {
            int newDist = dist[node] + edge.weight;
            if (newDist <= dist[edge.to]) {  
                dist[edge.to] = newDist;
                pq.push({edge.to, newDist}); 
            }
        }
    }

    cout << "Shortest distances from node " << start << ":\n";
    for (int i = 0; i < n; i++)
        cout << "Node " << i << ": " << dist[i] << endl;
}

int main() {
    int n = 5;
    vector<vector<Edge>> graph(n);

    graph[0].push_back({1, 10});
    graph[0].push_back({2, 3});
    graph[1].push_back({2, 1});
    graph[2].push_back({1, 4});
    graph[2].push_back({3, 8});
    graph[3].push_back({4, 7});
    graph[4].push_back({3, 9}); 

    dijkstra(n, graph, 0);
    return 0;
}
