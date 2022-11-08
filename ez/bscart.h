#ifndef BSCART_H
#define BSCART_H

template <typename DATA_TYPE, class MARKER_TYPE>
class BSStorerSequenced
{
public:
  enum { FIELDS=2, PF=1 };
  typedef DATA_TYPE   data_t;
  typedef MARKER_TYPE marker_t;
  struct   goods_t
  {
    DATA_TYPE    d;
    MARKER_TYPE  m;
  };
  bool                store(const DATA_TYPE& d, const MARKER_TYPE& m, goods_t* ptr){   ptr->d = d; ptr->m = m; return true; }
  const DATA_TYPE&    g2dm(MARKER_TYPE* m, const goods_t* ptr) const { *m = ptr->m; return ptr->d; }
  void        drop(){}
  int         PFfill() const { return 0; }
};

template <typename DATA_TYPE, class MARKER_TYPE>
class BSStorerCollapsed
{
  DATA_TYPE   prevd;
  bool        isfirst;
public:
  enum { FIELDS=4, PF=0 };
  typedef DATA_TYPE   data_t;
  typedef MARKER_TYPE marker_t;
  struct   goods_t
  {
    DATA_TYPE    d;
    MARKER_TYPE  m;
    MARKER_TYPE  mfirst;
    int          count;
  };
  BSStorerCollapsed(): isfirst(true){}
  bool  store(const DATA_TYPE& d, const MARKER_TYPE& m, goods_t* ptr2)
  {
    if (isfirst || prevd != d)
    {
      prevd = d;
      goods_t* ptr = isfirst? &ptr2[0] : &ptr2[1];
      ptr->d = d; ptr->m = m; ptr->mfirst = m; ptr->count = 1;
      bool c_isfirst = !isfirst;
      isfirst = false;
      return c_isfirst;
    }
    ptr2[0].m = m; ptr2[0].count++;
    return false;
  }
  const DATA_TYPE&    g2dm(MARKER_TYPE* m, const goods_t* ptr) const { *m = ptr->m; return ptr->d; }
  void        drop(){ isfirst = true; }
  int         PFfill() const { return isfirst? 0 : 1; }
};


template <typename DATA_TYPE, class MARKER_TYPE>
class BSStorerSimple
{
public:
  enum { FIELDS=1, PF=1 };
  typedef DATA_TYPE   data_t;
  typedef MARKER_TYPE marker_t;
//  typedef DATA_TYPE   goods_t;
  MARKER_TYPE marker;
  struct      goods_t{   DATA_TYPE    d; };
  bool        store(const DATA_TYPE& d, const MARKER_TYPE& m, goods_t* ptr){   ptr->d = d; marker = m; return true; }
  const DATA_TYPE&  g2dm(MARKER_TYPE* m, const goods_t* ptr) const { *m = marker; return ptr->d; }
  void        drop(){}
  int         PFfill() const { return 0; }
};

template <typename DATA_TYPE>
class BSStorerSimple<DATA_TYPE, void>
{
public:
  enum { FIELDS=1, PF=1 };
  typedef DATA_TYPE   data_t;
  typedef void*       marker_t;
  struct      goods_t{   DATA_TYPE    d; };
  bool        store(const DATA_TYPE& d, void*, goods_t* ptr){   ptr->d = d; return true; }
  const DATA_TYPE&  g2dm(void*, const goods_t* ptr) const { return ptr->d; }
  void        drop(){}
  int         PFfill() const { return 0; }
};


template <int N, class STORER, bool rearranged>
class BSCart;


