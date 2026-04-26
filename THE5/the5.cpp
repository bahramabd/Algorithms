#include "the5.h"
using namespace std;
    
enum class NodeStatus {un, ing, ed};

void zad(
    int node,
    const std::vector<std::vector<int>>& graph,
    std::vector<NodeStatus>& status,
    std::vector<int>& compileOrder,
    std::vector<int>& path,
    std::vector<std::vector<int>>& cyclicDependencies
) {
    status[node] = NodeStatus::ing;
    path.push_back(node);

    for (int adjacent = graph.size() - 1; adjacent >= 0; adjacent--) {
        bool found = false;
        int index = 0;
        if (graph[node][adjacent] == 1) {
            if (status[adjacent] == NodeStatus::ing) {
                // Manually search for 'adjacent' in 'path'
                
                
                for (int i = 0; i < path.size(); ++i) {
                    if (path[i] == adjacent) {
                        found = true;
                        index = i;
                        
                    }
                }

                
            }
            
                
            if (status[adjacent] == NodeStatus::un) {
                zad(adjacent, graph, status, compileOrder, path, cyclicDependencies);
            }
            
        }
        if (found) {
                    cyclicDependencies.push_back(std::vector<int>(path.begin() + index, path.end()));
                }
    }

    status[node] = NodeStatus::ed;
    compileOrder.push_back(node);
    path.pop_back();
}
/*bool 
void helper (std::vector<std::vector<int>>& a){
    std::vector m;
    std::vector<std::vector<int>> n;
    for (int i=0;i<a[0].size();i++){
        for (int j=0;j<a[1].size();j++){
            if (a[0][i]==a[1][j]){
                for (int i=0;i<a[0].size();i++) m.push_back(a[0][i]);
                for (int j=0;j<a[1].size();j++) m.push_back(a[1][j]);
                n.push_back(m);
            
            
        }
    }
}*/
// bool cont(int a, std::vector<int>& vec){
//     for (int i=0;i<vec.size();i++){
//         if (vec[i]==a) return true;
//     }
//     return false;
// }
// void rem(std::vector<int>& vec){
//     std::vector<int> n;
//     for (int i=0;i<vec.size();i++){
//         if (!cont(vec[i],n)){
//             n.push_back(vec[i]);
//         }
        
//     }
//     vec=n;
// }
// std::vector<int> mer(std::vector<std::vector<int>> &dep){
//     std::vector<int> m;
//     for (int i=0;i<dep.size();i++){
//         for (int j=0;j<dep[i].size();j++) m.push_back(dep[i][j]);
//     }
//     rem(m);
//     return m;
    
// }






bool cont(int a, std::vector<int>& vec){
    for (int i=0;i<vec.size();i++){
        if (vec[i]==a) return true;
    }
    return false;
}
void rem(std::vector<int>& vec){
    std::vector<int> n;
    for (int i=0;i<vec.size();i++){
        if (!cont(vec[i],n)){
            n.push_back(vec[i]);
        }
        
    }
    vec=n;
}
std::vector<int> mer(std::vector<std::vector<int>> &dep){
    std::vector<int> m;
    for (int i=0;i<dep.size();i++){
        for (int j=0;j<dep[i].size();j++) m.push_back(dep[i][j]);
    }
    rem(m);
    return m;
    
}


void merge(std::vector<std::vector<int>> &dep){
    int size= dep.size();
    
        for (int i=0;i<size;i++){
        std::vector<vector<int>> temp;
        std::vector<int> index;
        for(int j=0; j<size; j++){
            if(cont(i, dep[j])){
                index.push_back(j);
                temp.push_back(dep[j]);
            }
        }
        for(int z=0; z<index.size(); z++){
            std::vector<vector<int>>::iterator it1;
            it1 = dep.begin()+index[z];
            dep.erase(it1);
        }
        
        
        dep.push_back(mer(temp));
    }
    for(int i=0; i<dep.size(); i++){
        if(!dep[i].size()){
            vector<vector<int>>::iterator it1;
            it1 = dep.begin()+i;
            dep.erase(it1);
        }
    }
}
void run(const std::vector<std::vector<int>>& dependencyMatrix, bool& isCompilable,
         std::vector<int>& compileOrder, std::vector<std::vector<int>>& cyclicDependencies) {

    int n = dependencyMatrix.size();
    std::vector<NodeStatus> status(n, NodeStatus::un);
    isCompilable = true;

    for (int node = n - 1; node >= 0; --node) {
        if (status[node] == NodeStatus::un) {
            std::vector<int> path;
            zad(node, dependencyMatrix, status, compileOrder, path, cyclicDependencies);

            if (!cyclicDependencies.empty()) {
                isCompilable = false;
                
            }
        }
    }
        
    

    if (isCompilable) {
        int start = 0;
    int end = compileOrder.size() - 1;
    
    while (start < end) {
        
        std::swap(compileOrder[start], compileOrder[end]);
        start++;
        end--;
    }
    }
    merge(cyclicDependencies);
}