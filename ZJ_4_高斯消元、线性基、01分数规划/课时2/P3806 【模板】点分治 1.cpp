#include<bits/stdc++.h>
using namespace std;
#ifdef DEBUG
#include"debug.h"
#else
#define debug(...) void()
#endif
#define all(x) (x).begin(),(x).end()
template<class T>
auto ary(T *a,int l,int r){
	return vector<T>{a+l,a+1+r};
}
using ll=long long;
using ull=unsigned long long;
const int N=1e4+10,M=1e2+10,K=1e7+10;
int n,m,k[M],ans[M];
vector<pair<int,int>>to[N];
int cnt[K];
int tot,rt,siz[N],mx[N],vis[N];
void dfs1(int u,int fa=0){
	tot++;
	siz[u]=1;
	for(auto [v,w]:to[u])if(v^fa&&!vis[v]){
		dfs1(v,u);
		siz[u]+=siz[v];
	}
}
void dfs2(int u,int fa=0){
	mx[u]=0;
	for(auto [v,w]:to[u])if(v^fa&&!vis[v]){
		dfs2(v,u);
		mx[u]=max(mx[u],siz[v]);
	}
	mx[u]=max(mx[u],tot-siz[u]);
	if(rt==0||mx[u]<mx[rt])rt=u;
}
void query(int u,int fa,int d){
	for(int i=1;i<=m;i++){
		if(d<=k[i])ans[i]|=cnt[k[i]-d]>0;
	}
	for(auto [v,w]:to[u])if(v^fa&&!vis[v]){
		query(v,u,d+w);
	}
}
void insert(int op,int u,int fa,int d){
	if(d<K)cnt[d]+=op;
	for(auto [v,w]:to[u])if(v^fa&&!vis[v]){
		insert(op,v,u,d+w);
	}
}
void solve(int u){
	tot=rt=0;
	dfs1(u);
	dfs2(u);
	u=rt;
	vis[u]=1;
	cnt[0]++;
	for(auto [v,w]:to[u])if(!vis[v]){
		query(v,u,w);
		insert(1,v,u,w);
	}
	insert(-1,u,0,0);
	for(auto [v,w]:to[u])if(!vis[v]){
		solve(v);
	}
}
int main(){
	freopen(".in","r",stdin);
	// freopen(".out","w",stdout);
	scanf("%d%d",&n,&m);
	for(int i=1,u,v,w;i<n;i++){
		scanf("%d%d%d",&u,&v,&w);
		to[u].push_back({v,w});
		to[v].push_back({u,w});
	}
	for(int i=1;i<=m;i++){
		scanf("%d",&k[i]);
	}
	solve(1);
	for(int i=1;i<=m;i++){
		puts(ans[i]?"AYE":"NAY");
	}
	return 0;
}
#ifdef DEBUG
#include"debug.hpp"
#endif