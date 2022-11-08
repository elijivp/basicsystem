#ifndef BSWORG_H_
#define BSWORG_H_

template <class T, class mtx_t>
class WShared
{
protected:
  mtx_t       mtx;
  T           t;
  template <typename,typename> friend class WOrg;
private:
  WShared(const WShared& cpy);
public:
  WShared(){}
  WShared(const T& tcpy): t(tcpy){}
public:
  T&          acquire(){  mtx.lock(); return t;  }
  void        release(){  mtx.unlock(); }
};

template <class T, class mtx_t>
class WOrg
{
protected:
  mtx_t       *mtx;
  T           &t;
protected:
  WOrg();
//  WOrg(WShared<T, mtx_t>& cpy): mtx(&cpy.mtx), t(&cpy.t){}
  WOrg(T& pt, mtx_t* pmtx): mtx(pmtx), t(pt){}
  template <typename,typename> friend class WOrgFabric;
public:
  WOrg(const WOrg<T,mtx_t>& cpy): mtx(cpy.mtx), t(cpy.t){}
public:
  T&          acquire(){  mtx->lock(); return t;  }
  void        release(){  mtx->unlock(); }
};

template <class T, class mtx_t>
class WOrgFabric: public WShared<T, mtx_t>
{
public:
  WOrgFabric(): WShared<T,mtx_t>(){}
  WOrgFabric(const T& t): WShared<T,mtx_t>(t){}
public:
  typedef     WOrg<T, mtx_t>        WOrg_t;
  typedef     WShared<T, mtx_t>     WShared_t;
protected:
  WOrgFabric(const WOrgFabric<T, mtx_t>& cpy);
public:
//  WOrg<T, mtx_t>        get(){  return WOrg<T, mtx_t>((WShared<T,mtx_t>)*this);  }
  WOrg<T, mtx_t>        get(){  return WOrg<T, mtx_t>(this->t, &this->mtx);  }
  WShared<T, mtx_t>&    getMain(){  return *this;  }
};

#endif
