// Rotation lengths in iid complete stable marriages. C++17, no external libraries.
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <random>
#include <stdexcept>
#include <vector>
using namespace std;
using Row=vector<int>;
using Lists=vector<Row>;
static mt19937_64 engine;
static void permute(Row& a){
    iota(a.begin(),a.end(),0);
    for(uint64_t i=a.size();i>1;--i){
        uint64_t v;
        do { v=engine(); } while(v < (-i)%i);
        swap(a[i-1],a[v%i]);
    }
}
Lists inverse(const Lists& p){
    int n=p.size(); Lists r(n,Row(n));
    for(int i=0;i<n;++i) for(int j=0;j<n;++j)r[i][p[i][j]]=j;
    return r;
}
struct Result { Row first,last,rot; };
Result solve(const Lists& pref,const Lists& rank,int root=0){
    const int n=pref.size();
    Row pos(n),mate(n,-1);
    for(int i=0;i<n;++i){
        int m=i;
        while(m!=-1){
            int w=pref[m].at(pos[m]++);
            if(mate[w]<0||rank[w][m]<rank[w][mate[w]]) swap(m,mate[w]);
        }
    }
    Result ans{mate,{},{}};
    Row stack,idx(n,-1),dead(n);
    // Entries are receiving agents. Their partners remain unchanged until a cycle closes.
    for(int k=0;k<n;++k){
        int start=(root+k)%n;
        if(dead[start]) continue;
        stack.push_back(start); idx[start]=0;
        while(!stack.empty()){
            int m=mate[stack.back()],w=-1;
            while(pos[m]<n){
                int y=pref[m][pos[m]++];
                if(rank[y][m]<rank[y][mate[y]]){ w=y;break; }
            }
            if(w<0 || dead[w]){
                for(auto y:stack){dead[y]=1;idx[y]=-1;}
                stack.clear();
            }else if(idx[w]<0){
                idx[w]=stack.size(); stack.push_back(w);
            }else{
                int j=idx[w],h=stack.size();
                assert(h-j>=2);
                ans.rot.push_back(h-j);
                for(int a=h-1;a>j;--a){
                    int y=stack[a];
                    mate[y]=mate[stack[a-1]];
                    idx[y]=-1;
                }
                mate[w]=m;
                bool keep=(j>0 && rank[w][mate[stack[j-1]]]<rank[w][m]);
                if(!keep)idx[w]=-1;
                stack.resize(j+int(keep));
                if(stack.empty()){stack.push_back(start);idx[start]=0;}
            }
        }
    }
    ans.last=mate;
    sort(ans.rot.begin(),ans.rot.end());
    return ans;
}
Row brute(const Lists& p,const Lists& r) {
    int n=p.size(); auto rank=inverse(p);
    Row m(n);iota(m.begin(),m.end(),0); vector<Row> stable;
    do {
        Row w(n); for(int i=0;i<n;++i) w[m[i]]=i;
        bool yes=true;
        for(int i=0;i<n&&yes;++i)for(int j=0;j<rank[i][m[i]];++j){
            int a=p[i][j]; if(r[a][i]<r[a][w[a]]){yes=false;break;}
        }
        if(yes)stable.push_back(m);
    }while(next_permutation(m.begin(),m.end()));
    // Build the dominance relation from scratch. Follow one chain of covers.
    int s=stable.size(); vector<Row> le(s,Row(s,1));
    for(int a=0;a<s;++a)for(int b=0;b<s;++b)for(int i=0;i<n;++i)
        if(rank[i][stable[a][i]]>rank[i][stable[b][i]])le[a][b]=0;
    int a=0;while(accumulate(le.at(a).begin(),le.at(a).end(),0)<s)++a;
    Row ret;
    for(;;){
        int b=-1;
        for(int j=0;j<s;++j) if(j!=a&&le[a][j]&&(b<0||le[j][b])) b=j;
        if(b<0)break;
        int len=0; for(int i=0;i<n;++i)len+=stable[a][i]!=stable[b][i];
        ret.push_back(len); a=b;
    }
    sort(ret.begin(),ret.end());return ret;
}
void test(const Lists&p,const Lists&r,bool small){
    auto a=solve(p,r), b=solve(inverse(r),inverse(p),p.size()-1);
    if(a.rot!=b.rot)throw runtime_error("reverse length mismatch");
    for(int w=0;w<(int)p.size();++w)
        if(b.first[a.last[w]]!=w||b.last[a.first[w]]!=w)throw runtime_error("endpoint mismatch");
    if(small&&a.rot!=brute(p,r))throw runtime_error("cover mismatch");
}
int main(int argc,char**argv){
    if(argc==1){
        engine.seed(314159);
        Lists a(3,Row(3)),b=a,perms; Row v={0,1,2};
        do{perms.push_back(v);}while(next_permutation(v.begin(),v.end()));
        for(int z=0;z<46656;++z){
            int x=z;for(auto p:{&a,&b}) for(auto& row:*p){row=perms[x%6];x/=6;}
            test(a,b,true);
        }
        cout<<"all 46656 order-three profiles agree with exhaustive stability and reverse search\n";
        for(int n:{4,5,6,7,8,20,100,500}){
            int rounds=n<=6?200:n==7?100:n==8?30:n<=100?200:40;
            Lists p(n,Row(n)),r=p;
            for(int z=0;z<rounds;++z){
                for(auto& row:p)permute(row);
                for(auto& row:r)permute(row);
                test(p,r,n<=8);
            }
            cout<<"n="<<n<<" tested="<<rounds<<" reverse"<<(n<=8?" and exhaustive":"")<<" OK\n";
        }
    }else{
        if(argc!=4) return 2;
        int n=stoi(argv[1]),trials=stoi(argv[2]);engine.seed(stoull(argv[3]));
        Lists p(n,Row(n)),r=p;
        for(int z=0;z<trials;++z){
            for(auto& row:p)permute(row);
            for(auto& row:r)permute(row);
            auto a=solve(p,r);
            cout<<n<<','<<z;for(int x:a.rot)cout<<','<<x;
            cout<<'\n';
        }
    }
}