template <int N, class STORER>
class BSCart<N, STORER, true>
{
public:
  typedef typename STORER::data_t   data_t;
  typedef typename STORER::marker_t marker_t;
  typedef typename STORER::data_t   targetelemental_t;
  typedef typename STORER::goods_t  goods_t;
  static const int  TOTAL = N;
  static const int  FIELDS = STORER::FIELDS;
  static const int  REARRANGED = 1;
private:
  goods_t  m_goods[N+1]; //+1 for PF0
  int      m_pos;
  bool     m_full;
  int      irotate(int i) const { int idx = m_pos - STORER::PF - i; return idx >= 0? idx : N+idx; }
  STORER   m_storer;
public:
  BSCart(): m_pos(0), m_full(false)
  {
    for (int i=0; i<N; i++)
      m_goods[i] = goods_t{};
  }
  void      put(const data_t& v, const marker_t& m)
  {
    if (m_storer.store(v, m, &m_goods[m_pos]) == true)
      if (++m_pos == N)
      {
        if (STORER::PF == 0)  m_goods[0] = m_goods[N];  // El kostillo turnaround
        m_pos = 0;
        m_full = true;
      }
  }
  const data_t&   get(int i) const { return m_goods[irotate(i)].d; }
//  data_t  get(int i, marker_t* m) const { const goods_t& g = m_goods[irotate(i)];  *m = g.m; return g.d; }
  const data_t&   get(int i, marker_t* m) const {  return m_storer.g2dm(m, &m_goods[irotate(i)]); }
  const goods_t&  good(int i) const { return m_goods[irotate(i)]; }
  unsigned int count() const { return m_full? N : m_pos + m_storer.PFfill(); }
  bool  filled() const { return m_full; }
  void  clear(){  m_pos = 0;  m_full = false; }
public:
  void      drop()
  {
    goods_t fv = m_goods[m_pos];
    for (int i=0; i<N; i++)
      m_goods[i] = fv;
    m_pos = 0;
    m_full = false;
    
    m_storer.drop();
  }
};

class BSCartVoid
{
public:
  static const int  TOTAL = 0;
  void      drop(){}
  unsigned int count() const { return 0; }
  bool      filled() const { return false; }
};

template <class STORER>
class BSCart<0, STORER, true>: public BSCartVoid
{
public:
  typedef typename STORER::data_t   data_t;
  typedef typename STORER::marker_t marker_t;
  typedef typename STORER::data_t   targetelemental_t;
  typedef typename STORER::goods_t  goods_t;
  static const int  TOTAL = 0;
  static const int  FIELDS = STORER::FIELDS;
  static const int  REARRANGED = 1;
public:
  void              put(const data_t&, const marker_t&){}
  const data_t&     get(int) const { return data_t{}; }
  const data_t&     get(int, marker_t*) const { return data_t{}; }
  void*             good(int) const { return nullptr; }
//public:
//  typedef void* data_t;
//  typedef void* marker_t;
//  static const int  TOTAL = 0;
};





template <typename datatype, int MAXCOUNT>
class BSTrivialCart
{
public:
  static const int    TOTAL = MAXCOUNT;
  typedef datatype    data_t;
  typedef void        marker_t;
//  struct goods_t{}; 
  typedef datatype    goods_t;  // ! no .d field
  typedef datatype    targetelemental_t;
  static const int    FIELDS = 1;
  static const int    REARRANGED = 0;
protected:
  goods_t   m_goods[TOTAL];
public:
  BSTrivialCart(){}
//  void      put(const data_t&, const void*){}   put method is locked
  void      putRaw(const data_t* pdata, int count=TOTAL){ for (int i=0; i<count; i++) m_goods[i] = pdata[i]; }
  const data_t&   get(int i) const { return m_goods[i]; }
  const data_t&   get(int i, marker_t*) const { return m_goods[i]; }
  const goods_t&  good(int i) const { return m_goods[i]; }
  void            drop(){}
  unsigned int    count() const { return TOTAL; }
  bool            filled() const { return true; }
  void            clear(){}
  
  data_t*   dataRaw() { return m_goods; }
};

template <typename datatype, int MAXCOUNT>
class BSTrivialCartLink
{
public:
  static const int    TOTAL = MAXCOUNT;
  typedef datatype    data_t;
  typedef void        marker_t;
//  struct goods_t{}; 
  typedef datatype    goods_t;  // ! no .d field
  typedef datatype    targetelemental_t;
  static const int    FIELDS = 1;
  static const int    REARRANGED = 0;
protected:
  data_t*   pData;
public:
  BSTrivialCartLink(data_t*  pdata): pData(pdata){}
//  void      put(const data_t&, const void*){}   put method is locked
  const data_t&   get(int i) const { return pData[i]; }
  const data_t&   get(int i, marker_t*) const { return pData[i]; }
  const goods_t&  good(int i) const { return pData[i]; }
  void            drop(){}
  unsigned int    count() const { return TOTAL; }
  bool            filled() const { return true; }
  
