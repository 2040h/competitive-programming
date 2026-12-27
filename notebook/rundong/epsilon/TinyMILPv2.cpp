#define F(i,n) for(int i=0;i<(n);i++)
#define op operator
#define ret return
#define pb push_back
#define T(i,j) t[(i)*n+j]
#define fj F(j,n)
#define fi F(i,m)
#define tij T(i,j)
typedef double ld; typedef vector<ld> V;   // long double if values exceed 1e10
const ld inf=1e12;                      // "no bound": at least 100x the largest value
const ld eps=1e-9;                      // do not raise it
struct E{vector<pair<int,ld>> t;ld k;E(ld k=0):k(k){}};
E op+(E a,const E&b){for(auto p:b.t)a.t.pb(p);a.k+=b.k;ret a;}
E op*(E a,ld c){for(auto&p:a.t)p.second*=c;a.k*=c;ret a;}
E op*(ld c,E a){ret a*c;}
E op-(E a,E b){ret a+b*-1;}
E op/(E a,ld c){for(auto&p:a.t)p.second/=c;a.k/=c;ret a;}
void op+=(E&a,E b){a=move(a)+b;}
struct C{E e;ld s;};                     // e<=0, or e==0 if s=0
C op<=(E a,E b){ret{a-b,1e18};}
C op>=(E a,E b){ret{b-a,1e18};}
C op==(E a,E b){ret{a-b,0};}
struct MILP{
  V lo,hi,x,o,t,L,H,y,q,v,s,W;vector<int> ig,N;vector<C> cs;ld best,g;int n,m;
  E var(ld l=0,ld h=inf,bool z=1){E e;e.t={{lo.size(),1}};lo.pb(l);hi.pb(h);ig.pb(z);ret e;}
  void add(C c){cs.pb(c);}
  bool lp(){                             // dual simplex. 0: infeasible or can't beat best
    fj if(L[j]>H[j]+eps)ret 0;
    fj q[j]=T(m,j)<-eps?H[N[j]]:L[N[j]];
    W=V(m+1);                            // cached squared row lengths. 0: row changed, recompute
    for(int it=0,f=0;;it++,f--){            // v is updated per pivot, and recomputed every 50 and before returning
      int r=-1,c=-1,*B=&N[n];ld w=0,k=1e18;
      if(f<1){f=50;F(i,m+1)v[i]=y[B[i]];fj {ld a=y[N[j]]-q[j];if(a!=0)F(i,m+1)v[i]+=tij*a;}}
      if(v[m]<best+g){if(f>49)ret 0;f=0;continue;}
      fi {ld d=max(L[B[i]]-v[i],v[i]-H[B[i]]);if(d>eps){ld&z=W[i];if(!z){z=1;fj z+=tij*tij;}d=it>9*(n+m)?rand():d*d/z;if(d>w)w=d,r=i;}}
      if(r<0){if(f<50){f=0;continue;}fj s[N[j]]=q[j];fi s[B[i]]=v[i];ret 1;}
      int b=B[r];bool u=v[r]<L[b];w=u?L[b]-v[r]:v[r]-H[b];
      fj {ld a=T(r,j),z=fabs(T(m,j)/a);int p=N[j];
        if(fabs(a)>eps&&L[p]<H[p]&&(a<0)==(u==(q[j]<=L[p]))&&(z<k-eps||(z<k+eps&&fabs(a)>fabs(T(r,c)))))k=z,c=j;}
      if(c<0||v[m]-k*w<best+g){if(f>49)ret 0;f=0;continue;}
      ld D=(v[r]-(u?L[b]:H[b]))/T(r,c);F(i,m+1)v[i]-=T(i,c)*D;v[r]=q[c]+D;
      q[c]=u?L[b]:H[b];swap(B[r],N[c]);
      ld p=1/T(r,c);fj T(r,j)*=p;T(r,c)=p;W[r]=0;
      F(i,m+1)if(i!=r){ld a=T(i,c);if(a!=0){W[i]=T(i,c)=0;fj tij-=a*T(r,j);}}}}
  void go(){if(!lp())ret;
    int f=-1;fj if(ig[j]&&fabs(s[j]-round(s[j]))>3*eps)f=j;
    if(f<0){best=v[m];o=s;ret;}
    ld l=L[f],h=H[f],a=s[f],z=floor(a);V t0=t;auto N0=N;
    F(i,2){if((a-z<.5)^i)H[f]=z;else L[f]=z+1;go();L[f]=l;H[f]=h;t=t0;N=N0;}}
  // <=-inf: infeasible; inf: unbounded. The solution is left in x. Keep |x| below 1e10
  ld maximize(const E&ob,bool rel=0){n=lo.size();m=cs.size();int M=n+m+1;
    x=q=V(n);v=V(m+1);y=s=o=V(M);t=V((m+1)*n);L=lo;H=hi;L.resize(M);N.resize(M);iota(N.begin(),N.end(),0);
    fi {y[n+i]=-cs[i].e.k;H.pb(cs[i].s);for(auto p:cs[i].e.t)T(i,p.first)+=p.second;}
    for(auto p:ob.t)T(m,p.first)-=p.second;
    F(k,3)fi {ld b=y[n+i];fj b-=min(tij*L[j],tij*H[j]);
      fj if(tij>0){ld z=L[j]+b/tij;H[j]=min(H[j],ig[j]?floor(z+eps):z);}}
    long long G=0;bool io=1;
    fj {ld c=T(m,j);if(c!=0)ig[j]&&c==round(c)?G=__gcd(G,abs((long long)c)):io=0;}
    g=io?max(G,1LL)-eps:eps;best=-1e18;
    if(!lp())ret best;
    fj if(fabs(q[j])>inf/99&&fabs(T(m,j))>eps)ret inf;
    if(rel)ret v[m]+ob.k;
    fj x[j]=round(s[j]),L[j]-=x[j],H[j]-=x[j];
    fi y[n+i]=-val(cs[i].e);
    go();
    fj x[j]+=ig[j]?round(o[j]):o[j];
    ret best<-inf?best:val(ob);}
  ld val(const E&e){ld r=e.k;for(auto p:e.t)r+=p.second*x[p.first];ret r;}
  ld minimize(E e){ret -maximize(e*-1);}
  void any(vector<C> w){E z;            // at least one holds. Call it after bounding the variables involved
    for(C c:w){E b=var();z+=b;
      F(i,c.s?1:2){ld M=maximize(c.e,1);assert(M<inf);add(c.e<=max(M,ld(0))*(1-b));c.e=c.e*-1;}}
    add(z>=1);}
};// Always assign bounds to integer vars.