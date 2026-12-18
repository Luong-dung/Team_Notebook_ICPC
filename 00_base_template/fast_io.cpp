// ---------- Fast I/O (fread) ----------
#include <cstdio>
#include <string>
#include <vector>
using namespace std;

namespace fastio
{
    char buf[1<<20],*p=buf,*q=buf;
    inline int gc()
    {
        if(p==q)
        {
            p=buf;
            q=buf+fread(buf,1,sizeof(buf),stdin);
            if(p==q) return EOF;
        }
        return (unsigned char)*p++;
    }
    inline int token()
    {
        int c;
        do c=gc(); while(c!=EOF&&c<=' ');
        return c;
    }
    inline void rd(char &c) { c=(char)token(); }
    inline void rd(string &s)
    {
        s.clear();
        for(int c=token();c>' ';c=gc()) s+=(char)c;
    }
    inline void rd(double &x) { string s; rd(s); x=stod(s); }
    template<class T> inline void rd(T &x)
    {
        int c=token();
        bool neg=(c=='-');
        if(neg||c=='+') c=gc();
        x=0;
        for(;c>='0'&&c<='9';c=gc())
            x=x*10+(neg?'0'-c:c-'0');
    }
    template<class T> inline void rd(vector<T> &v)
    {
        for(auto &x:v) rd(x);
    }
}

// Input hop le. Dung printf khi doc bang rd, khong tron cin/scanf.
int main()
{
    using fastio::rd;
    int n,m;
    rd(n); rd(m);
    vector<int> a((size_t)n*m); // a[(size_t)i*m+j], i,j tu 0
    rd(a); // doi sang vector<char> hoac vector<double> neu can
    long long sum=0;
    for(int x:a) sum+=x;
    printf("%lld\n",sum);
    // Doc bien le: rd(k); rd(ch); rd(s); rd(d);
}
