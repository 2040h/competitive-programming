001 | 53666 | 53666	#define F(i,n) for(int i=0;i<(n);i++)
002 | 14627 | 26497	#define op operator
003 | 41220 | 26593	#define ret return
004 | 04724 | 29040	#define pb push_back
005 | 01801 | 62613	#define T(i,j) t[(i)*n+j]
006 | 45282 | 43481	#define fj F(j,n)
007 | 39944 | 60198	#define fi F(i,m)
008 | 28113 | 53705	#define tij T(i,j)
009 | 01847 | 39270	typedef double ld; typedef vector<ld> V;   // long double if values exceed 1e10
010 | 19300 | 17453	const ld inf=1e12;                      // "no bound": at least 100x the largest value
011 | 11719 | 57955	const ld eps=1e-9;                      // do not raise it
012 | 57738 | 46019	struct E{vector<pair<int,ld>> t;ld k;E(ld k=0):k(k){}};
013 | 51837 | 59635	E op+(E a,const E&b){for(auto p:b.t)a.t.pb(p);a.k+=b.k;ret a;}
014 | 14250 | 27949	E op*(E a,ld c){for(auto&p:a.t)p.second*=c;a.k*=c;ret a;}
015 | 46306 | 32056	E op*(ld c,E a){ret a*c;}
016 | 65025 | 18719	E op-(E a,E b){ret a+b*-1;}
017 | 26413 | 26924	E op/(E a,ld c){for(auto&p:a.t)p.second/=c;a.k/=c;ret a;}
018 | 50925 | 24512	void op+=(E&a,E b){a=move(a)+b;}
019 | 34547 | 49158	struct C{E e;ld s;};                     // e<=0, or e==0 if s=0
020 | 11393 | 42382	C op<=(E a,E b){ret{a-b,1e18};}
021 | 06465 | 60608	C op>=(E a,E b){ret{b-a,1e18};}
022 | 43105 | 36640	C op==(E a,E b){ret{a-b,0};}
023 | 08355 | 30786	struct MILP{
024 | 51804 | 43449	  V lo,hi,x,o,t,L,H,y,q,v,s,W;vector<int> ig,N;vector<C> cs;ld best,g;int n,m;
025 | 14401 | 28133	  E var(ld l=0,ld h=inf,bool z=1){E e;e.t={{lo.size(),1}};lo.pb(l);hi.pb(h);ig.pb(z);ret e;}
026 | 30328 | 15927	  void add(C c){cs.pb(c);}
027 | 08844 | 44052	  bool lp(){                             // dual simplex. 0: infeasible or can't beat best
028 | 07851 | 64543	    fj if(L[j]>H[j]+eps)ret 0;
029 | 47220 | 39369	    fj q[j]=T(m,j)<-eps?H[N[j]]:L[N[j]];
030 | 01467 | 19783	    W=V(m+1);                            // cached squared row lengths. 0: row changed, recompute
031 | 56271 | 54804	    for(int it=0,f=0;;it++,f--){            // v is updated per pivot, and recomputed every 50 and before returning
032 | 23837 | 33102	      int r=-1,c=-1,*B=&N[n];ld w=0,k=1e18;
033 | 57077 | 33240	      if(f<1){f=50;F(i,m+1)v[i]=y[B[i]];fj {ld a=y[N[j]]-q[j];if(a!=0)F(i,m+1)v[i]+=tij*a;}}
034 | 52745 | 61204	      if(v[m]<best+g){if(f>49)ret 0;f=0;continue;}
035 | 47881 | 60672	      fi {ld d=max(L[B[i]]-v[i],v[i]-H[B[i]]);if(d>eps){ld&z=W[i];if(!z){z=1;fj z+=tij*tij;}d=it>9*(n+m)?rand():d*d/z;if(d>w)w=d,r=i;}}
036 | 42157 | 59812	      if(r<0){if(f<50){f=0;continue;}fj s[N[j]]=q[j];fi s[B[i]]=v[i];ret 1;}
037 | 04712 | 28091	      int b=B[r];bool u=v[r]<L[b];w=u?L[b]-v[r]:v[r]-H[b];
038 | 22668 | 17956	      fj {ld a=T(r,j),z=fabs(T(m,j)/a);int p=N[j];
039 | 18716 | 61584	        if(fabs(a)>eps&&L[p]<H[p]&&(a<0)==(u==(q[j]<=L[p]))&&(z<k-eps||(z<k+eps&&fabs(a)>fabs(T(r,c)))))k=z,c=j;}
040 | 64896 | 46180	      if(c<0||v[m]-k*w<best+g){if(f>49)ret 0;f=0;continue;}
041 | 56925 | 57565	      ld D=(v[r]-(u?L[b]:H[b]))/T(r,c);F(i,m+1)v[i]-=T(i,c)*D;v[r]=q[c]+D;
042 | 33623 | 42234	      q[c]=u?L[b]:H[b];swap(B[r],N[c]);
043 | 17179 | 49092	      ld p=1/T(r,c);fj T(r,j)*=p;T(r,c)=p;W[r]=0;
044 | 37894 | 20715	      F(i,m+1)if(i!=r){ld a=T(i,c);if(a!=0){W[i]=T(i,c)=0;fj tij-=a*T(r,j);}}}}
045 | 23334 | 50976	  void go(){if(!lp())ret;
046 | 06963 | 49165	    int f=-1;fj if(ig[j]&&fabs(s[j]-round(s[j]))>3*eps)f=j;
047 | 29774 | 22811	    if(f<0){best=v[m];o=s;ret;}
048 | 46208 | 16434	    ld l=L[f],h=H[f],a=s[f],z=floor(a);V t0=t;auto N0=N;
049 | 10365 | 29693	    F(i,2){if((a-z<.5)^i)H[f]=z;else L[f]=z+1;go();L[f]=l;H[f]=h;t=t0;N=N0;}}
    | 10365 | 00000	  // <=-inf: infeasible; inf: unbounded. The solution is left in x. Keep |x| below 1e10
050 | 08186 | 63357	  ld maximize(const E&ob,bool rel=0){n=lo.size();m=cs.size();int M=n+m+1;
051 | 06156 | 63506	    x=q=V(n);v=V(m+1);y=s=o=V(M);t=V((m+1)*n);L=lo;H=hi;L.resize(M);N.resize(M);iota(N.begin(),N.end(),0);
052 | 25582 | 19426	    fi {y[n+i]=-cs[i].e.k;H.pb(cs[i].s);for(auto p:cs[i].e.t)T(i,p.first)+=p.second;}
053 | 38391 | 12809	    for(auto p:ob.t)T(m,p.first)-=p.second;
054 | 17385 | 44530	    F(k,3)fi {ld b=y[n+i];fj b-=min(tij*L[j],tij*H[j]);
055 | 51304 | 33919	      fj if(tij>0){ld z=L[j]+b/tij;H[j]=min(H[j],ig[j]?floor(z+eps):z);}}
056 | 53340 | 02036	    long long G=0;bool io=1;
057 | 24791 | 36987	    fj {ld c=T(m,j);if(c!=0)ig[j]&&c==round(c)?G=__gcd(G,abs((long long)c)):io=0;}
058 | 58633 | 33842	    g=io?max(G,1LL)-eps:eps;best=-1e18;
059 | 03747 | 10650	    if(!lp())ret best;
060 | 26753 | 23006	    fj if(fabs(q[j])>inf/99&&fabs(T(m,j))>eps)ret inf;
061 | 00370 | 39153	    if(rel)ret v[m]+ob.k;
062 | 60162 | 59792	    fj x[j]=round(s[j]),L[j]-=x[j],H[j]-=x[j];
063 | 17359 | 22733	    fi y[n+i]=-val(cs[i].e);
064 | 35425 | 18066	    go();
065 | 21956 | 52067	    fj x[j]+=ig[j]?round(o[j]):o[j];
066 | 47287 | 25331	    ret best<-inf?best:val(ob);}
067 | 64971 | 17684	  ld val(const E&e){ld r=e.k;for(auto p:e.t)r+=p.second*x[p.first];ret r;}
068 | 53909 | 54474	  ld minimize(E e){ret -maximize(e*-1);}
069 | 11988 | 23615	  void any(vector<C> w){E z;            // at least one holds. Call it after bounding the variables involved
070 | 15998 | 04010	    for(C c:w){E b=var();z+=b;
071 | 63716 | 47718	      F(i,c.s?1:2){ld M=maximize(c.e,1);assert(M<inf);add(c.e<=max(M,ld(0))*(1-b));c.e=c.e*-1;}}
072 | 46108 | 47928	    add(z>=1);}
073 | 19756 | 39184	};// Always assign bounds to integer vars.