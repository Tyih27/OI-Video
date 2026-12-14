#include<bits/stdc++.h>
using namespace std;
const int N=1e6+10;
using ll=long long;
int n;
vector<int>to[N];
struct item{
	ll sum;
	int siz;
	item add()const{
		return {sum+siz,siz};
	}
}f[N],g[N];
item operator + (item a,item b){
	return {a.sum+b.sum,a.siz+b.siz};
}
void dfs1(int u,int fa=0){
	f[u]={0,1};
	for(int v:to[u])if(v^fa){
		dfs1(v,u);
		f[u]=f[u]+f[v].add();
	}
}
int k,son[N];
item pre[N],suf[N];
void dfs2(int u,int fa=0){
	k=0;
	for(int v:to[u])if(v^fa)son[++k]=v;
	pre[0]=g[u].add();
	suf[k+1]={0,1};
	for(int i=1;i<=k;i++){
		pre[i]=pre[i-1]+f[son[i]].add();
	}
	for(int i=k;i>=1;i--){
		suf[i]=suf[i+1]+f[son[i]].add();
	}
	for(int i=1;i<=k;i++){
		g[son[i]]=pre[i-1]+suf[i+1];
	}
	for(int v:to[u])if(v^fa)dfs2(v,u);
}
int main(){
//	freopen(".in","r",stdin);
	scanf("%d",&n);
	for(int i=1,u,v;i<n;i++){
		scanf("%d%d",&u,&v);
		to[u].push_back(v);
		to[v].push_back(u);
	}
	dfs1(1);
	dfs2(1);
	ll ans=LLONG_MIN;
	int cur=-1;
	for(int i=1;i<=n;i++){
		item res=f[i]+g[i].add();
		if(res.sum>ans)ans=res.sum,cur=i;
	}
	cout<<cur<<endl;
	return 0;
}
