#include <algorithm>
#include <numeric>
#include <string>
#include <vector>

using namespace std;

class DisjointSetUnion {
public:
    vector<int> parent;
    vector<int> rank;

    explicit DisjointSetUnion(int size) : parent(size), rank(size, 0) {
        iota(parent.begin(), parent.end(), 0);
    }

    int findRoot(int node) {
        if (parent[node] == node) {
            return node;
        }
        parent[node] = findRoot(parent[node]);
        return parent[node];
    }

    void uniteNodes(int first, int second) {
        int rootFirst = findRoot(first);
        int rootSecond = findRoot(second);

        if (rootFirst == rootSecond) {
            return;
        }

        if (rank[rootFirst] < rank[rootSecond]) {
            parent[rootFirst] = rootSecond;
        } else if (rank[rootFirst] > rank[rootSecond]) {
            parent[rootSecond] = rootFirst;
        } else {
            parent[rootSecond] = rootFirst;
            rank[rootFirst]++;
        }
    }
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int length = static_cast<int>(s.size());
        DisjointSetUnion dsu(length);

        for (const vector<int>& edge : pairs) {
            dsu.uniteNodes(edge[0], edge[1]);
        }

        vector<vector<int>> componentIndices(length);
        for (int index = 0; index < length; ++index) {
            int root = dsu.findRoot(index);
            componentIndices[root].push_back(index);
        }

        string result = s;
        for (const vector<int>& indices : componentIndices) {
            if (indices.size() <= 1) {
                continue;
            }

            string componentChars;
            componentChars.reserve(indices.size());
            for (int idx : indices) {
                componentChars.push_back(s[idx]);
            }

            sort(componentChars.begin(), componentChars.end());

            for (size_t pos = 0; pos < indices.size(); ++pos) {
                result[indices[pos]] = componentChars[pos];
            }
        }

        return result;
    }
};