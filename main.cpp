#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m,n;
    if(!(cin>>m>>n)) return 0;
    vector<vector<int>> g(m, vector<int>(n));
    for(int i=0;i<m;i++){
        for(int j=0;j<n;j++) cin>>g[i][j];
    }

    int H = 3*m, W = 3*n;
    vector<vector<int>> out(H, vector<int>(W, 0));

    auto clamp = [&](int x){ return max(0, min(100, x)); };

    for(int R=0; R<H; ++R){
        for(int C=0; C<W; ++C){
            // Identify nearest center indices in both axes
            // Centers are at rows 1,4,7,... => 3*i+1
            // If this is exactly a center, output directly
            if ((R % 3 == 1) && (C % 3 == 1)){
                int i = R/3; // since R=3*i+1
                int j = C/3;
                out[R][C] = g[i][j];
                continue;
            }

            vector<int> A_vals; // distance 1
            vector<int> B_vals; // distance 2

            // Candidate i values where |R - (3*i+1)| <= 2
            // Compute base index close to R
            int base_i = (R - 1) / 3; // floor
            for(int di = -1; di <= 1; ++di){
                int i = base_i + di;
                if(i < 0 || i >= m) continue;
                int dr = abs(R - (3*i + 1));
                if(dr > 2) continue;
                // Candidate j values
                int base_j = (C - 1) / 3;
                for(int dj = -1; dj <= 1; ++dj){
                    int j = base_j + dj;
                    if(j < 0 || j >= n) continue;
                    int dc = abs(C - (3*j + 1));
                    int d = dr + dc;
                    if(d == 1) A_vals.push_back(g[i][j]);
                    else if(d == 2) B_vals.push_back(g[i][j]);
                }
            }

            int val = 0;
            if(A_vals.empty() && B_vals.empty()){
                // Fallback to nearest center
                int i = min(max((R-1)/3, 0), m-1);
                int j = min(max((C-1)/3, 0), n-1);
                val = g[i][j];
            }else if(A_vals.empty()){
                long long sum=0; for(int v: B_vals) sum+=v; val = (int)floor((double)sum / (int)B_vals.size());
            }else if(B_vals.empty()){
                long long sum=0; for(int v: A_vals) sum+=v; val = (int)floor((double)sum / (int)A_vals.size());
            }else{
                long long sumA=0, sumB=0; for(int v:A_vals) sumA+=v; for(int v:B_vals) sumB+=v;
                double avgA = (double)sumA / (int)A_vals.size();
                double avgB = (double)sumB / (int)B_vals.size();
                val = (int)floor(avgA*0.8 + avgB*0.2);
            }
            out[R][C] = clamp(val);
        }
    }

    // Print output with spaces, each row ends with a space as shown in sample
    for(int R=0; R<H; ++R){
        for(int C=0; C<W; ++C){
            cout<<out[R][C]<<" ";
        }
        if(R+1<H) cout << '\n';
    }
    return 0;
}
