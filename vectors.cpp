#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<int>> alloc(n, vector<int>(m));
    vector<vector<int>> maxm(n, vector<int>(m));
    vector<int> avail(m);
    vector<vector<int>> need(n, vector<int>(m));
vector<bool> finished(n,false);
vector<int> safeseq(n);
int index = 0;

while(true)
{
    bool found = false;
    for(int i = 0 ; i<n; i++){
        if(!finished[i]){
            bool canrun = true;
            for(int j=0;j<m;j++){
                if(need[i][j]>avail[j]){
                    canrun = false;
                    break;
                }
            }

            if(canrun){

                safeseq[index++]=i;
                finished[i] =true;
                found =true;

                for (int j =0 ; j<m ;  j++){
                    avail[j] += alloc[i][j];
                }
            }
        }
    }

    if(!found) break;
}
    return 0;
}
