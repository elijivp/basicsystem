#ifndef BSREGRAPHER_H
#define BSREGRAPHER_H

#include <memory.h>
#include <math.h>

template <int MAXLEN=4096>
class _BSRegBase
{
protected:
  float   m_xbnds[2];
  float   m_origin_x[MAXLEN+1];
  float   m_origin_y[MAXLEN+1];
  int     m_origincount;
  bool    m_reinterp_on_next;
  float   m_view[MAXLEN];
  int     m_viewlen;
public:
  enum { TOTAL=MAXLEN };
public:
  _BSRegBase(float xLB, float xHB, int startviewlen): m_origincount(0), m_viewlen(startviewlen)
  {
    memset(m_view, 0, sizeof(m_view));
    setRange(xLB, xHB);
  }
  _BSRegBase(): m_origincount(0), m_viewlen(0)
  {
    memset(m_view, 0, sizeof(m_view));
    setRange(0, 1);
  }
  unsigned int  limit() const { return MAXLEN; }
  void    setTableXY(const float pairs[][2], int count)
  {
    m_origincount = count;
    for (int i=0; i<count; i++)
    {
      m_origin_x[i] = pairs[i][0];
      m_origin_y[i] = pairs[i][1];
    }
    m_reinterp_on_next = true;
  }
  void    setTableYX(const float pairs[][2], int count)
  {
    m_origincount = count;
    for (int i=0; i<count; i++)
    {
      m_origin_x[i] = pairs[i][1];
      m_origin_y[i] = pairs[i][0];
    }
    m_reinterp_on_next = true;
  }
  void    setTableXY(float line_x[], float line_y[], int count)
  {
    m_origincount = count;
    for (int i=0; i<count; i++)
    {
      m_origin_x[i] = line_x[i];
      m_origin_y[i] = line_y[i];
    }
    m_reinterp_on_next = true;
  }
  void    tableBegin(){ m_origincount = 0; m_reinterp_on_next = true; }
  void    tableAppendRisky(float x, float y)
  {
    m_origin_x[m_origincount] = x;
    m_origin_y[m_origincount] = y;
    m_origincount += 1;
    m_reinterp_on_next = true;
  }
  bool    tableAppend(float x, float y)
  {
    if (m_origincount >= MAXLEN)
      return false;
    tableAppendRisky(x,y);
    return true;
  }
  bool    tableAppendNodup(float x, float y)
  {
    if (m_origincount > 0 && m_origin_x[m_origincount-1] == x)
      return false;
    return tableAppend(x, y);
  }
public:
  void    setRange(float xLB, float xHB)
  {
    m_xbnds[0] = xLB;
    m_xbnds[1] = xHB;
    m_reinterp_on_next = true;
  }
  void    setLength(int viewlen)
  {
    if (m_viewlen != viewlen)
    {
      m_viewlen = viewlen;
      m_reinterp_on_next = true;
    }
  }
};

enum  REGRAPHER_FILLER { RGF_ZEROES, RGF_NANS, RGF_CLOSEST };

