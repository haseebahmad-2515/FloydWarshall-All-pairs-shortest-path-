// THIS ALGORITHM IS USED TO FIND THE SHORTEST PATH BETWEEN ALL PAIRS OF VERTICES IN A WEIGHTED GRAPH. IT CAN HANDLE GRAPHS WITH NEGATIVE WEIGHTS, BUT IT CANNOT HANDLE GRAPHS WITH NEGATIVE CYCLES.
#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

const int INF = 1e9;

class FloydWarshall {
private:
    int n;
    vector<vector<int>> A;   // A[i][j] = shortest known distance from i to j

public:
    FloydWarshall(const vector<vector<int>>& graph) {
        A = graph;
        n = A.size();
    }

    void solve() {
        for (int k = 0; k < n; k++)                    // intermediate vertex
            for (int i = 0; i < n; i++)                // source
                for (int j = 0; j < n; j++)            // destination
                    if (A[i][k] != INF && A[k][j] != INF &&
                        A[i][k] + A[k][j] < A[i][j])
                        A[i][j] = A[i][k] + A[k][j];
    }

    void print() const {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (A[i][j] == INF) cout << setw(5) << "INF";
                else                cout << setw(5) << A[i][j];
            }
            cout << "\n";
        }
    }

    bool hasNegativeCycle() const {
        for (int i = 0; i < n; i++)
            if (A[i][i] < 0) return true;
        return false;
    }
};

int main() {
    vector<vector<int>> graph = {
        {0,   3,   INF, 7},
        {8,   0,   2,   INF},
        {5,   INF, 0,   1},
        {2,   INF, INF, 0}
    };

    FloydWarshall fw(graph);
    fw.solve();

    if (fw.hasNegativeCycle())
        cout << "Negative cycle found\n";
    else
        fw.print();
}