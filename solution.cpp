#include<bits/stdc++.h> 
using namespace std;
#define int long long
const int N = 2*1e5+1;

signed main(){
    int t=1;
    //cin>>t;
    while(t--){
        int n;
        cin>>n;
        string a,b;
        cin>>a>>b;
        int x=0,y=0,z=0;
        vector<int>p(n),q(n);
        for(int i=0;i<n;i++){
            if(a[i]=='0'){
                x++;
            }
            else y++;
            p[i]=x;
            q[i]=y;
            if(b[i]=='0')z++;
        }
        int e=-1,f=-1,d=1;
        for(int i=0;i<n-1;i++){
            if(i==0){
                if(a[i]!=b[i]){
                    e=0;
                }
                continue;
            }
            if(e==-1){
                if(a[i]!=b[i]){
                    e=i;
                    if(p[i-1]!=q[i-1]){
                        d=0;
                        break;
                    }
                }
            }
            else if(a[i+1]==b[i+1]&&a[i]!=b[i]){
                // f=i;
                if(p[i]!=q[i]){
                    d=0;
                    // cout<<i<<endl;
                    break;
                }
                e=-1;
                
            }
        }
        if((a[n-1]!=b[n-1])||e==0){
            if(p[n-1]!=q[n-1]){
                d=0;
            }
        }
        if(z!=x)d=0;
        if(d)cout<<"YES\n";
        else cout<<"NO\n";
    } 
    return 0;
}