  data_t*   dataRaw() { return pData; }
};




template <int N, class STORER>
class BSCart<N, STORER, false>    /// not rearranged, no irotate
{
public:
  typedef typename STORER::data_t   data_t;
  typedef typename STORER::marker_t marker_t;
  typedef typename STORER::data_t   targetelemental_t;
  typedef typename STORER::goods_t  goods_t;
  static const int  TOTAL = N;
  static const int  FIELDS = STORER::FIELDS;
  static const int  REARRANGED = 0;
private:
  goods_t   m_goods[N+1]; //+1 for PF0
  STORER    m_storer;
  int       m_count;
public:
  BSCart(): m_count(0){ for (int i=0; i<TOTAL; i++) m_goods[i] = goods_t{}; }
//  void      put(const data_t&, const void*){}   put method is locked
  
  void      setCount(int count){ m_count = count; }
  void      set(int idx, const data_t& v, const marker_t& m){ m_storer.store(v, m, &m_goods[idx]); }
  
  void      putRaw(const data_t* pdata, int count=TOTAL){ for (int i=0; i<count; i++) m_goods[i].d = pdata[i]; m_count = count; }
  const data_t&     get(int i) const { return m_goods[i]; }
  const data_t&     get(int i, marker_t*) const { return m_goods[i]; }
  const goods_t&    good(int i) const { return m_goods[i]; }
  void              drop(){ for (int i=0; i<TOTAL; i++) m_goods[i] = goods_t{}; m_count = 0; }
  unsigned int      count() const { return m_count; }
  bool              filled() const { return m_count == TOTAL; }
  void              clear(){  m_count = 0; }
public:
  const goods_t*    dataRaw() const { return m_goods; }
  goods_t* dataRaw() { return m_goods; }
};



/******************************************************************************************************************/


template <class CartClass, typename T = typename CartClass::targetelemental_t, bool rearranged=CartClass::REARRANGED>
class BSForklift{};

template <class CartClass, typename F>
class BSForkBase
{
public:
  typedef F         fork_t;
protected:
  CartClass*        pCart;
  fork_t            m_data;
public:
  static const int  TOTAL = CartClass::TOTAL;
public:
  BSForkBase(CartClass* pcart): pCart(pcart) {}
  void  setCart(CartClass* pcart){ pCart = pcart; }
  unsigned int count() const { return pCart->count(); }
  void  drop(){   pCart->drop();  }
};

template <class CartClass, typename T>
class BSForklift<CartClass, T, true>: public BSForkBase<CartClass, T [CartClass::TOTAL]>
{
  typedef BSForkBase<CartClass, T [CartClass::TOTAL]>  halfcrtp_t;
public:
  typedef T forkdata_t;

  BSForklift(CartClass* pcart): halfcrtp_t(pcart){}
  void  checkout()
  {
    for (int i=0; i<CartClass::TOTAL; i++)
      halfcrtp_t::m_data[i] = halfcrtp_t::pCart->get(i);
  }
  const forkdata_t*  dataRaw() const { return halfcrtp_t::m_data; }
  forkdata_t*  dataRaw() { return halfcrtp_t::m_data; }
};


/***/

  template <class CartClass>
  class BSForklift<CartClass, void, true>
  {
  public:
    typedef void*   forkdata_t;
    
    BSForklift(CartClass*){}
    void  checkout(){}
    
    typename CartClass::data_t*   dataRaw() const { return nullptr; }
  public:
    unsigned int count() const { return 0; }
    void  drop(){}
  };