template <int MAXLEN=4096>
class BSRegrapher: public _BSRegBase<MAXLEN>
{
  using _BSRegBase<MAXLEN>::m_xbnds;
  using _BSRegBase<MAXLEN>::m_reinterp_on_next;
  using _BSRegBase<MAXLEN>::m_origin_x;
  using _BSRegBase<MAXLEN>::m_origin_y;
  using _BSRegBase<MAXLEN>::m_origincount;
  using _BSRegBase<MAXLEN>::m_view;
  using _BSRegBase<MAXLEN>::m_viewlen;
  REGRAPHER_FILLER    m_fill_l, m_fill_h;
public:
  BSRegrapher(float xLB, float xHB, int startviewlen, REGRAPHER_FILLER fill_l=RGF_CLOSEST
                                                    , REGRAPHER_FILLER fill_h=RGF_CLOSEST): 
    _BSRegBase<MAXLEN>(xLB, xHB, startviewlen), m_fill_l(fill_l), m_fill_h(fill_h)
  {
  }
public:
  float*  data(int viewlen)
  {
    _BSRegBase<MAXLEN>::setLength(viewlen);
    return data();
  }
  float*  data()
  {
    if (m_reinterp_on_next)
    {
      if (m_viewlen > 0)
      {
        if (m_origincount > 0)
        {
          int originaddit = 0;
          if (m_origin_x[m_origincount-1] < m_xbnds[1])
          {
            m_origin_x[m_origincount] = m_xbnds[1];
            m_origin_y[m_origincount] = m_fill_h == RGF_NANS ? NAN : m_fill_h == RGF_ZEROES ? 0.0f : m_origin_y[m_origincount-1];
            originaddit = 1;
          }
          
          float c_k = 1.0f/(m_xbnds[1] - m_xbnds[0]);
          int   ci = -1, ca = -1;
          float cy = m_fill_l == RGF_NANS ? NAN : m_fill_l == RGF_ZEROES ? 0.0f : m_origin_y[0];
          for (int i=0; i<m_origincount + originaddit; i++)
          {
//            int ri = round((m_origin_x[i] - m_xbnds[0])*c_k*m_viewlen);     ???????????
            int ri = round((m_origin_x[i] - m_xbnds[0])*c_k*(m_viewlen-1));
            if (ri < 0 || ci >= ri) continue;
            if (ri > m_viewlen-1) ri = m_viewlen-1;
            
            for (int j=ci+1; j<=ri+ca; j++)
              m_view[j] = cy + (m_origin_y[i] - cy)*(j-(ci+1))/float(ri-(ci+1));
            cy = m_origin_y[i];
            ci = ri+ca;
            ca = 0;
          }
        }
        else
        {
          if (m_fill_l == RGF_NANS)
            for (int i=0; i<m_viewlen; i++)
              m_view[i] = NAN;
          else if (m_fill_l == RGF_CLOSEST || m_fill_l == RGF_ZEROES)
            memset(m_view, 0, m_viewlen*sizeof(float));
        }
      }
      m_reinterp_on_next = false;
    }
    return m_view;
  }
};



template <int MAXLEN=4096>
class BSRedotter: public _BSRegBase<MAXLEN>
{
  using _BSRegBase<MAXLEN>::m_xbnds;
  using _BSRegBase<MAXLEN>::m_reinterp_on_next;
  using _BSRegBase<MAXLEN>::m_origin_x;
  using _BSRegBase<MAXLEN>::m_origin_y;
  using _BSRegBase<MAXLEN>::m_origincount;
  using _BSRegBase<MAXLEN>::m_view;
  using _BSRegBase<MAXLEN>::m_viewlen;
  float              m_fillvalue;
public:
  BSRedotter(float xLB, float xHB, int startviewlen, float fillvalue=NAN): 
    _BSRegBase<MAXLEN>(xLB, xHB, startviewlen), m_fillvalue(fillvalue) {}
  BSRedotter(): _BSRegBase<MAXLEN>(), m_fillvalue(NAN) {}
  void  setFillValue(float value){ m_fillvalue = value; }
public:
  float*  data(int viewlen)
  {
    _BSRegBase<MAXLEN>::setLength(viewlen);
    return data();
  }
  float*  data()
  {
    if (m_reinterp_on_next)
    {
      if (m_viewlen > 0)
      {
        for (int i=0; i<m_viewlen; i++)
          m_view[i] = m_fillvalue;
        
        float c_k = 1.0f/(m_xbnds[1] - m_xbnds[0]);
        for (int i=0; i<m_origincount; i++)
        {
          int ri = round((m_origin_x[i] - m_xbnds[0])*c_k*(m_viewlen-1));
          if (ri < 0 || ri > m_viewlen-1) continue;
          m_view[ri] = m_origin_y[i];
        }
      }
      m_reinterp_on_next = false;
    }
    return m_view;
  }
};

#endif // BSREGRAPHER_H
