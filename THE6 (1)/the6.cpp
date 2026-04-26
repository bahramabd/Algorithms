#include "the6.h"



int find_structure(std::vector< std::vector<std::pair<int,int> > >& bond_energies, std::vector< std::vector<std::pair<int,int> > >& lowest_energy_structure) {
    int n = bond_energies.size();
    int lowest_total_energy = 0;

    std::priority_queue<std::pair<int, std::pair<int, int>>, std::vector<std::pair<int, std::pair<int, int>>>, std::greater<>> esas;

    std::vector<bool> v(n, false);

    esas.push({0, {0, 0}});

    while (!esas.empty()) {
        auto top = esas.top();
        esas.pop();

        int energy = top.first;
        int fv = top.second.first;
        int tv = top.second.second;
        if (!v[tv]) {
            v[tv] = true;

            lowest_total_energy += energy;

            lowest_energy_structure[fv].push_back({tv, energy});
            lowest_energy_structure[tv].push_back({fv, energy});

            for (const auto &neighbor : bond_energies[tv]) {
                esas.push({neighbor.second, {tv, neighbor.first}});
            }
        }
    }
    for (auto &edges : lowest_energy_structure) {
    edges.erase(std::remove_if(edges.begin(), edges.end(), [](const std::pair<int, int> &edge) {
        return edge.first == 0 && edge.second == 0;
    }), edges.end());
}

    return lowest_total_energy;
}

void dfs(int vertex, std::vector<std::vector<std::pair<int, int>>> &molecule_structure, std::vector<bool> &v, std::vector<int> &cc, std::vector<int> &lc) {
    v[vertex] = true;

    for (const auto &neighbor : molecule_structure[vertex]) {
        int next_vertex = neighbor.first;

        if (!v[next_vertex]) {
            cc.push_back(next_vertex);
            dfs(next_vertex, molecule_structure, v, cc, lc);
            cc.pop_back();
        }
    }

    if (cc.size() > lc.size()) {
        lc = cc;
    }

    v[vertex] = false;  
}

int find_longest_chain(std::vector< std::vector<std::pair<int,int> > >& molecule_structure, std::vector<int>& chain){
    int lc_size = 0;
    
    int n = molecule_structure.size();
    std::vector<bool> v(n, false);
    std::vector<int> cc, lc;

    for (int i = 0; i < n; ++i) {
        if (!v[i]) {
            cc.clear();
            cc.push_back(i);
            dfs(i, molecule_structure, v, cc, lc);
        }
    }

    chain = lc;  
    lc_size=lc.size();
    return lc_size;
    
}