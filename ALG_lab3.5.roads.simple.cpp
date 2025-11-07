#include <iostream>
#include <fstream>
#include <vector>
using namespace std;
class DSU {
private:
    vector<int> size;
    vector<int> parent;
public:
    int result;
    DSU(int n) {
        size.resize(n, 1);
        parent.resize(n);
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
        result = n;
    }
    /*int findS(int x) {
        if (x == parent[x])
            return x;
        parent[x] = findS(parent[x]);
        return parent[x];
    }*/
    int findS(int x) {
        int set = x;
        while (set != parent[set]) {
            set = parent[set];
        }

        //сжатие пути
        while (x != set) {
            int next = parent[x];
            parent[x] = set;
            x = next;
        }

        return set;

    }
    void Uni(int x, int y) {
        x = findS(x);
        y = findS(y);
        if (y != x) {
            if (size[y] < size[x]) {
                parent[x] = y;
                size[y] = size[x] + size[y];
            }
            else {
                parent[y] = x; 
                size[x] = size[x] + size[y];
            }
            result--;
        }
        
    }
};
int main()
{
    ifstream fin("input.txt");
    ofstream fout("output.txt");
    int n, q;
    fin >> n >> q;
    DSU dsu(n);
    for (int i = 1; i <= q; i++) {
        int town1, town2;
        fin >> town1 >> town2;
        dsu.Uni(town1-1, town2-1);
        fout << dsu.result << '\n';
        cout << dsu.result << '\n';
    }

}
