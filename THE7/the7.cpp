#include "the7.h"


int findMaxDistanceFromNode(const std::vector<std::vector<std::pair<int, int>>>& network) {
    int N = network.size();
    int MaxDist = INT_MAX / 2;

    int max_distance = 0;

    for (int i = 0; i < N; ++i) {
        std::vector<int> dist(N, MaxDist + 1);
        dist[i] = 0;

        std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> pq;
        pq.push({0, i});

        while (!pq.empty()) {
            int u = pq.top().second;
            int current_dist = pq.top().first;
            pq.pop();

            for (const auto& neighbor : network[u]) {
                int v = neighbor.first;
                int weight = neighbor.second;

                
                int updated_dist = current_dist + weight;
                if (dist[v] > updated_dist) {
                    dist[v] = updated_dist;
                    pq.push({dist[v], v});
                   
                    max_distance = std::max(max_distance, dist[v]);
                }
            }
        }
    }

    return max_distance;
}

void get_infection_scores(const std::vector<std::vector<std::pair<int, int>>>& network,
                          std::vector<float>& infection_scores) {
    int N = network.size();
    int MaxDist = INT_MAX / 2;

    infection_scores.resize(N, 0.0);

   
    int max_distance = findMaxDistanceFromNode(network);

    for (int i = 0; i < N; ++i) {
        std::vector<int> dist(N, MaxDist + 1);

        std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> pq;
        pq.push({0, i});

        while (!pq.empty()) {
            int u = pq.top().second;
            int current_dist = pq.top().first;
            pq.pop();

            for (const auto& neighbor : network[u]) {
                int v = neighbor.first;
                int weight = neighbor.second;

         
                int updated_dist = current_dist + weight;
                if (dist[v] > updated_dist) {
                    dist[v] = updated_dist;
                    pq.push({dist[v], v});
                }
            }
        }

      
        float ais = 0.0;
        int connected_nodes = 0;

        for (int k = 0; k < N; ++k) {
            if (i != k) {
                ais += (dist[k] == MaxDist + 1) ? max_distance + 1 : dist[k];
                connected_nodes++;
            }
        }

        if (connected_nodes > 0) {
            ais /= connected_nodes;
          
            infection_scores[i] = 1 / ais;
        }
    }
}
