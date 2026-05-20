#pragma GCC optimize("O3,unroll-loops")
#include <stdio.h>

int h[200005], to[400015], nxt[400015], rev[400015], val[400015], ec=0;
int t[200005][3], vn[200005], ve[200005], ans=1;
// Queue size ekdum max kar diya hai taaki wrap-around overwrite na ho
int q[10000000], qh=0, qt=0;

void push(int e) { q[qt++]=e; if(qt==10000000) qt=0; }

void add(int u, int v) {
    int e1=ec++, e2=ec++;
    to[e1]=v; nxt[e1]=h[u]; h[u]=e1;
    to[e2]=u; nxt[e2]=h[v]; h[v]=e2;
    rev[e1]=e2; rev[e2]=e1;
}

void upd(int u, int e) {
    int on=vn[u], o1=t[u][0], o2=t[u][1], fd=0, a[4], sz=0;
    
    // Top 3 edges track karna
    for(int i=0;i<3;i++) if(t[u][i]==e) fd=1;
    for(int i=0;i<3;i++) if(t[u][i]!=-1) a[sz++]=t[u][i];
    if(!fd) a[sz++]=e;

    // Sort in descending order
    for(int i=0;i<sz;i++) {
        for(int j=i+1;j<sz;j++) {
            if(val[a[j]]>val[a[i]] || (val[a[j]]==val[a[i]] && a[j]>a[i])) {
                int tm=a[i]; a[i]=a[j]; a[j]=tm;
            }
        }
    }
    
    for(int i=0;i<3;i++) t[u][i]=(i<sz)?a[i]:-1;

    int m2=(t[u][1]!=-1)?val[t[u][1]]:0;
    int m3=(t[u][2]!=-1)?val[t[u][2]]:0;
    
    vn[u]=1+m2; ve[u]=1+m3;
    
    // Sirf maximum track karna kaafi hai kyunki value kabhi girti nahi
    if(vn[u]>ans) ans=vn[u];
    
    int n1=t[u][0], n2=t[u][1];

    if(vn[u]!=on) {
        for(int oe=h[u]; oe!=-1; oe=nxt[oe]) {
            int ie=rev[oe], ex=(oe==n1||oe==n2)?ve[u]:vn[u];
            if(val[ie]!=ex) { val[ie]=ex; push(ie); }
        }
    } else {
        // 'e' ko array mein add karna zaroori hai 
        // taaki new leaves ki back-edge skip na ho jaye.
        int ck[5]={o1,o2,n1,n2,e};
        for(int i=0;i<5;i++) {
            int oe=ck[i]; if(oe==-1) continue;
            int dp=0; for(int j=0;j<i;j++) if(ck[j]==oe) dp=1;
            if(dp) continue;
            int ie=rev[oe], ex=(oe==n1||oe==n2)?ve[u]:vn[u];
            if(val[ie]!=ex) { val[ie]=ex; push(ie); }
        }
    }
}

int main() {
    int qc;
    if(scanf("%d", &qc)!=1) return 0;
    
    for(int i=0; i<200005; i++) {
        h[i]=-1; t[i][0]=t[i][1]=t[i][2]=-1;
        vn[i]=1; ve[i]=1;
    }
    
    int n=1;
    
    while(qc--) {
        int u; scanf("%d", &u);
        int v=++n;
        add(u, v);
        
        int euv=ec-2; 
        val[euv]=1; push(euv);
        
        while(qh!=qt) {
            int e=q[qh++]; if(qh==10000000) qh=0;
            upd(to[rev[e]], e);
        }
        printf("%d ", ans);
    }
    return 0;
}
