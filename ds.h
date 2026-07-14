#ifndef DS_H37472
#define DS_H37472
#include <stdio.h>
#include <map>
#include <string>
#include <cmath>
using  std::swap;
using std::string;

/* CORE CLASS */
struct let {
  char type = 0;
  union { double * d; string * s; std::map<let, let> * m; };
  ~let() {
    switch(type) {
      case 'd': delete d; break;
      case 's': delete s; break;
      default: delete m;
    }
  }
  let() { m = new std::map<let, let>; }
  let(const int& _d) { type='d'; d = new double(_d); }
  let(const double& _d) { type='d'; d = new double(_d); }
  let(const char* _s) { type='s'; s = new string(_s); }
  let(const string& _s) {type='s'; s = new string(_s); }
  let(const let& l) {
    type=l.type;
    if(type=='d') d = new double(*l.d);
    else if(type=='s') s = new string(*l.s);
    else m = new std::map<let, let>(*l.m);
  }
  let& operator=(const let& l) {
    if(type=='d') delete d;
    else if(type=='s') delete s;
    else delete m;
    type = l.type;
    if(type=='d') { d = new double; *d=*l.d; }
    else if(type=='s') { s = new string; *s=*l.s; }
    else {
      m=new std::map<let, let>;
      for(auto x: *l.m) m->insert(x);
    }
    return *this;
  }

  bool operator<(const let& other) const {
    if(type=='d') {
      if(other.type=='d') return *d < *other.d;
      return true;
    } else if(type=='s') {
      if(other.type=='d') return false;
      if(other.type=='s') return *s < *other.s;
      return true;
    } else {
      if(other.type=='d' || other.type=='s') return false;
      if(m->size()<other.m->size()) return true;
      if(m->size()>other.m->size()) return false;
      auto p = m->begin(), lp = other.m->begin();
      for(; p!=m->end(); ++p, ++lp) {
        if(p->first < lp->first) return true;
        if(lp->first < p->first) return false;
        if(p->second < lp->second) return true;
        if(lp->second < p->second) return false;
      }
      return false;
    }
  }
  bool operator==(const let& l) const {return !(*this<l || l<*this);}
  bool operator<=(const let& l) const {return !(l<*this);}
  bool operator>(const let& l) const {return l<*this;}

  let& operator[](const let& i) {
    if(type=='d' || type=='s') return *this;
    if(m->find(i)==m->end()) (*m)[i]=let();
    return (*m)[i];
  }
  const let& operator[](const let& i) const {
    if(type=='d' || type=='s') return *this;
    auto ptr = m->find(i); if(ptr==m->end()) return *this;
    return ptr->second;
  }

};

struct iterator{
  std::map<let, let>:: iterator iter, end;
  let key, val;
  iterator(const std::map<let, let>::iterator& i, const std::map<let, let>::iterator& e) {
    iter = i;
    end = e;
    if(iter!=end) {
      key = i->first;
      val = i->second;
    }
  }

  bool operator!=(const std::map<let, let>::iterator& i) {
    return iter!=i;
  }
};

string _h(string s) {return "\x1b[3;36m" + s + "\x1b[0m";}

double urandom()
{
  static long idum = 1; //ensure not to be 0
  static const long IM = 2147483647;
  static const long IQ = 127773;
  long k = idum/IQ;
  idum = 16807 * (idum-k*IQ) - 2836*k;
  if (idum < 0) idum += IM;
  return idum * (1.0/IM);
}

double& num(let& a) { return *a.d; }

double& num(const let& a) { return *a.d; }

int len(const let& l) { return l.m->size(); }

void pushl(let& l, const let& x) { for(int i = len(l); i>0; --i) l[i]=l[i-1]; l[0] = x; }

void pushr(let& l, const let& x) { auto pos = len(l); l[pos] = x; }

void popl(let& l, let& key, let& val) {
  key = l.m->begin()->first;
  val =  l.m->begin()->second;
  l.m->erase(l.m->begin());
}

void popr(let& l, let& key, let& val) {
  key = l.m->rbegin()->first;
  val =  l.m->rbegin()->second;
  l.m->erase(l.m->rbegin()->first);
}

void push(let& l, const let& priority, const let& value) {
  int id = 0;
  while(true) {
    let key;
    pushr(key, priority);
    pushr(key, id);
    if(l.m->find(key)==l.m->end()) break;
    ++id;
  }
  let key;
  pushr(key, priority);
  pushr(key, id);
  (*l.m)[key] = value;
}

void update(let& l, const let& priority, const let& value) {
  auto i = l.m->begin();
  for(; i!=l.m->end(); ++i) if(i->second==value) break;
  if(i!=l.m->end()) {
    l.m->erase(i);
    int id = 0;
    while(true) {
      let key;
      pushr(key, priority);
      pushr(key, id);
      if(l.m->find(key)==l.m->end()) break;
      ++id;
    }
    let key;
    pushr(key, priority);
    pushr(key, id);
    (*l.m)[key] = value;
  }
}

iterator start(let& l) { return iterator(l.m->begin(), l.m->end()); }
std::map<let,let>::iterator end(let& l) { return l.m->end(); }
void next(iterator& iter) {
  ++iter.iter;
  if(iter.iter !=iter.end) {
    iter.key = iter.iter->first;
    iter.val = iter.iter->second;
  }
}

void clear(let& l) { l.m->clear(); }

string str(const let& l, int color=0) {
  if(l.type=='d') {
    string ans;
    if(fabs(*l.d-(int)(*l.d))<1e-6) ans =  std::to_string((int)(*l.d));
    else ans = std::to_string(*l.d);
    return color? _h(ans): ans;
  }
  else if(l.type=='s') return color ? _h(*l.s): *l.s;
  else {
    string ans = "[";
    auto pos = l.m->begin();
    bool list = false;
    if(pos!=l.m->end()) {
      if(pos->first.type=='d' && num(pos->first)==0) list = true;
      if (list) ans = ans + str(pos->second);
      else ans = ans + str(pos->first, 1) + ": " + str(pos->second);
    }
    for(++pos; pos !=l.m->end(); ++pos)
      if(list) ans = ans + ", " + str(pos->second);
      else ans = ans + ", " + str(pos->first, 1) + ": " + str(pos->second);
    return ans+"]";
  }
}

let range(const let& a, const let& b) {
  let ans;
  for(int i=num(a); i<num(b); ++i) pushr(ans, i);
  return ans;
}

let get(const let& l, int n) {
  let ans;
  int sz = num(len(l));
  for(int i=0; i<n; ++i) {
    int pos = (int)(sz*urandom());
    pushr(ans, l[pos]);
  }
  return ans;
}

#define _ let
#endif