/***/
  
    template <class CartClass>
    class BSForklift<CartClass, typename CartClass::goods_t, true>: public BSForkBase<CartClass, typename CartClass::goods_t [CartClass::TOTAL]>
    {
      typedef BSForkBase<CartClass, typename CartClass::goods_t [CartClass::TOTAL]>  halfcrtp_t;
    public:
      typedef typename CartClass::goods_t   forkdata_t;
      
      BSForklift(CartClass* pcart): halfcrtp_t(pcart){}
      void  checkout()
      {
        for (int i=0; i<CartClass::TOTAL; i++)
          halfcrtp_t::m_data[i] = halfcrtp_t::pCart->good(i);
      }
      const forkdata_t*  dataRaw() const {  return halfcrtp_t::m_data; }
      forkdata_t*  dataRaw() { return halfcrtp_t::m_data; }
    };
    
    
    template <class CC>
    struct goods_t
    {
      typename CC::data_t    d[CC::TOTAL];
      typename CC::marker_t  m[CC::TOTAL];
    };
    
    template <class CartClass>
    class BSForklift<CartClass, goods_t<CartClass>, true>: public BSForkBase<CartClass, goods_t<CartClass> >
    {
      typedef BSForkBase<CartClass, goods_t<CartClass> >  halfcrtp_t;
    public:
      typedef typename halfcrtp_t::fork_t   forkdata_t;
      
      BSForklift(CartClass* pcart): halfcrtp_t(pcart){}
      void  checkout()
      {
        for (int i=0; i<CartClass::TOTAL; i++)
          halfcrtp_t::m_data.d[i] = halfcrtp_t::pCart->get(i, &halfcrtp_t::m_data.m[i]);
      }
      const forkdata_t*  dataRaw() const {  return &(halfcrtp_t::m_data); }
      forkdata_t*  dataRaw() { return &(halfcrtp_t::m_data); }
    };

/***/
    

    
/*
  template <class CartClass>
  class BSForklift<CartClass, typename CartClass::data_t, false>: public BSForkBase<CartClass, typename CartClass::data_t [CartClass::TOTAL]>
  {
    typedef BSForkBase<CartClass, typename CartClass::data_t [CartClass::TOTAL]>  halfcrtp_t;
  public:
    typedef typename CartClass::data_t forkdata_t;
    BSForklift(CartClass* pcart): halfcrtp_t(pcart){}
    void  checkout() const {}
    const forkdata_t*  dataRaw() const { return halfcrtp_t::m_data; }
  };
*/
    
  template <class CartClass>
  class BSForklift<CartClass, typename CartClass::data_t, false>
  {
//    typedef BSForkBase<CartClass, typename CartClass::data_t [CartClass::TOTAL]>  halfcrtp_t;
  public:
    typedef typename CartClass::data_t* fork_t;
  protected:
    CartClass*        pCart;
  public:
    static const int  TOTAL = CartClass::TOTAL;
  public:
    BSForklift(CartClass* pcart): pCart(pcart) {}
    void  setCart(CartClass* pcart){ pCart = pcart; }
    unsigned int count() const { return pCart->count(); }
    void  drop(){   pCart->drop();  }
  public:
    typedef typename CartClass::data_t forkdata_t;
    void  checkout() const {}
    const forkdata_t*  dataRaw() const { return (const forkdata_t*)pCart->dataRaw(); }
    forkdata_t*  dataRaw() { return (forkdata_t*)pCart->dataRaw(); }
  };
  
//  template <class CartClass, typename F>
//  class BSForkBase
//  {
//  public:
//    typedef F         fork_t;
//  protected:
//    CartClass*        pCart;
//    fork_t            m_data;
//  public:
//    static const int  TOTAL = CartClass::TOTAL;
//  public:
//    BSForkBase(CartClass* pcart): pCart(pcart) {}
//    void  setCart(CartClass* pcart){ pCart = pcart; }
//    unsigned int count() const { return pCart->count(); }
//    void  drop(){   pCart->drop();  }
//  };
  
  
  
  
  

//template <typename T>
//class BSForklift<BSCartVoid*, T>
//{
//public:
//  BSForklift(const BSCartVoid*){}
//  void  drop(){}
//  void  checkout(){ qDebug()<<"DVA"; }
  
//  typedef T forkdata_t;
//  const forkdata_t*  dataRaw() const { return nullptr; }
//};


//template <>
//class BSForklift<BSCartVoid*, void>
//{
//public:
//  BSForklift(const BSCartVoid*){}
//  void  drop(){}
  
//  void  checkout(){ qDebug()<<"ADIN"; }
  
//  typedef void*   forkdata_t;
//  forkdata_t  dataRaw() const { return nullptr; }
//};


#endif // BSCART_H
