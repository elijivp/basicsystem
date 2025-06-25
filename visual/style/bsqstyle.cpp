#include "bsqstylegen.h"

#include <QHash>
#include <QDebug>

//#define SSNL
#define SSNL "\n"

struct  modder_t
{
  int       code;
  QString   snip_size;
  QString   snip_font;
};

static bool append_font(const bss_snippet_font_t& snip, QString* result)
{
  int len_before = result->length();
  if (snip.ffamily.isEmpty() == false)
    result->append(QString("font-family: %1; ").arg(snip.ffamily));
  if (snip.fsize)
    result->append(QString("font-size: %1px; ").arg(snip.fsize));
  if (snip.fweight)
    result->append(QString("font-weight: %1; ").arg(snip.fweight));
  return result->length() != len_before;
}

static bool append_size(const bss_snippet_size_t& snip, QString* result)
{
  int len_before = result->length();
  static const char* sizeprefs[] = {  "min-width", "max-width", "min-height", "max-height"  };
  for (int i=0; i<4; i++)
    if (snip.limits[i] >= 0)
      result->append(QString("%1: %2px; ").arg(sizeprefs[i]).arg(snip.limits[i]));
  return result->length() != len_before;
}

static bool append_snippet(const bss_snippet_t& snip, const sscolorset_t& cs, QString* result)
{
  if (snip.code.isEmpty())
    return false;
  
  if (snip.funcscount == 0)
    result->append(snip.code);
  else if (snip.funcscount == 1)
    result->append(snip.code.arg(snip.funcs[0](cs), SSFMT));
  else if (snip.funcscount == 2)
    result->append(snip.code.arg(snip.funcs[0](cs), SSFMT).arg(snip.funcs[1](cs), SSFMT));
  else if (snip.funcscount == 3)
    result->append(snip.code.arg(snip.funcs[0](cs), SSFMT).arg(snip.funcs[1](cs), SSFMT).arg(snip.funcs[2](cs), SSFMT));
  else if (snip.funcscount == 4)
    result->append(snip.code.arg(snip.funcs[0](cs), SSFMT).arg(snip.funcs[1](cs), SSFMT).arg(snip.funcs[2](cs), SSFMT).arg(snip.funcs[3](cs), SSFMT));
  else if (snip.funcscount == 5)
    result->append(snip.code.arg(snip.funcs[0](cs), SSFMT).arg(snip.funcs[1](cs), SSFMT).arg(snip.funcs[2](cs), SSFMT).arg(snip.funcs[3](cs), SSFMT)
      .arg(snip.funcs[4](cs), SSFMT));
  else if (snip.funcscount == 6)
    result->append(snip.code.arg(snip.funcs[0](cs), SSFMT).arg(snip.funcs[1](cs), SSFMT).arg(snip.funcs[2](cs), SSFMT).arg(snip.funcs[3](cs), SSFMT)
      .arg(snip.funcs[4](cs), SSFMT).arg(snip.funcs[5](cs), SSFMT));
  else if (snip.funcscount == 7)
    result->append(snip.code.arg(snip.funcs[0](cs), SSFMT).arg(snip.funcs[1](cs), SSFMT).arg(snip.funcs[2](cs), SSFMT).arg(snip.funcs[3](cs), SSFMT)
      .arg(snip.funcs[4](cs), SSFMT).arg(snip.funcs[5](cs), SSFMT).arg(snip.funcs[6](cs), SSFMT));
  else if (snip.funcscount == 8)
    result->append(snip.code.arg(snip.funcs[0](cs), SSFMT).arg(snip.funcs[1](cs), SSFMT).arg(snip.funcs[2](cs), SSFMT).arg(snip.funcs[3](cs), SSFMT)
      .arg(snip.funcs[4](cs), SSFMT).arg(snip.funcs[5](cs), SSFMT).arg(snip.funcs[6](cs), SSFMT).arg(snip.funcs[7](cs), SSFMT));
  return true;
}


struct bss_antisnippetron_t
{
  QString   font;
  QString   size;
  QString   snipexplicit;
  QString   margin;
  QString   padding;
  QString   border;
  bss_antisnippetron_t(
      const QString& _font=QString(), 
      const QString& _size=QString(), 
      const QString& _snipexplicit=QString(), 
      const QString& _margin=QString(), 
      const QString& _padding=QString(), 
      const QString& _border=QString()): font(_font), size(_size), snipexplicit(_snipexplicit), margin(_margin), padding(_padding), border(_border){}
};

static bool test_snippetron(const bss_snippetron_t& snippetron)
{
  return !isEmpty(snippetron.font) || !isEmpty(snippetron.snipexplicit) || snippetron.margin.sideuse || snippetron.padding.sideuse || !isEmpty(snippetron.border);
}

static void append_select(QString* result, const QString& sm, const QString& ss)
{
  if (!sm.isEmpty())
    result->append(sm);
  else if (!ss.isEmpty())
    result->append(ss);
}

enum {  AP_FORCED_BAN_EXPLICIT=0x1,
        AP_FORCED_INVERT_COVERS=0x2 
     };

static bool append_snippetron(const bss_snippetron_t& snippetron, const bss_antisnippetron_t& antisnippetron, const sscolorset_t& cs, 
                                QString* result, int flags)
{
  int len_before = result->length();
  if (append_font(snippetron.font, result) == false)
    if (!antisnippetron.font.isEmpty())
      result->append(antisnippetron.font);
  if (append_size(snippetron.size, result) == false)
    if (!antisnippetron.size.isEmpty())
      result->append(antisnippetron.size);
  if ((flags & AP_FORCED_BAN_EXPLICIT) == 0)
  {
    if (append_snippet(snippetron.snipexplicit, cs, result) == false)
      if (!antisnippetron.snipexplicit.isEmpty())
        result->append(antisnippetron.snipexplicit);
  }
  
  
  QString result_margin, result_padding;
  
  bool side_locker[] = { false, false, false, false };
  if (snippetron.autorot.aura != 0)
  {
    static const int sp_origin[] = { 0, 1, 2, 3 };
    static const int sp_inv[] = { 2, 3, 0, 1 };
    const int* sp = flags & AP_FORCED_INVERT_COVERS ? sp_inv : sp_origin;
    for (int i=0; i<4; i++)
      if (snippetron.autorot.aura & 1<<i)
        side_locker[sp[i]] = true;
  }

  
  static const char*  side[] = {  "left", "top", "right", "bottom"  };
  for (int i=0; i<4; i++)
  {
    if ((snippetron.margin.sideuse & 1<<i) == 0)
      continue;
    result_margin += QString("margin-%1: %2px; ").arg(side[i]).arg(snippetron.margin.sideaddix[i]);
  }
  append_select(result, result_margin, antisnippetron.margin);
  
  for (int i=0; i<4; i++)
  {
    if ((snippetron.padding.sideuse & 1<<i) == 0)
      continue;
    result_padding += QString("padding-%1: %2px; ").arg(side[i]).arg(snippetron.padding.sideaddix[i]);
  }
  append_select(result, result_padding, antisnippetron.padding);
  
  
  if (snippetron.border.sideuse)
  {
    if (snippetron.border.sideuse & bss_snippet_border_t::SU_LOOKS_LIKE_SAME && snippetron.autorot.aura == 0)
    {
      if (snippetron.border.sidelen[0] == 0)
        result->append(QString("border: none; "));
      else
      {
        result->append(QString("border: %1px solid ").arg(snippetron.border.sidelen[0]));
        append_snippet(snippetron.border.snippet[0], cs, result);
        result->append("; ");
      }
    }
    else
    {
      for (int i=0; i<4; i++)
      {
        if ((snippetron.border.sideuse & 1<<i) == 0)
          continue;
        if (snippetron.border.sidelen[i] == 0 || side_locker[i])
          result->append(QString("\n  border-%1: none; ").arg(side[i]));
        else
        {
          result->append(QString("\n  border-%1: %2px solid ").arg(side[i]).arg(snippetron.border.sidelen[i]));
          append_snippet(snippetron.border.snippet[i], cs, result);
          result->append("; "); 
        }
      }
    }
    
    if (snippetron.border.sideuse & bss_snippet_border_t::SU_RADIUS)
      result->append(QString("border-radius: %1px; ").arg(snippetron.border.radlen));
  }
  else if (!antisnippetron.border.isEmpty())
  {
    result->append(antisnippetron.border);
  }
  
//  static const int sp_origin[] = { 0, 1, 2, 3 };
//  static const int sp_inv[] = { 2, 3, 0, 1 };
//  static const int sp_inv_horz[] = { 2, 1, 0, 3 };
//  static const int sp_inv_vert[] = { 0, 3, 2, 1 };
//  const int* sp = sp_origin;
//  if ((flags & AP_FORCED_INVERT_COVERS) || ((snippetron.autorot.rotate & bss_snippet_tricks_t::ROT_HORZ) && 
//                                          (snippetron.autorot.rotate & bss_snippet_tricks_t::ROT_VERT)) )
//    sp = sp_inv;
//  else if (snippetron.autorot.rotate & bss_snippet_tricks_t::ROT_HORZ)
//    sp = sp_inv_horz;
//  else if (snippetron.autorot.rotate & bss_snippet_tricks_t::ROT_VERT)
//    sp = sp_inv_vert;
  
  
//  static const char*  side[] = {  "left", "top", "right", "bottom"  };
//  for (int i=0; i<4; i++)
//  {
//    if ((snippetron.margin.sideuse & 1<<i) == 0)
//      continue;
//    int i1 = sp[i];
//    result_margin += QString("margin-%1: %2px; ").arg(side[i1]).arg(snippetron.margin.sideaddix[i1]);
//  }
//  append_select(result, result_margin, antisnippetron.margin);
  
//  for (int i=0; i<4; i++)
//  {
//    if ((snippetron.padding.sideuse & 1<<i) == 0)
//      continue;
//    int i1 = sp[i];
//    result_padding += QString("padding-%1: %2px; ").arg(side[i1]).arg(snippetron.padding.sideaddix[i1]);
//  }
//  append_select(result, result_padding, antisnippetron.padding);
  
  
//  if (snippetron.border.sideuse)
//  {
//    if (snippetron.border.sideuse & bss_snippet_border_t::SU_LOOKS_LIKE_SAME)
//    {
//      if (snippetron.border.sidelen[0] == 0)
//        result->append(QString("border: none; "));
//      else
//      {
//        result->append(QString("border: %1px solid ").arg(snippetron.border.sidelen[0]));
//        append_snippet(snippetron.border.snippet[0], cs, result);
//        result->append("; ");
//      }
//    }
//    else
//    {
//      for (int i=0; i<4; i++)
//      {
//        if ((snippetron.border.sideuse & 1<<i) == 0)
//          continue;
//        int i1 = sp[i];
//        if (snippetron.border.sidelen[i1] == 0)
//          result->append(QString("\n  border-%1: none; ").arg(side[i1]));
//        else
//        {
//          result->append(QString("\n  border-%1: %2px solid ").arg(side[i1]).arg(snippetron.border.sidelen[i1]));
//          append_snippet(snippetron.border.snippet[i1], cs, result);
//          result->append("; "); 
//        }
//      }
//    }
    
//    if (snippetron.border.sideuse & bss_snippet_border_t::SU_RADIUS)
//      result->append(QString("border-radius: %1px; ").arg(snippetron.border.radlen));
//  }
//  else if (!antisnippetron.border.isEmpty())
//  {
//    result->append(antisnippetron.border);
//  }
  return result->length() != len_before;
}

static bool append_snippetron(const bss_snippetron_t& snip, const sscolorset_t& cs, QString* result, int flags=0)
{
  return append_snippetron(snip, bss_antisnippetron_t(), cs, result, flags);
}


struct sscolorset_ex_t: public sscolorset_t
{
  int     direction;
};


class BSStylePrivate
{
public:
  struct ass_ex_t: public BSStyle::ass_t
  {
    sscolorset_ex_t   replica;
  };
  QHash<QString, ass_ex_t>    m_hash;
  colorex_t     clrex;
public:
  int           labelPaddingPG;
  int           implicitFlags;
public:
  BSStyle::SHADOW_DIRECTION   shadowDirectionGeneral;
public:
  sizemods_t    mods_X, mods_L, mods_S;
  modder_t      mms[1+4+8];
  unsigned int  mmscount;   // always >= 1
  
  bss_snippetron_t      snippetron[_DS_COUNT];
  bss_snippet_delim_t   snippetdelim[2][_TTD_COUNT];
public:
  enum  { MAX_ITEM_COUNTS = 32 };
  bss_item_snippetron_t snippetitems[MAX_ITEM_COUNTS];
  unsigned int          snippetitemscount;
public:
  QString           c_current_name;
  ass_ex_t*         c_current_assex;
public:
};


BSStyle::BSStyle()
{
  pImpl = new BSStylePrivate;
  pImpl->implicitFlags = 0;
  pImpl->labelPaddingPG = 32;
  pImpl->shadowDirectionGeneral = BSStyle::SHD_OFF;
  pImpl->mmscount = 0;
  pImpl->snippetitemscount = 0;
}

BSStyle::~BSStyle()
{
  delete pImpl;
}

const BSStyle::ass_t& BSStyle::operator[](const char* name) const
{
//  qDebug()<<name<<"\n\n"<<pImpl->m_hash[name].stylesheet;
  return pImpl->m_hash[name];
}

const sizemods_t& BSStyle::mods_X() const
{
  return pImpl->mods_X;
}

const sizemods_t& BSStyle::mods_L() const
{
  return pImpl->mods_L;
}

const sizemods_t& BSStyle::mods_S() const
{
  return pImpl->mods_S;
}

int BSStyle::label_PG_padding() const
{
  return pImpl->labelPaddingPG;
}




ssrgb_t move_plus(const ssrgb_t& s, unsigned char v)
{
  int mv[] = { 16, 8, 0};
  ssrgb_t result = 0;
  for (int i=0; i<3; i++)
  {
    int c = ((s >> mv[i])&0xFF) + v;
    if (c > 255) c = 255; else if (c < 0) c = 0;
    result += c << mv[i];
  }
  return result; 
}

ssrgb_t move_minus(const ssrgb_t& s, unsigned char v)
{
  int mv[] = { 16, 8, 0};
  ssrgb_t result = 0;
  for (int i=0; i<3; i++)
  {
    int c = ((s >> mv[i])&0xFF) - v;
    if (c > 255) c = 255; else if (c < 0) c = 0;
    result += c << mv[i];
  }
  return result; 
}

ssrgb_t move_none(const ssrgb_t& s, unsigned char){  return s; }

ssrgb_t rgb_highest_to_all(const ssrgb_t& s)
{
  int cmps[] = { int(s >> 16) & 0xFF, int(s >> 8) & 0xFF, int(s) & 0xFF };
  int highest = cmps[0] > cmps[1] ? cmps[0] > cmps[2] ? cmps[0] : cmps[2] :
                cmps[1] > cmps[2] ? cmps[1] : cmps[2];
  return SSRGB(highest, highest, highest);
}

ssrgb_t rgb_lowest_to_all(const ssrgb_t& s)
{
  int cmps[] = { int(s >> 16) & 0xFF, int(s >> 8) & 0xFF, int(s) & 0xFF };
  int lowest = cmps[0] < cmps[1] ? cmps[0] < cmps[2] ? cmps[0] : cmps[2] :
                cmps[1] < cmps[2] ? cmps[1] : cmps[2];
  return SSRGB(lowest, lowest, lowest);
}

ssrgb_t rgb_dyndiap_to_highest(const ssrgb_t& s, float coeff01)
{
  int cmps[] = { int(s >> 16) & 0xFF, int(s >> 8) & 0xFF, int(s) & 0xFF };
//  int h, l;
//  if (cmps[0] > cmps[1]){ h = cmps[0] > cmps[2] ? 0 : 2; l = cmps[1] < cmps[2] ? 1 : 2; }
//  else  { h = cmps[1] > cmps[2] ? 1 : 2; l = cmps[0] < cmps[2] ? 0 : 2; }
//  return SSRGB( int(cmps[0] + (cmps[h] - cmps[0])*coeff01), 
//                int(cmps[1] + (cmps[h] - cmps[1])*coeff01), 
//                int(cmps[2] + (cmps[h] - cmps[2])*coeff01));
  int h;
  if (cmps[0] > cmps[1])  h = cmps[0] > cmps[2] ? 0 : 2;
  else                    h = cmps[1] > cmps[2] ? 1 : 2;
  return SSRGB( int(cmps[0] + (cmps[h] - cmps[0])*coeff01), 
                int(cmps[1] + (cmps[h] - cmps[1])*coeff01), 
                int(cmps[2] + (cmps[h] - cmps[2])*coeff01));
}

ssrgb_t rgb_dyndiap_to_lowest(const ssrgb_t& s, float coeff01)
{
  int cmps[] = { int(s >> 16) & 0xFF, int(s >> 8) & 0xFF, int(s) & 0xFF };
  int l;
  if (cmps[0] < cmps[1])  l = cmps[0] < cmps[2] ? 0 : 2;
  else                    l = cmps[1] < cmps[2] ? 1 : 2;
  return SSRGB( int(cmps[0] + (cmps[0] - cmps[l])*coeff01), 
                int(cmps[1] + (cmps[1] - cmps[l])*coeff01), 
                int(cmps[2] + (cmps[2] - cmps[l])*coeff01));
}

ssrgb_t rgb_limit_up(const ssrgb_t& s, const ssrgb_t& limit)
{
  int cmps[] = { int(s >> 16) & 0xFF, int(s >> 8) & 0xFF, int(s) & 0xFF };
  int cmpl[] = { int(limit >> 16) & 0xFF, int(limit >> 8) & 0xFF, int(limit) & 0xFF };
  for (int i=0; i<3; i++)
    if (cmps[i] > cmpl[i])
      cmps[i] = cmpl[i];
  return SSRGB(cmps[0], cmps[1], cmps[2]);
}

ssrgb_t rgb_limit_down(const ssrgb_t& s, const ssrgb_t& limit)
{
  int cmps[] = { int(s >> 16) & 0xFF, int(s >> 8) & 0xFF, int(s) & 0xFF };
  int cmpl[] = { int(limit >> 16) & 0xFF, int(limit >> 8) & 0xFF, int(limit) & 0xFF };
  for (int i=0; i<3; i++)
    if (cmps[i] < cmpl[i])
      cmps[i] = cmpl[i];
  return SSRGB(cmps[0], cmps[1], cmps[2]);
}

ssrgb_t rgb_add(const ssrgb_t& s, ssrgb_t v)
{
  int vals[] = { int(s) & 0xFF, int(s >> 8) & 0xFF, int(s >> 16) & 0xFF };
  int valv[] = { int(v) & 0xFF, int(v >> 8) & 0xFF, int(v >> 16) & 0xFF };
  unsigned int result = 0;
  for (int i=0; i<3; i++)
  {
    int r = vals[i] + valv[i];
    if (r > 255)  r = 255;  else if (r < 0) r = 0;
    result += r << (8*i);
  }
  return result;
}

ssrgb_t rgb_add(const ssrgb_t& s, ssrgb_t v, ssrgb_t lim)
{
  int vals[] = { int(s) & 0xFF, int(s >> 8) & 0xFF, int(s >> 16) & 0xFF };
  int valv[] = { int(v) & 0xFF, int(v >> 8) & 0xFF, int(v >> 16) & 0xFF };
  int vall[] = { int(lim) & 0xFF, int(lim >> 8) & 0xFF, int(lim>> 16) & 0xFF };
  unsigned int result = 0;
  for (int i=0; i<3; i++)
  {
    int r = vals[i] + valv[i];
    if (r > vall[i])  r = vall[i];  else if (r < 0) r = 0;
    result += r << (8*i);
  }
  return result;
}

ssrgb_t rgb_sub(const ssrgb_t& s, ssrgb_t v)
{
  int vals[] = { int(s) & 0xFF, int(s >> 8) & 0xFF, int(s >> 16) & 0xFF };
  int valv[] = { int(v) & 0xFF, int(v >> 8) & 0xFF, int(v >> 16) & 0xFF };
  unsigned int result = 0;
  for (int i=0; i<3; i++)
  {
    int r = vals[i] - valv[i];
    if (r > 255)  r = 255;  else if (r < 0) r = 0;
    result += r << (8*i);
  }
  return result;
}

ssrgb_t rgb_sub(const ssrgb_t& s, ssrgb_t v, ssrgb_t lim)
{
  int vals[] = { int(s) & 0xFF, int(s >> 8) & 0xFF, int(s >> 16) & 0xFF };
  int valv[] = { int(v) & 0xFF, int(v >> 8) & 0xFF, int(v >> 16) & 0xFF };
  int vall[] = { int(lim) & 0xFF, int(lim >> 8) & 0xFF, int(lim>> 16) & 0xFF };
  unsigned int result = 0;
  for (int i=0; i<3; i++)
  {
    int r = vals[i] - valv[i];
    if (r > 255)  r = 255;  else if (r < vall[i]) r = vall[i];
    result += r << (8*i);
  }
  return result;
}


inline ssrgb_t mvinvert(ssrgb_t v)
{
  int valv[] = { int(v) & 0xFF, int(v >> 8) & 0xFF, int(v >> 16) & 0xFF };
  return (255 - valv[0]) + ((255 - valv[1])<<8) + ((255 - valv[2]) << 16); 
}


inline ssrgb_t mvmanual(int cmpresult[], const int cmptgt[], int v)
{
  {
    int signum=0;
    for (int i=0; i<3; i++)
      signum += cmptgt[i] <= cmpresult[i] ? -1 : 1;
    if (signum > 0)
      v = -v;
  }
  for (int i=0; i<3; i++)
  {
    cmpresult[i] -= v;
    if (cmpresult[i] > 255) cmpresult[i] = 255; else if (cmpresult[i] < 0) cmpresult[i] = 0;
  }
  return (cmpresult[0]<<16) + (cmpresult[1]<<8) + (cmpresult[2]); 
  //return (cmpresult[2]<<16) + (cmpresult[1]<<8) + (cmpresult[0]); 
}


ssrgb_t mvag(const sscolorset_t& sc, const ssrgb_t& s, unsigned char v)
{
  int cmps[] = { int(s >> 16) & 0xFF, int(s >> 8) & 0xFF, int(s) & 0xFF };
  int cmpag[] = { int(sc.ag >> 16) & 0xFF, int(sc.ag >> 8) & 0xFF, int(sc.ag) & 0xFF };
  return mvmanual(cmps, cmpag, v);
}

ssrgb_t mvfg(const sscolorset_t& sc, const ssrgb_t& s, unsigned char v)
{
  int cmps[] = { int(s >> 16) & 0xFF, int(s >> 8) & 0xFF, int(s) & 0xFF };
  int cmpfg[] = { int(sc.fg >> 16) & 0xFF, int(sc.fg >> 8) & 0xFF, int(sc.fg) & 0xFF };
  return mvmanual(cmps, cmpfg, v);
}

inline ssrgb_t mvsign_friend(const ssrgb_t& s, unsigned int vvv, int signum)
{  
  int ss[] = { int(s >> 16) & 0xFF, int(s >> 8) & 0xFF, int(s) & 0xFF };
  int hr[] = { int(vvv >> 16) & 0xFF, int(vvv >> 8) & 0xFF, int(vvv) & 0xFF };
  int hrmax = hr[0] > hr[1] ? hr[0] > hr[2] ? hr[0] : hr[2] :
              hr[1] > hr[2] ? hr[1] : hr[2];
  int ssmin = ss[0] < ss[1] ? ss[0] < ss[2] ? ss[0] : ss[2] :
              ss[1] < ss[2] ? ss[1] : ss[2];
  if (signum < 0)
    ssmin = ssmin*0.8f > 200.0f? 200 : int(ssmin*0.8f);
  if (ssmin + hrmax > 255)
    ssmin -= ssmin + hrmax - 255;
  
  for (int i=0; i<3; i++)
    hr[i] = ssmin + hr[i];
  return (hr[0]<<16) + (hr[1]<<8) + (hr[2]);
}

static QString style_addBase(const sscolorset_ex_t& cs, const colorex_t& /*clrex*/, const modder_t mms[], unsigned int mmscount, const bss_snippetron_t snips[], bool usesnips = true)
{
  QString result;
  
  result += QString(
    "QWidget { background-color: #%1; color: #%2; } " SSNL
    "QWidget:disabled { font-weight: bold; color: #%3; }" SSNL
    "QWidget { selection-background-color: #%1 }" SSNL
#if 1
    "QWidget { selection-color: #%2 }" SSNL   // FOCUS /*selection-color: blue;  TEXT!!*/ 
#endif
              ).arg(cs.bg,SSFMT).arg(cs.fg,SSFMT).arg(cs.fg_shadow,SSFMT);
  
  
  if (usesnips)
  {
    QString snipcode;
    snipcode.clear();
    if (append_snippetron(snips[ANY_LABEL], cs, &snipcode))
      result += QString("QLabel { %1; }" SSNL).arg(snipcode);
    snipcode.clear();
    if (append_snippetron(snips[ANY_PUSHBUTTON], cs, &snipcode))
      result += QString("QPushButton { %1; }" SSNL).arg(snipcode);
    snipcode.clear();
    if (append_snippetron(snips[ANY_PUSHBUTTON_CHECKED], cs, &snipcode))
      result += QString("QPushButton:checked { %1; }" SSNL).arg(snipcode);
    snipcode.clear();
    if (append_snippetron(snips[ANY_PUSHBUTTON_PRESSING], cs, &snipcode))
      result += QString("QPushButton:pressed { %1; }" SSNL).arg(snipcode);
    snipcode.clear();
    if (append_snippetron(snips[ANY_PUSHBUTTON_FLAT], cs, &snipcode))
      result += QString("QPushButton:flat { %1; }" SSNL).arg(snipcode);
    else
      result += QString("QPushButton:flat { background-color: #%1; color: #%2; border: none; }" SSNL).arg(cs.bg,SSFMT).arg(cs.fg,SSFMT);
    snipcode.clear();
    if (append_snippetron(snips[ANY_LINEEDIT], cs, &snipcode))
      result += QString("QLineEdit { %1; }" SSNL).arg(snipcode);
    snipcode.clear();
    
    {
      if (append_snippetron(snips[ANY_COMBOBOX], cs, &snipcode/*, true*/))
      {
        result += QString("QComboBox { %1; }" SSNL).arg(snipcode);    //alternate-background-color: blue; 
//        result += QString("QComboBox::drop-down{ %1; }" SSNL).arg(snipcode);
      }
//      result += QString
//                     (
//                       "QComboBox { background: orange; selection-background-color: blue; color: blue; selection-color: blue; alternate-background-color: blue; }" SSNL
//                       "QComboBox:!editable { background: black; selection-background-color: white; color: white;  selection-color: orange; alternate-background-color: white; }" SSNL
//                       "QComboBox:editable { background: white; selection-background-color: white; color: white;  selection-color: white; alternate-background-color: white; }" SSNL
//                       "QComboBox QAbstractItemView { background: red; selection-background-color: cyan; color: blue; selection-color: orange; alternate-background-color: blue; }" SSNL
//                     );
//      result += QString
//                     (
//                       "QComboBox { background-color: orange; selection-background-color: magenta; color: yellow; selection-color: cyan;  }" SSNL
//                       "QComboBox QAbstractItemView { background-color: red; selection-background-color: blue; color: green; selection-color: black }" SSNL                               
//                       );//.arg(cs.bg,SSFMT).arg(cs.fg,SSFMT);
      
//      result += QString(
//                        "QComboBox { background-color: #%1; color: #%3; selection-color: #%3;  }" SSNL //selection-background-color: magenta; 
//                        "QComboBox QAbstractItemView { background-color: #%2; color: #%3  }" SSNL //selection-background-color: blue; color: green; selection-color: black
//                       ).arg(cs.el_def_input_background,SSFMT).arg(cs.bg,SSFMT).arg(cs.fg,SSFMT);
//      result += QString(
//                        "QComboBox { background-color: #%1; color: #%3; selection-color: #%3;  }" SSNL //selection-background-color: magenta; 
//                        "QComboBox QAbstractItemView { background-color: #%2; color: #%3  }" SSNL //selection-background-color: blue; color: green; selection-color: black
//                       ).arg(cs.el_def_input_background,SSFMT).arg(cs.bg,SSFMT).arg(cs.fg,SSFMT);
      
//      result += QString("QComboBox QAbstractItemView { background-color: #%1; color: #%2  }" SSNL //selection-background-color: blue; color: green; selection-color: black
//                       ).arg(cs.bg,SSFMT).arg(cs.fg,SSFMT);
      
//      result += QString("QComboBox { selection-color: blue;  }" SSNL //selection-background-color: blue; color: green; selection-color: black
//                       );
//      result += QString(
////                  "QComboBox { color: #%2; }" SSNL
//                  "QComboBox QAbstractItemView { background-color: #%1;  }" SSNL //selection-background-color: blue; color: green; selection-color: black
//                       ).arg(cs.bg,SSFMT)/*.arg(cs.fg,SSFMT)*/;
      
//      result += QString(    ???????????????????????????????????????????????????????????????????
//                  "QComboBox { selection-background-color: #%1; }" SSNL
//                  "QComboBox QAbstractItemView { background-color: #%1; selection-background-color: #%1; }" SSNL
//                       ).arg(cs.el_def_input_background,SSFMT);
    }
    snipcode.clear();
    
    if (append_snippetron(snips[ANY_SPINBOX], cs, &snipcode))
      result += QString("QSpinBox { %1; }" SSNL
                        "QDoubleSpinBox { %1; }" SSNL).arg(snipcode);
    snipcode.clear();
    
    if (append_snippetron(snips[ANY_TEXTEDIT], cs, &snipcode))
      result += QString("QTextEdit { %1; }" SSNL).arg(snipcode);
    snipcode.clear();
  }
  
  result += QString(
    "QMenu { border: 1px solid #%1; }" SSNL
    "QCheckBox:disabled { color: #%2; } " SSNL
    ).arg(cs.el_def_input_background,SSFMT).arg(cs.fg,SSFMT);
  
  if (usesnips)
  {
    QString snipcode;   
    result += QString("QTabBar::tab:selected { "  //, QTabBar::tab:hover
                        "background: #%1; "
                        "} "
                      "QTabBar::tab { "   /* Style the tab using the tab sub-control. Note that it reads QTabBar _not_ QTabWidget */
                        "background: #%2; "
//                        "margin-top: 2px; "
                        "padding-top: 2; padding-bottom: 2px;"
                        "padding-left: 8px; padding-right: 8px;"
                        "min-width: 8px; "
                        "border: none; "  // border-top: none; 
                      "} "
                            SSNL).arg(cs.fg_shadow,SSFMT).arg(cs.bg,SSFMT);
    
    
    bool atb = false;
    if (append_snippetron(snips[ANY_TABBAR_SEL], cs, &snipcode))
    {
      result += QString("QTabBar::tab:top:selected { %1; }" SSNL).arg(snipcode);  //, QTabBar::tab:top:hover
      snipcode.clear();
      if (append_snippetron(snips[ANY_TABBAR_SEL], cs, &snipcode, AP_FORCED_INVERT_COVERS))
      {
        result += QString("QTabBar::tab:bottom:selected { %1; }" SSNL).arg(snipcode); //, QTabBar::tab:bottom:hover
      }
      atb |= true;
    }
    snipcode.clear();
    if (append_snippetron(snips[ANY_TABBAR_OTH], cs, &snipcode))
    {
      result += QString("QTabBar::tab:top { %1; }" SSNL).arg(snipcode);
      snipcode.clear();
      if (append_snippetron(snips[ANY_TABBAR_OTH], cs, &snipcode, AP_FORCED_INVERT_COVERS))
        result += QString("QTabBar::tab:bottom { %1; }" SSNL).arg(snipcode);
      atb |= true;
    }
    snipcode.clear();
    
    
    
    if (atb == false)
      result += QString("QTabWidget::pane {  } "  /* border-top: 2px solid #C2C7CB; */ /* The tab widget frame */
                        "QTabWidget::tab-bar {  left: 5px; } "  /* move to the right by 5px */
                        "QTabBar::tab:selected { "  //, QTabBar::tab:hover
                                                "border: 2px solid #%1; "  // border-top: none; 
                                                "} "
                        "QTabBar::tab { border-top: 2px solid #%1; "   /* Style the tab using the tab sub-control. Note that it reads QTabBar _not_ QTabWidget */
//                          "border-top: none; "
                        "} " SSNL).arg(cs.el_def_border, SSFMT);
    
    
    if (append_snippetron(snips[ANY_SLIDERGROOVE_HORZ], cs, &snipcode))
      result += QString("QSlider::groove:horizontal { %1; }" SSNL).arg(snipcode);
    else
      result += QString("QSlider::groove:horizontal { background: #%1; height: 4px; border: 1px solid #%2; margin: 6px 0; }" SSNL).arg(cs.bg,SSFMT).arg(cs.fg_shadow,SSFMT);
    snipcode.clear();
    if (append_snippetron(snips[ANY_SLIDERGROOVE_VERT], cs, &snipcode))
      result += QString("QSlider::groove:vertical { %1; }" SSNL).arg(snipcode);
    else
      result += QString("QSlider::groove:vertical { background: #%1; height: 4px; border: 1px solid #%2; margin: 6px 0; }" SSNL).arg(cs.bg,SSFMT).arg(cs.fg_shadow,SSFMT);
    snipcode.clear();
    
    if (append_snippetron(snips[ANY_SLIDERHANDLE_HORZ], cs, &snipcode))
      result += QString("QSlider::handle:horizontal { %1; }" SSNL).arg(snipcode);
    else
      result += QString("QSlider::handle:horizontal { background: #%1; border: 1px solid #%2; width: 8px; margin: -6px 0; border-radius: 2px; }" SSNL).arg(cs.fg,SSFMT).arg(cs.fg_shadow,SSFMT);
    snipcode.clear();
    if (append_snippetron(snips[ANY_SLIDERHANDLE_VERT], cs, &snipcode))
      result += QString("QSlider::handle:vertical { %1; }" SSNL).arg(snipcode);
    else
      result += QString("QSlider::handle:vertical { background: #%1; border: 1px solid #%2; width: 8px; margin: -6px 0; border-radius: 2px; }" SSNL).arg(cs.fg,SSFMT).arg(cs.fg_shadow,SSFMT);
    
//    "QHeaderView { border-bottom: 2px solid #%3; border-left: none; border-right: none; border-top: none; min-height: 28;  }" SSNL
    
    
    snipcode.clear();
    if (append_snippetron(snips[ANY_SCROLLGROOVE_HORZ], cs, &snipcode))
      result += QString("QScrollBar:horizontal { %1; }" SSNL).arg(snipcode);
    else
      result += QString("QScrollBar:horizontal { background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #%1, stop: 0.25 #%1, stop:0.3 #%2 stop:0.7 #%2 stop:0.75 #%1  stop:1.0 #%1); }" SSNL
                        ).arg(cs.bg,SSFMT).arg(cs.el_def_border,SSFMT);
    snipcode.clear();
    if (append_snippetron(snips[ANY_SCROLLHANDLE_HORZ], cs, &snipcode))
      result += QString("QScrollBar::handle:horizontal { %1; }" SSNL).arg(snipcode);
    else
      result += QString("QScrollBar::handle:horizontal { background-color: #%1; min-width: 60px; border: 2px solid #%2; }" SSNL
                        ).arg(cs.fg,SSFMT).arg(cs.fg_shadow,SSFMT);
    snipcode.clear();
    if (append_snippetron(snips[ANY_SCROLLGROOVE_VERT], cs, &snipcode))
      result += QString("QScrollBar:vertical { %1; }" SSNL).arg(snipcode);
    else
      result += QString("QScrollBar:vertical { background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #%1, stop: 0.25 #%1, stop:0.3 #%2 stop:0.7 #%2 stop:0.75 #%1  stop:1.0 #%1); }" SSNL
                        ).arg(cs.bg,SSFMT).arg(cs.el_def_border,SSFMT);
    snipcode.clear();
    if (append_snippetron(snips[ANY_SCROLLHANDLE_VERT], cs, &snipcode))
      result += QString("QScrollBar::handle:vertical { %1; }" SSNL).arg(snipcode);
    else
      result += QString("QScrollBar::handle:vertical { background-color: #%1; min-height: 60px; border: 2px solid #%2; }" SSNL
                        ).arg(cs.fg,SSFMT).arg(cs.fg_shadow,SSFMT);
    
    result += QString("QScrollBar::add-line:vertical { border: none; height: 0; }" SSNL
                      "QScrollBar::sub-line:vertical { border: none; height: 0; }" SSNL
                      "QScrollBar::add-line:horizontal { border: none; width: 0; }" SSNL
                      "QScrollBar::sub-line:horizontal { border: none; width: 0; }" SSNL);
/*
      "QScrollBar { background-color: #%5; }" SSNL
      "QScrollBar:vertical { background-color: qlineargradient(x1:0, y1:1, x2:1, y2:1, stop:0 #%1, stop: 0.25 #%1, stop:0.3 #%5 stop:0.7 #%5 stop:0.75 #%1  stop:1.0 #%1); }" SSNL
      "QScrollBar::handle:vertical { background-color: #%1; min-height: 60px; border: 2px solid #%3; }" SSNL
      "QScrollBar::add-line:vertical { border: 2px solid #%5; background-color: #%1; height: 20px; subcontrol-position: bottom; subcontrol-origin: margin; }" SSNL
      "QScrollBar::sub-line:vertical { border: 2px solid #%5; background-color: #%1; height: 20px; subcontrol-position: top; subcontrol-origin: margin; }" SSNL
      "QScrollBar:horizontal { background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #%1, stop: 0.25 #%1, stop:0.3 #%5 stop:0.7 #%5 stop:0.75 #%1  stop:1.0 #%1); }" SSNL
      "QScrollBar::handle:horizontal { background-color: #%1; min-width: 60px; border: 2px solid #%3; }" SSNL
      "QScrollBar::add-line:horizontal { border: 2px solid #%5; background-color: #%1; width: 20px; subcontrol-position: right; subcontrol-origin: margin; }" SSNL
      "QScrollBar::sub-line:horizontal { border: 2px solid #%5; background-color: #%1; width: 20px; subcontrol-position: left; subcontrol-origin: margin; }" SSNL
      
      ).arg(cs.bg,SSFMT).arg(cs.fg,SSFMT).arg(cs.fg_shadow,SSFMT).arg(cs.el_def_input_background,SSFMT).arg(cs.bg,SSFMT);
*/
    result += QString(
      "QTableWidget::item { background-color: #%1; border-color: #%3 }" SSNL
      "QTableWidget::item:selected { background-color: #%1; border: 1px solid #%2; border-left: none; border-right: none; }" SSNL
      ).arg(cs.bg,SSFMT).arg(cs.fg,SSFMT).arg(cs.fg_shadow,SSFMT);
    snipcode.clear();
    if (append_snippetron(snips[ANY_TABLEHEADER], cs, &snipcode))
      result += QString("QHeaderView::section { %1; }" SSNL
                        "QTableCornerButton::section { %1; }" SSNL
                        ).arg(snipcode);
    else
      result += QString("QHeaderView::section { background-color:  #%1; border: 1px solid #%2; margin: -1px 0px 0px -1px; }" SSNL
                        "QTableCornerButton::section { background-color:  #%1; border: 1px solid #%2; margin: -1px 0px 0px -1px;  }" SSNL
                        ).arg(cs.bg,SSFMT).arg(cs.fg_shadow,SSFMT);
    
  }
  
  {
    QString snipcode;
    bool anyframe_snippetron = test_snippetron(snips[ANY_FRAME]);
    SNIPPET_INSIDE_BRACES frame_ds[] = {  FRAME_LINEWIDTH1, FRAME_LINEWIDTH2, FRAME_LINEWIDTH3, FRAME_LINEWIDTH4, FRAME_LINEWIDTH5, FRAME_LINEWIDTH6  };
    for (unsigned int i=0; i<sizeof(frame_ds)/sizeof(SNIPPET_INSIDE_BRACES); i++)
    {
      snipcode.clear();
      if (append_snippetron(snips[frame_ds[i]], cs, &snipcode))
        result += QString(".QFrame[lineWidth='%1'] { %2; }" SSNL).arg(i+1).arg(snipcode);
      else if (!anyframe_snippetron)
      {
        result += QString(".QFrame[lineWidth='%1'] { border: %1px solid; }" SSNL).arg(i+1);
      }
    }
    snipcode.clear();
    if (append_snippetron(snips[ANY_FRAME], cs, &snipcode))
      result += QString(".QFrame { %1; }" SSNL).arg(snipcode);
    
    
    snipcode.clear();
    if (append_snippetron(snips[ANY_GROUPBOX_HEADER], cs, &snipcode))
      result += QString(".QGroupBox::title { %1; }" SSNL).arg(snipcode);
    snipcode.clear();
    if (append_snippetron(snips[ANY_GROUPBOX], cs, &snipcode))
      result += QString(".QGroupBox { %1; }" SSNL).arg(snipcode);
    
    snipcode.clear();
    if (append_snippetron(snips[ANY_DIALOG_BASIC], cs, &snipcode))
      result += QString(".QDialog { %1; }" SSNL).arg(snipcode);
    snipcode.clear();
    if (append_snippetron(snips[ANY_DIALOG], cs, &snipcode))
      result += QString("QDialog { %1; }" SSNL).arg(snipcode);
  }
  
  for (unsigned int i=1; i<mmscount; i++)
  {
    result += QString("QPushButton[T='%1']{ %2 %3 } " SSNL
                      "QPushButton:checked[T='%1']{ %2 %3 } " SSNL)
                           .arg(0 | mms[i].code).arg(mms[i].snip_size).arg(mms[i].snip_font);
  }
  
  return result;
}

static QString style_addDelims(const sscolorset_ex_t& cs, const bss_snippet_delim_t snips[2][_TTD_COUNT], bool usesnips = true)
{
  QString result;
  /// 1. HORZ
  {
    for (unsigned int i=0; i<_TTD_COUNT; i++)
    {
      QString snipcode;
      int tauid = TTD_HORZ + i;
      if (usesnips == true && snips[0][i].sideuse != 0 && append_snippet(snips[0][i].snippet, cs, &snipcode))
      {
        if (snips[0][i].related == 1)
          snipcode = "qlineargradient(x1:0, y1:1, x2:0, y2:0, " + snipcode + ")";
        else if (snips[0][i].related == 2)
          snipcode = "qlineargradient(x1:0, y1:0, x2:0, y2:1, " + snipcode + ")";
        result += QString(".QFrame[T='%1'] { min-height: 0px; max-height: 0px; "
                                            "border-left: none; "
                                            "border-right: none; "
                                            "border-bottom: none; "
                                            "border-top: %2px solid %3; }" SSNL).arg(tauid).arg(snips[0][i].sidelen).arg(snipcode);
      }
      else
        result += QString(".QFrame[T='%1'] { min-height: 0px; max-height: 0px; border: none; }" SSNL).arg(tauid);
    }
  }
  /// 2. VERT
  {
    for (unsigned int i=0; i<_TTD_COUNT; i++)
    {
      QString snipcode;
      int tauid = TTD_VERT + i;
      if (usesnips == true && snips[1][i].sideuse != 0 && append_snippet(snips[1][i].snippet, cs, &snipcode))
      {
        if (snips[1][i].related == 1)
          snipcode = "qlineargradient(x1:1, y1:0, x2:0, y2:0, " + snipcode + ")";
        else if (snips[1][i].related == 2)
          snipcode = "qlineargradient(x1:0, y1:0, x2:1, y2:0, " + snipcode + ")";
        result += QString(".QFrame[T='%1'] { min-width: 0px; max-width: 0px; "
                                            "border-left: none; "
                                            "border-top: none; "
                                            "border-bottom: none; "
                                            "border-right: %2px solid %3; }" SSNL).arg(tauid).arg(snips[1][i].sidelen).arg(snipcode);
      }
      else
        result += QString(".QFrame[T='%1'] { min-width: 0px; max-width: 0px; border: none; }" SSNL).arg(tauid);
    }
  }
  return result;
}

static QString style_addLabels(const sscolorset_ex_t& cs, const colorex_t& clrex, const int padding, const modder_t mms[], unsigned int mmscount, const bss_snippetron_t snips[])
{  
  QString result;
  QString snip, snipinv;
  {
    append_snippetron(snips[ONLY_LABEL_CAPTION], cs, &snip);
    
    QString padstr(QString("padding-left: %1; ").arg(padding));
    
    for (unsigned int i=0; i<mmscount; i++)
    {
      result += QString("QLabel[T='%1'] { color: #%2; %3 %4 %5 } " SSNL).arg(TTL_FULL | mms[i].code).arg(cs.lbl_full,SSFMT).arg(snip).arg(mms[i].snip_size).arg(mms[i].snip_font);
      result += QString("QLabel[T='%1'] { color: #%2; %3 %4 %5 } " SSNL).arg(TTL_TITLE | mms[i].code).arg(cs.lbl_title,SSFMT).arg(snip).arg(mms[i].snip_size).arg(mms[i].snip_font);
      result += QString("QLabel[T='%1'] { color: #%2; %3 %4 %5 } " SSNL).arg(TTL_CAPTURE | mms[i].code).arg(cs.lbl_capture, SSFMT).arg(snip).arg(mms[i].snip_size).arg(mms[i].snip_font);
      result += QString("QLabel[T='%1'] { color: #%2; %3 %4 %5 } " SSNL).arg(TTL_SUBTITLE | mms[i].code).arg(cs.lbl_subtitle,SSFMT).arg(snip).arg(mms[i].snip_size).arg(mms[i].snip_font);
      result += QString("QLabel[T='%1'] { color: #%2; %3 %4 %5 } " SSNL).arg(TTL_MEDTITLE | mms[i].code).arg(cs.lbl_medtitle,SSFMT).arg(snip).arg(mms[i].snip_size).arg(mms[i].snip_font);
      result += QString("QLabel[T='%1'] { color: #%2; %3 %4 %5 %6 } " SSNL).arg(TTL_FULL_PG | mms[i].code).arg(cs.lbl_full,SSFMT).arg(snip).arg(mms[i].snip_size).arg(mms[i].snip_font).arg(padstr);
      result += QString("QLabel[T='%1'] { color: #%2; %3 %4 %5 %6 } " SSNL).arg(TTL_TITLE_PG | mms[i].code).arg(cs.lbl_title,SSFMT).arg(snip).arg(mms[i].snip_size).arg(mms[i].snip_font).arg(padstr);
      result += QString("QLabel[T='%1'] { color: #%2; %3 %4 %5 %6 } " SSNL).arg(TTL_CAPTURE_PG | mms[i].code).arg(cs.lbl_capture, SSFMT).arg(snip).arg(mms[i].snip_size).arg(mms[i].snip_font).arg(padstr);
      result += QString("QLabel[T='%1'] { color: #%2; %3 %4 %5 %6 } " SSNL).arg(TTL_SUBTITLE_PG | mms[i].code).arg(cs.lbl_subtitle,SSFMT).arg(snip).arg(mms[i].snip_size).arg(mms[i].snip_font).arg(padstr);
      result += QString("QLabel[T='%1'] { color: #%2; %3 %4 %5 %6 } " SSNL).arg(TTL_MEDTITLE_PG | mms[i].code).arg(cs.lbl_medtitle,SSFMT).arg(snip).arg(mms[i].snip_size).arg(mms[i].snip_font).arg(padstr);
    }
  }
  
  snip.clear();
  if (append_snippetron(snips[ONLY_LABEL_BORDERED], cs, &snip) == false)
    snip = QString("border: 1px solid #%1; border-radius: 2px;").arg(cs.el_def_border,SSFMT);
  snipinv.clear();
  append_snippetron(snips[ONLY_LABEL_BORDERED_INVISIBLE], cs, &snipinv);
  
  result += QString("QLabel[T='%1'] { color: #%2; %3 } " SSNL
                    "QLabel:disabled[T='%1'] { color: #%4; }" SSNL).arg(TTL_BORDERED).arg(cs.lbl_bordered,SSFMT).arg(snip).arg(cs.lbl_disabled,SSFMT);
  result += QString("QLabel[T='%1'] { color: #%2; %3 } " SSNL
                    "QLabel:disabled[T='%1'] { color: #%4; }" SSNL).arg(TTL_BORDERED_INVISIBLE).arg(cs.lbl_bordered,SSFMT).arg(snipinv).arg(cs.lbl_disabled,SSFMT);
  result += QString("QLabel[T='%1'] { color: #%2; %3;  } " SSNL //60E060
                    "QLabel:disabled[T='%1'] { color: #%4; }" SSNL).arg(TTL_BORDERED_GREEN).arg(clrex.colors_fg[clrex.GREEN], SSFMT).arg(snip).arg(cs.lbl_disabled,SSFMT);
  result += QString("QLabel[T='%1'] { color: #%2; %3;  } " SSNL //E06060
                    "QLabel:disabled[T='%1'] { color: #%4; }" SSNL).arg(TTL_BORDERED_RED).arg(clrex.colors_fg[clrex.RED], SSFMT).arg(snip).arg(cs.lbl_disabled,SSFMT);
  result += QString("QLabel[T='%1'] { color: #%2; %3;  } " SSNL //E0A070
                    "QLabel:disabled[T='%1'] { color: #%4; }" SSNL).arg(TTL_BORDERED_ORANGE).arg(clrex.colors_fg[clrex.ORANGE], SSFMT).arg(snip).arg(cs.lbl_disabled,SSFMT);
  result += QString("QLabel[T='%1'] { color: #%2; %3;  } " SSNL //4874EE
                    "QLabel:disabled[T='%1'] { color: #%4; }" SSNL).arg(TTL_BORDERED_BLUE).arg(clrex.colors_fg[clrex.BLUE], SSFMT).arg(snip).arg(cs.lbl_disabled,SSFMT);
  result += QString("QLabel[T='%1'] { color: #%2; %3;  } " SSNL //E0E070
                    "QLabel:disabled[T='%1'] { color: #%4; }" SSNL).arg(TTL_BORDERED_YELLOW).arg(clrex.colors_fg[clrex.YELLOW], SSFMT).arg(snip).arg(cs.lbl_disabled,SSFMT);
  result += QString("QLabel[T='%1'] { color: #%2; %3;  } " SSNL //E0E070
                    "QLabel:disabled[T='%1'] { color: #%4; }" SSNL).arg(TTL_BORDERED_GREY).arg(clrex.colors_fg[clrex.GREY], SSFMT).arg(snip).arg(cs.lbl_disabled,SSFMT);
  
  result += QString("QLabel[T='%1'] { color: #%2; font-size: 28pt } " SSNL).arg(TTL_MEGAMARKUP).arg(cs.lbl_full,SSFMT);
  result += QString("QLabel[T='%1'] { color: #EE0000; border: 1px solid #990000 } " SSNL).arg(TTL_CRITICAL);
  
//??????????  result += QString("QGroupBox::title { subcontrol-origin: border;  subcontrol-position: top left; padding: 8px 4px; color: #%2; } " SSNL).arg(cs.lbl_title,SSFMT);
  snip.clear();
//  if (extract_snippet(snips[ANY_GROUPBOX_TITLE], cs, &snip))
//    result += QString("QGroupBox::title { %1; }" SSNL).arg(snip);
  
  for (unsigned int i=1; i<mmscount; i++)
  {
    result += QString("QSpinBox[T='%1']{ %2 %3 } " SSNL
                      "QDoubleSpinBox[T='%1']{ %2 %3 } " SSNL
                      )
                      .arg(0 | mms[i].code).arg(mms[i].snip_size).arg(mms[i].snip_font);
  }
  
  return result;
}


static QString style_addPatches(const sscolorset_ex_t& cs, unsigned int patchescount, const bss_snippet_t patches[])
{
  QString result;
  for (unsigned int i=0; i<patchescount; i++)
  {
    QString snip;
    append_snippet(patches[i], cs, &snip);
    result += snip + SSNL;
  }
  return result;
}



inline QString _style_button(ssrgb_t selfcolor, int tauid_simple, int tauid_checked, const modder_t& mms, const sscolorset_ex_t& cs, QString snip_pressing, ssrgb_t pressed_text_color)
{
  QString result;
  result += QString("QPushButton[T='%1']{ background-color: #%2; %3 %4 color: #%5; } " SSNL).arg(tauid_simple | mms.code).arg(selfcolor, SSFMT).arg(mms.snip_size).arg(mms.snip_font).arg(pressed_text_color, SSFMT);
  if (!snip_pressing.isEmpty())
    result += QString("QPushButton:pressed[T='%1']{ %2 } " SSNL).arg(tauid_simple | mms.code).arg(snip_pressing);
  
  result += QString("QPushButton[T='%1']{ %3 } " SSNL
                    "QPushButton:checked[T='%1']{ background-color: #%2; %3 %4 color: #%5; } " SSNL)
                    .arg(tauid_checked | mms.code).arg(selfcolor, SSFMT).arg(mms.snip_size).arg(mms.snip_font).arg(pressed_text_color, SSFMT);
  if (!snip_pressing.isEmpty())
    result += QString("QPushButton:pressed[T='%1']{ %2 } " SSNL).arg(tauid_checked | mms.code).arg(snip_pressing);
  return result;
}

inline QString _style_button(ssrgb_t selfcolor, int tauid_simple, int tauid_checked, int tauid_friend, const modder_t& mms, const sscolorset_ex_t& cs, QString snip_pressing, ssrgb_t friendcolor)
{
  int ss[] = { int(selfcolor >> 16) & 0xFF, int(selfcolor >> 8) & 0xFF, int(selfcolor) & 0xFF };
  int energy = ss[0] + ss[1] + ss[2];
  ssrgb_t colorfg = energy >= 380? 0x0 : 0xFFFFFF;
  
  QString result = _style_button(selfcolor, tauid_simple, tauid_checked, mms, cs, snip_pressing, colorfg);
  /// VREMENNOE RESHENIE DLYA PROJATIH FRIEND
  result += QString("QPushButton[T='%1']{ background-color: #%2; %3 %4 } " SSNL)
            .arg(tauid_friend | mms.code).arg(mvsign_friend(cs.bg, friendcolor, cs.direction), SSFMT).arg(mms.snip_size).arg(mms.snip_font);
  result += QString("QPushButton:checked[T='%1']{ background-color: #%2; %3 %4 color: #%5; } " SSNL)
            .arg(tauid_friend | mms.code).arg(selfcolor, SSFMT).arg(mms.snip_size).arg(mms.snip_font).arg(colorfg, SSFMT);
  if (!snip_pressing.isEmpty())
    result += QString("QPushButton:pressed[T='%1']{ %2 } " SSNL).arg(tauid_friend | mms.code).arg(snip_pressing);
  return result;
}

static QString style_addButtons(const sscolorset_ex_t& cs, const colorex_t& clrex, bool nocoloredbtns, bool nocontrastbtns, const modder_t mms[], unsigned int mmscount, const bss_snippetron_t snips[])
{
  QString result; /// 501212 cool red color!
  QString snip_pressing;
  append_snippetron(snips[ANY_PUSHBUTTON_PRESSING], cs, &snip_pressing);
  
  for (unsigned int i=0; i<mmscount; i++)
  {
    if (nocoloredbtns)
    {
      const int coloredlist[] = {       TTB_RED,            TTB_CHECKED_RED,          TTB_RED_FRIEND,
                                        TTB_GREEN,          TTB_CHECKED_GREEN,        TTB_GREEN_FRIEND,
                                        TTB_YELLOW,         TTB_CHECKED_YELLOW,       TTB_YELLOW_FRIEND,
                                        TTB_YELLOWDARK,     TTB_CHECKED_YELLOWDARK,
                                        TTB_REDDARK,        TTB_CHECKED_REDDARK,
                                        TTB_GREENDARK,      TTB_CHECKED_GREENDARK,
                                        TTB_ORANGE,         TTB_CHECKED_ORANGE,
                                        TTB_BROWN,          TTB_CHECKED_BROWN, 
                                        TTB_BLUE,           TTB_CHECKED_BLUE, 
                                };
      
      for (unsigned int c=0; c<sizeof(coloredlist)/sizeof(int); c++)
        result += QString("QPushButton[T='%1']{ %2 %3 } " SSNL).arg(coloredlist[c] | mms[i].code).arg(mms[i].snip_size).arg(mms[i].snip_font);
    }
    else
    {
      result += _style_button(clrex.colors_bg[clrex.RED], TTB_RED, TTB_CHECKED_RED, TTB_RED_FRIEND, mms[i], cs, snip_pressing, clrex.colors_ad[clrex.ADDITION_RED]/*0x1F0000*/);
      result += _style_button(clrex.colors_bg[clrex.GREEN], TTB_GREEN, TTB_CHECKED_GREEN, TTB_GREEN_FRIEND, mms[i], cs, snip_pressing, clrex.colors_ad[clrex.ADDITION_GREEN]/*0x001F00*/);
      result += _style_button(clrex.colors_bg[clrex.YELLOW], TTB_YELLOW, TTB_CHECKED_YELLOW, TTB_YELLOW_FRIEND, mms[i], cs, snip_pressing, clrex.colors_ad[clrex.ADDITION_YELLOW]/*0x1F1F00*/);
      
      result += _style_button(clrex.colors_bg[clrex.YELLOWDARK], TTB_YELLOWDARK, TTB_CHECKED_YELLOWDARK, mms[i], cs, snip_pressing, 0xFFFFFF);
      result += _style_button(clrex.colors_bg[clrex.REDDARK], TTB_REDDARK, TTB_CHECKED_REDDARK, mms[i], cs, snip_pressing, 0xFFFFFF);
      result += _style_button(clrex.colors_bg[clrex.GREENDARK], TTB_GREENDARK, TTB_CHECKED_GREENDARK, mms[i], cs, snip_pressing, 0xFFFFFF);
      result += _style_button(clrex.colors_bg[clrex.ORANGE], TTB_ORANGE, TTB_CHECKED_ORANGE, mms[i], cs, snip_pressing, 0x000000);
      result += _style_button(clrex.colors_bg[clrex.BROWN], TTB_BROWN, TTB_CHECKED_BROWN, mms[i], cs, snip_pressing, 0xFFFFFF);
      result += _style_button(clrex.colors_bg[clrex.BLUE], TTB_BLUE, TTB_CHECKED_BLUE, mms[i], cs, snip_pressing, 0xFFFFFF);
    }
    
    if (nocontrastbtns)
    {
      const int contrastedlist[] = {    TTB_CONTRAST_LESS,  TTB_CHECKED_CONTRAST_LESS,
                                        TTB_CONTRAST,       TTB_CHECKED_CONTRAST,
                                        TTB_CONTRAST_GREAT, TTB_CHECKED_CONTRAST_GREAT
                                   };
      
      for (unsigned int c=0; c<sizeof(contrastedlist)/sizeof(int); c++)
      {
        result += QString("QPushButton[T='%1']{ %2 %3 } " SSNL).arg(contrastedlist[c] | mms[i].code).arg(mms[i].snip_size).arg(mms[i].snip_font);
      }
    }
    else
    {
      const int contrast[] = { TTB_CONTRAST, TTB_CONTRAST_LESS, TTB_CONTRAST_GREAT };
      const int contrastc[] = { TTB_CHECKED_CONTRAST, TTB_CHECKED_CONTRAST_LESS, TTB_CHECKED_CONTRAST_GREAT };
      const ssrgb_t concolor[] = { cs.btn_contrast, cs.btn_contrast_less, cs.btn_contrast_great };
      for (unsigned int c=0; c<sizeof(contrast)/sizeof(int); c++)
      {
        result += QString("QPushButton[T='%1']{ background-color: #%2; %3 %4 } " SSNL).arg(contrast[c] | mms[i].code).arg(concolor[c], SSFMT).arg(mms[i].snip_size).arg(mms[i].snip_font);
        if (!snip_pressing.isEmpty())
          result += QString("QPushButton:pressed[T='%1']{ %2 } " SSNL).arg(contrast[c] | mms[i].code).arg(snip_pressing);
        
        result += QString("QPushButton[T='%1']{ %3 %4 } " SSNL
                          "QPushButton:checked[T='%1']{ background-color: #%2; %3 %4 } " SSNL
                          ).arg(contrastc[c] | mms[i].code).arg(concolor[c], SSFMT).arg(mms[i].snip_size).arg(mms[i].snip_font);
        if (!snip_pressing.isEmpty())
          result += QString("QPushButton:pressed[T='%1']{ %2 } " SSNL).arg(contrastc[c] | mms[i].code).arg(snip_pressing);
      }
    }
  }
  return result;
}


static const colorex_t  g_defcolorex[] = { 
  //        RED,  REDDARK,   YELLOW, YELLOWDARK,  GREEN, GREENDARK,  ORANGE,     BLUE,    BROWN,  GREY
  {   {0xFF3333, 0xA10000, 0x998900, 0x776700, 0x358836, 0x216020, 0xFF8033, 0x0070A0, 0x805013, 0x777777 }, 
      {0xE06060, 0xA10000, 0xE0E070, 0x909000, 0x60E060, 0x208020, 0xE0A070, 0x4874EE, 0xE0B033, 0x777777 }, 
      {0x1F0000, 0x001F00, 0x1F1F00 } }, 
  
  {   {0xFF3333, 0xA10000, 0xFFFF00, 0x998900, 0x358836, 0x216020, 0xFF8033, 0x0070A0, 0x805013, 0x777777 }, 
      {0x700000, 0xA10000, 0x707000, 0x404000, 0x007000, 0x004000, 0x705000, 0x003570, 0x604000, 0x777777 },
      {0x1F0000, 0x001F00, 0x1F1F00 } }, 
  
  {   {0xFF0000, 0xA10000, 0xFFFA00, 0xA1A100, 0x81FFA1, 0x00A128, 0xFB7900, 0x0082FB, 0x998265, 0x777777 }, 
      {0xFF0000, 0xA10000, 0xFFFA00, 0xA1A100, 0x81FFA1, 0x00A128, 0xFB7900, 0x0082FB, 0x998265, 0x777777 },
      {0x1F0000, 0x001F00, 0x1F1F00 } }, 
  
  {   {0xFF4030, 0xA13020, 0x998900, 0x776700, 0x358836, 0x216020, 0xFF8033, 0x0070A0, 0x805013, 0x777777 }, 
      {0xE06060, 0xA12010, 0xE0E070, 0x909000, 0x60E060, 0x208020, 0xE0A070, 0x4874EE, 0xE0B033, 0x777777 }, 
      {0x1F0000, 0x001F00, 0x1F1F00 } }
};

void getColors(COLOREX_INDICIES clrid, colorex_t* result)
{
  *result = g_defcolorex[clrid];
}


BSStyleConstructor::BSStyleConstructor(BSStyle* pstyle, const sizemods_t& mods_X, const sizemods_t& mods_L, const sizemods_t& mods_S, COLOREX_INDICIES clrid)
{
  _init_pimpl(pstyle, g_defcolorex[clrid], mods_X, mods_L, mods_S);
}

BSStyleConstructor::BSStyleConstructor(BSStyle* pstyle, const colorex_t& clrex, const sizemods_t& mods_X, const sizemods_t& mods_L, const sizemods_t& mods_S)
{
  _init_pimpl(pstyle, clrex, mods_X, mods_L, mods_S);
}

void BSStyleConstructor::_init_pimpl(BSStyle* pstyle, const colorex_t& clrex, const sizemods_t& mods_X, const sizemods_t& mods_L, const sizemods_t& mods_S)
{
  pImpl = pstyle->pImpl;
  pImpl->clrex = clrex;
  pImpl->labelPaddingPG = 32;
  pImpl->mods_X = mods_X;
  pImpl->mods_L = mods_L;
  pImpl->mods_S = mods_S;
  
  pImpl->mms[0].code = 0;
  pImpl->mms[0].snip_size.clear();
  pImpl->mms[0].snip_font.clear();
  pImpl->mmscount = 1;
  
  for (int i=0; i<_DS_COUNT; i++)
  {
    pImpl->snippetron[i].snipexplicit.code.clear();
    pImpl->snippetron[i].snipexplicit.funcscount = 0;
    
    memset(&pImpl->snippetron[i].margin, 0, sizeof(bss_snippet_margin_t));
    memset(&pImpl->snippetron[i].padding, 0, sizeof(bss_snippet_padding_t));
    
    pImpl->snippetron[i].border.sideuse = 0;
  }
  
//  SNIPPET_INSIDE_BRACES preinited_ds[] = {  FRAME_LINEWIDTH1, FRAME_LINEWIDTH2, FRAME_LINEWIDTH3, FRAME_LINEWIDTH4, FRAME_LINEWIDTH5, FRAME_LINEWIDTH6  };
//  for (int i=0; i<sizeof(preinited_ds)/sizeof(SNIPPET_INSIDE_BRACES); i++)
//  {
//    pImpl->snippetron[preinited_ds[i]].border.sideuse = bss_snippet_border_t::SU_FULL_SAME;
//    for (int j=0; j<4; j++)
//      pImpl->snippetron[preinited_ds[i]].border.sidelen[j] = 1 + i;
//  }
  
  
  const int mods_codes[3][6] = {
          { TMOD_S_ICO, TMOD_S_ABBR, TMOD_S_SHORT, TMOD_S_WORD_1, TMOD_S_WORD_15, TMOD_S_WORD_2 },
          { TMOD_SPECSIZE_L1, TMOD_SPECSIZE_L2, TMOD_SPECSIZE_L3, TMOD_SPECSIZE_L4, 0, 0 },
          { TMOD_SPECSIZE_S1, TMOD_SPECSIZE_S2, TMOD_SPECSIZE_S3, TMOD_SPECSIZE_S4, 0, 0 }
  };
  for (unsigned int m=0; m<3; m++)
  {
    const sizemods_t& modset = m == 0? mods_X : m == 1? mods_L : mods_S;
    for (unsigned int i=0; i<modset.count; i++)
    {
      pImpl->mms[pImpl->mmscount].code = mods_codes[m][i];
      pImpl->mms[pImpl->mmscount].snip_size.clear();
      append_size(modset.sizelims[i], &pImpl->mms[pImpl->mmscount].snip_size);
      pImpl->mms[pImpl->mmscount].snip_font.clear();
      if (modset.fonts[i])
        pImpl->mms[pImpl->mmscount].snip_font = QString("font-size: %1px; ").arg(modset.fonts[i]);
      pImpl->mmscount++;
    }
  }
  
  pImpl->c_current_name.clear();
  pImpl->c_current_assex = nullptr;
  SNIP.self = this;
  SNIP_DELIM_HORZ.self = this;
  SNIP_DELIM_HORZ.dir = SNIP_DELIM_t::DIR_HORZ;
  SNIP_DELIM_VERT.self = this;
  SNIP_DELIM_VERT.dir = SNIP_DELIM_t::DIR_VERT;
}

void BSStyleConstructor::setButtonsColoredDisabled(bool disableCB)
{
  disableCB ? pImpl->implicitFlags |= BSRF_NO_COLORED_BUTTONS : pImpl->implicitFlags &= ~BSRF_NO_COLORED_BUTTONS;
}

bool BSStyleConstructor::buttonsColoredDisabled() const
{
  return pImpl->implicitFlags & BSRF_NO_COLORED_BUTTONS;
}

void BSStyleConstructor::setButtonsContrastDisabled(bool disableCB)
{
  disableCB ? pImpl->implicitFlags |= BSRF_NO_CONTRAST_BUTTONS : pImpl->implicitFlags &= ~BSRF_NO_CONTRAST_BUTTONS;
}

bool BSStyleConstructor::buttonsContrastDisabled() const
{
  return pImpl->implicitFlags & BSRF_NO_CONTRAST_BUTTONS;
}

void BSStyleConstructor::setShadowDirectionGeneral(BSStyle::SHADOW_DIRECTION dir)
{
  pImpl->shadowDirectionGeneral = dir;
}

void BSStyleConstructor::setShadowDirectionCurrent(BSStyle::SHADOW_DIRECTION dir)
{
  pImpl->c_current_assex->dirshadow = dir;
}

BSStyleConstructor::SNIP_t& BSStyleConstructor::SNIP_t::operator=(const QString& s)
{
  self->pImpl->snippetron[his].snipexplicit.code = s;
  self->pImpl->snippetron[his].snipexplicit.funcscount = 0;
  return *this;
}

BSStyleConstructor::SNIP_t& BSStyleConstructor::SNIP_t::operator=(const bss_snippetron_t& bs)
{
  self->pImpl->snippetron[his] = bs;
  return *this;
}

BSStyleConstructor::SNIP_t& BSStyleConstructor::SNIP_t::operator=(const bss_snippet_font_t& f)
{
  self->pImpl->snippetron[his].font = f;
  return *this;
}

BSStyleConstructor::SNIP_t& BSStyleConstructor::SNIP_t::operator=(const bss_snippet_t& bs)
{
  self->pImpl->snippetron[his].snipexplicit = bs;
  return *this;
}

BSStyleConstructor::SNIP_t& BSStyleConstructor::SNIP_t::operator=(const bss_snippet_margin_t& mr)
{
  self->pImpl->snippetron[his].margin = mr;
  return *this;
}

BSStyleConstructor::SNIP_t& BSStyleConstructor::SNIP_t::operator=(const bss_snippet_padding_t& pd)
{
  self->pImpl->snippetron[his].padding = pd;
  return *this;
}

BSStyleConstructor::SNIP_t& BSStyleConstructor::SNIP_t::operator=(const bss_snippet_border_t& bs)
{
  self->pImpl->snippetron[his].border = bs;
  return *this;
}


BSStyleConstructor::SNIP_t& BSStyleConstructor::SNIP_t::operator=(const BSStyleConstructor::SNIP_t& cpy)
{
  self->pImpl->snippetron[his] = self->pImpl->snippetron[cpy.his];
  return *this;
}


#define ADD_NUMERIC_NZ(_struct, _field)   if (f._field)  self->pImpl->snippetron[his]._struct._field = f._field;
#define ADD_STRING(_struct, _field)       self->pImpl->snippetron[his]._struct._field += f._field;

BSStyleConstructor::SNIP_t& BSStyleConstructor::SNIP_t::operator+=(const bss_snippet_font_t& f)
{
  ADD_NUMERIC_NZ(font, fsize);
  ADD_NUMERIC_NZ(font, fweight);
  ADD_STRING(font, ffamily);
  return *this;
}

BSStyleConstructor::SNIP_t& BSStyleConstructor::SNIP_t::operator+=(const bss_snippet_t& f)
{
  if (f.funcscount == 0)
  {
    ADD_STRING(snipexplicit, code)
  }
  else
  {
    Q_ASSERT(self->pImpl->snippetron[his].snipexplicit.funcscount == 0);
    QString tmp = self->pImpl->snippetron[his].snipexplicit.code;
    self->pImpl->snippetron[his].snipexplicit = f;
    self->pImpl->snippetron[his].snipexplicit.code += tmp;
  }
  return *this;
}

BSStyleConstructor::SNIP_t& BSStyleConstructor::SNIP_t::operator+=(const bss_snippet_margin_t& mr)
{
  self->pImpl->snippetron[his].margin = self->pImpl->snippetron[his].margin + mr;
  return *this;
}

BSStyleConstructor::SNIP_t& BSStyleConstructor::SNIP_t::operator+=(const bss_snippet_padding_t& pd)
{
  self->pImpl->snippetron[his].padding = self->pImpl->snippetron[his].padding + pd;
  return *this;
}

BSStyleConstructor::SNIP_t& BSStyleConstructor::SNIP_t::operator+=(const bss_snippet_border_t& bs)
{
  self->pImpl->snippetron[his].border = self->pImpl->snippetron[his].border + bs;
  return *this;
}


void BSStyleConstructor::SNIP_t::clear()
{
  self->pImpl->snippetron[his].snipexplicit.funcscount = 0;
  self->pImpl->snippetron[his].snipexplicit.code.clear();
}


BSStyleConstructor::SNIP_DELIM_t& BSStyleConstructor::SNIP_DELIM_t::operator=(const bss_snippet_delim_t& bs)
{
  Q_ASSERT(this->tidx >= 0 && this->tidx < _TTD_COUNT);
  self->pImpl->snippetdelim[this->dir][this->tidx] = bs;
  return *this;
}

BSStyleConstructor::SNIP_DELIM_t& BSStyleConstructor::SNIP_DELIM_t::operator=(const BSStyleConstructor::SNIP_DELIM_t& bs)
{
  Q_ASSERT(this->tidx >= 0 && this->tidx < _TTD_COUNT);
  self->pImpl->snippetdelim[this->dir][this->tidx] = self->pImpl->snippetdelim[bs.dir][bs.tidx];
  return *this;
}


/*
BSStyleConstructor::PATCH_t& BSStyleConstructor::PATCH_t::operator=(const QString& s)
{
  self->pImpl->c_patch_current_halfsnip.code = s;
  self->pImpl->c_patch_current_halfsnip.funcscount = 0;
  
  bss_snippet_t* framecur = &self->pImpl->c_patch[self->pImpl->c_patchcount++];
  *framecur = self->pImpl->c_patch_current_halfsnip;
  framecur->code = this->base + framecur->code + " } " SSNL;
  return *this;
}

BSStyleConstructor::PATCH_t& BSStyleConstructor::PATCH_t::operator=(const bss_snippet_t& s)
{
  self->pImpl->c_patch_current_halfsnip = s;
  
  bss_snippet_t* framecur = &self->pImpl->c_patch[self->pImpl->c_patchcount++];
  *framecur = self->pImpl->c_patch_current_halfsnip;
  framecur->code = this->base + framecur->code + " } " SSNL;
  return *this;
}

BSStyleConstructor::PATCH_t& BSStyleConstructor::PATCH_t::operator=(const BSStyleConstructor::PATCH_t&)
{
  Q_ASSERT(self->pImpl->c_patch_current_halfsnip.code.isEmpty() == false);
  bss_snippet_t* framecur = &self->pImpl->c_patch[self->pImpl->c_patchcount++];
  *framecur = self->pImpl->c_patch_current_halfsnip;
  framecur->code = this->base + framecur->code + " } " SSNL;
  return *this;
}
*/
///

//void BSStyleConstructor::DELIM_t::clear()
//{
//  self->pImpl->c_delim[his].mode = SNIP_OFF;
//  self->pImpl->c_delim[his].code.clear();
//  self->pImpl->c_delim[his].funcscount = 0;
//}

////////

BSStyleConstructor::SNIP_t BSStyleConstructor::SP_holder_t::operator[](SNIPPET_INSIDE_BRACES sib)
{
  return SNIP_t(self, sib);
}

//BSStyleConstructor::PATCH_t BSStyleConstructor::SP_holder_t::operator[](const bss_patchframe_t& f)
//{
//  QString fstosnip = QString(".QFrame[lineWidth='%1']{ ").arg(f.declared_border);
//  static const char* caps[] = { "border-left", "border-top", "border-right", "border-bottom" };
//  for (int i=0; i<4; i++)
//    if (f.fb[i] == 0)
//      fstosnip += QString("%1: none; ").arg(caps[i]);
//    else
//      fstosnip += QString("%1: %2px solid; ").arg(caps[i]).arg(f.fb[i]);
//  //  fstosnip += "} " SSNL; //!!!!
//  return PATCH_t(self, fstosnip);
//}

//BSStyleConstructor::PATCH_t BSStyleConstructor::SP_holder_t::operator[](const bss_patchgroupbox_t& f)
//{
//  QString fstosnip;
//  if (f.titlesnip.isEmpty() == false)
//    fstosnip += QString(".QGroupBox::title { color: #%1; %2; } " SSNL).arg(f.title, SSFMT).arg(f.titlesnip);
//  fstosnip += QString(".QGroupBox { ");
//  static const char* caps[] = { "border-left", "border-top", "border-right", "border-bottom" };
//  for (int i=0; i<4; i++)
//    if (f.fb[i] == 0)
//      fstosnip += QString("%1: none; ").arg(caps[i]);
//    else
//      fstosnip += QString("%1: %2px solid; ").arg(caps[i]).arg(f.fb[i]);
//  //  fstosnip += "} " SSNL; //!!!!
//  return PATCH_t(self, fstosnip);
//}


//BSStyleConstructor::PATCH_t BSStyleConstructor::SP_holder_t::operator[](const bss_patchdialog_t& f)
//{
//  QString fstosnip;
//  fstosnip += QString(f.basiconly? ".QDialog { " : "QDialog { ");
//  static const char* caps[] = { "border-left", "border-top", "border-right", "border-bottom" };
//  for (int i=0; i<4; i++)
//    if (f.fb[i] == 0)
//      fstosnip += QString("%1: none; ").arg(caps[i]);
//    else
//      fstosnip += QString("%1: %2px solid; ").arg(caps[i]).arg(f.fb[i]);
//  return PATCH_t(self, fstosnip);
//}

BSStyleConstructor::SNIP_DELIM_t BSStyleConstructor::DL_holder_t::operator[](int tidx)
{
  return SNIP_DELIM_t(this->self, this->dir, tidx);
}




QList<QString> BSStyleConstructor::keys() const
{
  return pImpl->m_hash.keys();
}

QString BSStyleConstructor::keyCurrent() const
{
  return pImpl->c_current_name;
}

const BSStyle::ass_t* BSStyleConstructor::current() const
{
  return pImpl->c_current_assex;
}


inline bool RGBVALID(ssrgb_t g){ return g <= 0xFFFFFF; }

BSStyleConstructor& BSStyleConstructor::addstyle(const QString& name, const sscolorset_t& cs, int BSRF_flags)
{
  Q_ASSERT(RGBVALID(cs.ag));
  Q_ASSERT(RGBVALID(cs.bg));
  Q_ASSERT(RGBVALID(cs.fg));
  Q_ASSERT(RGBVALID(cs.fg_shadow));
  Q_ASSERT(RGBVALID(cs.lbl_full));
  Q_ASSERT(RGBVALID(cs.lbl_title));
  Q_ASSERT(RGBVALID(cs.lbl_capture));
  Q_ASSERT(RGBVALID(cs.lbl_subtitle));
  Q_ASSERT(RGBVALID(cs.lbl_medtitle));
  Q_ASSERT(RGBVALID(cs.lbl_bordered));
  Q_ASSERT(RGBVALID(cs.lbl_disabled));
    
  Q_ASSERT(RGBVALID(cs.btn_contrast_less));
  Q_ASSERT(RGBVALID(cs.btn_contrast));
  Q_ASSERT(RGBVALID(cs.btn_contrast_great));
    
  Q_ASSERT(RGBVALID(cs.el_def_border));
  Q_ASSERT(RGBVALID(cs.el_def_input_background));
  
  
  BSStylePrivate::ass_ex_t assex;
  assex.colorset = cs;
  assex.dirshadow = pImpl->shadowDirectionGeneral;
  (sscolorset_t&)assex.replica = cs;
  {
    int cmpag[] = { int(cs.ag >> 16) & 0xFF, int(cs.ag >> 8) & 0xFF, int(cs.ag) & 0xFF };
    int cmpbg[] = { int(cs.bg >> 16) & 0xFF, int(cs.bg >> 8) & 0xFF, int(cs.bg) & 0xFF };
    int cmpfg[] = { int(cs.fg >> 16) & 0xFF, int(cs.fg >> 8) & 0xFF, int(cs.fg) & 0xFF };
    int direction = 0;
    for (int i=0; i<3; i++)
      direction += cmpfg[i] <= cmpag[i] ? -1 : 1;
    assex.replica.direction = direction > 0? 1 : -1;
    
    int li = cmpbg[0] < cmpbg[1] ? cmpbg[0] < cmpbg[2] ? 0 : 2 : cmpbg[1] < cmpbg[2] ? 1 : 2;
    int sum = cmpbg[0] + cmpbg[1] + cmpbg[2] - cmpbg[li]/2;
    assex.bgbrightness = sum > 450 ? BSStyle::BR_LIGHT : sum < 300 ? BSStyle::BR_DARK : BSStyle::BR_MESH;
  }
  
  BSRF_flags |= pImpl->implicitFlags;
  
  if (BSRF_flags != BSRF_EMPTY)
  {
    assex.stylesheet += style_addBase(assex.replica, pImpl->clrex, pImpl->mms, pImpl->mmscount, pImpl->snippetron, (BSRF_flags & BSRF_NO_SNIPS) == 0);
    assex.stylesheet += style_addDelims(assex.replica, pImpl->snippetdelim, (BSRF_flags & BSRF_NO_DELIMS) == 0);
  }
  if ((BSRF_flags & BSRF_NO_TTL_LABELS) == 0)
    assex.stylesheet += style_addLabels(assex.replica, pImpl->clrex, pImpl->labelPaddingPG, pImpl->mms, pImpl->mmscount, pImpl->snippetron);
  if ((BSRF_flags & BSRF_NO_TTB_BUTTONS) == 0)
    assex.stylesheet += style_addButtons(assex.replica, pImpl->clrex, BSRF_flags & BSRF_NO_COLORED_BUTTONS, BSRF_flags & BSRF_NO_CONTRAST_BUTTONS, pImpl->mms, pImpl->mmscount, pImpl->snippetron);
   
  pImpl->m_hash[name] = assex;
  pImpl->snippetitemscount = 0;
  pImpl->c_current_name = name;
  pImpl->c_current_assex = &pImpl->m_hash[name];
  
  return *this;
}


BSStyleConstructor& BSStyleConstructor::operator[](const QString& name)
{
  return at(name);
}

BSStyleConstructor& BSStyleConstructor::at(const QString& name)
{
  pImpl->c_current_name = name;
  Q_ASSERT(pImpl->m_hash.contains(name));
  pImpl->c_current_assex = &pImpl->m_hash[name];
  return *this;
}


////////////////////////////////////////////////
////////////////////////////////////////////////


//BSStyleConstructor& operator <<(BSStyleConstructor& a, const bss_patchframe_t& f)
//{
//  Q_ASSERT(a.pImpl->c_dscount == 0);
////  if (a.pImpl->snip[ANY_FRAME].isEmpty() == true) ???
//  if (f.color_as_rgb)
//  {
//    a.pImpl->m_hash[a.pImpl->c_name].stylesheet += QString(
//          ".QFrame[lineWidth='%1'] { border: %2px solid #%3; border-radius:%4px; }" SSNL)
//          .arg(f.declared_border).arg(f.factic_border).arg(f.bordercolor_rgb, SSFMT).arg(f.borderradius);
//  }
//  else
//  {
//    a.pImpl->m_hash[a.pImpl->c_name].stylesheet += QString(
//          ".QFrame[lineWidth='%1'] { border: %2px solid; %3; border-radius:%4px; }" SSNL)
//          .arg(f.declared_border).arg(f.factic_border).arg(f.bordercolor_str).arg(f.borderradius);
//  }
//  return a;
//}


//BSStyleConstructor& operator <<(BSStyleConstructor& a, const bss_patchgroupbox_t& f)
//{
//  Q_ASSERT(a.pImpl->c_dscount == 0);
//  a.pImpl->m_hash[a.pImpl->c_name].stylesheet += 
//      QString(".QGroupBox::title { color: #%1; %2; } " SSNL).arg(f.title, SSFMT).arg(f.titlesnip);
  
//  if (f.color_as_rgb)
//  {
//    a.pImpl->m_hash[a.pImpl->c_name].stylesheet += QString(
//          ".QGroupBox { border: %1px solid #%2; border-radius: %3px; } " SSNL)
//          .arg(f.factic_border).arg(f.bordercolor_rgb, SSFMT).arg(f.borderradius);
//  }
//  else
//  {
//    a.pImpl->m_hash[a.pImpl->c_name].stylesheet += QString(
//          ".QGroupBox { border: %1px solid; %2; border-radius: %3px; } " SSNL)
//          .arg(f.factic_border).arg(f.bordercolor_str).arg(f.borderradius);
//  }
//  return a;
//}


void BSStyleConstructor::toCurrentStyle(const QString& s)
{
  pImpl->c_current_assex->stylesheet += s + "\n";
}
BSStyleConstructor& operator <<(BSStyleConstructor& a, const QString& s){   a.toCurrentStyle(s);  return a;   }

void BSStyleConstructor::toEachStyle(const QString& s)
{
  QList<QString> keys = pImpl->m_hash.keys();
  for (int i=0; i<keys.count(); i++)
    at(keys[i]).toCurrentStyle(s);
}
void operator *= (BSStyleConstructor& a, const QString& s){ a.toEachStyle(s); }


/////////////////////////////////////




static bss_snippetron_t  merge_snippetrons_inplace(const bss_snippetron_t& itemspt, const bss_snippetron_t& cpyspt, int prioritymask_cpy, int prioritymask_ban)
{
#define RESOLVE_MERGING(field, BSSP_)       if ((prioritymask_ban & BSSP_) == 0) \
                                            { \
                                              if (!isEmpty(cpyspt.field) && (prioritymask_cpy & BSSP_ || isEmpty(itemspt.field))) \
                                                result.field = cpyspt.field; \
                                              else \
                                                result.field = itemspt.field; \
                                            }
  bss_snippetron_t result;
  RESOLVE_MERGING(font, BSSP_FONT);
  RESOLVE_MERGING(size, BSSP_SIZE);
  RESOLVE_MERGING(snipexplicit, BSSP_SNIPPET);
  RESOLVE_MERGING(margin, BSSP_MARGIN);
  RESOLVE_MERGING(padding, BSSP_PADDING);
  RESOLVE_MERGING(border, BSSP_BORDER);
  return result;
}


struct  snippair_t
{
  QString head;
  QString body;         // without {}
  bool    ownfont;
};

inline int getMergnigMaskCPY(int flag_item_mering)
{
  int result = 0;
  if (flag_item_mering & BIM_MERGE_PRIOR_SNIPS)
  {
    result = 0xFF;
    result &= flag_item_mering & BIM_MERGE_INVPRIOR_FONT ? ~BSSP_FONT : 0xFF;
    result &= flag_item_mering & BIM_MERGE_INVPRIOR_SNIPPET ? ~BSSP_SNIPPET : 0xFF;
    result &= flag_item_mering & BIM_MERGE_INVPRIOR_MARGIN ? ~BSSP_MARGIN : 0xFF;
    result &= flag_item_mering & BIM_MERGE_INVPRIOR_PADDING ? ~BSSP_PADDING : 0xFF;
  }
  return result;
}

inline int getMergingMaskBAN(int flag_item_mering)
{
  int result = 0;
  result |= flag_item_mering & BIM_MERGE_OFF_FONT ? BSSP_FONT : 0;
  result |= flag_item_mering & BIM_MERGE_OFF_SNIPPET ? BSSP_SNIPPET : 0;
  result |= flag_item_mering & BIM_MERGE_OFF_MARGIN ? BSSP_MARGIN : 0;
  result |= flag_item_mering & BIM_MERGE_OFF_PADDING ? BSSP_PADDING : 0;
  return result;
}

void BSStyleConstructor::toCurrentStyle(const bss_item_snippetron_t& is)
{
  QVector<snippair_t>  exsnip;
  
  {
    int prior_type = is.pref.priority & 0xF, merge_type = is.pref.merge_priority & 0xF000;
    if (prior_type == bss_item_prefix_t::PRIOR_OFF)
    {
      snippair_t sp = { is.pref.capture, "", false };
      append_snippetron(is.spt, pImpl->c_current_assex->colorset, &sp.body);
      exsnip.push_back(sp);
    }
    else if (prior_type == bss_item_prefix_t::PRIOR_SIB)
    {
      snippair_t sp = { is.pref.capture, "", !isEmpty(pImpl->snippetron[is.pref.merge_target].font) };
      bss_snippetron_t  cpy = merge_type == BIM_MERGE_ONLY_ITEM ? is.spt : 
                                  merge_snippetrons_inplace(is.spt, pImpl->snippetron[is.pref.merge_target], 
                                    getMergnigMaskCPY(is.pref.merge_priority), getMergingMaskBAN(is.pref.merge_priority));
      append_snippetron(cpy, pImpl->c_current_assex->colorset, &sp.body);
      exsnip.push_back(sp);
    }
    else if (prior_type == bss_item_prefix_t::PRIOR_PUSHBUTTON || 
             prior_type == bss_item_prefix_t::PRIOR_PUSHBUTTON_CHECKED_UNCHECKED || 
             prior_type == bss_item_prefix_t::PRIOR_PUSHBUTTON_CHECKED_ONLY || 
             prior_type == bss_item_prefix_t::PRIOR_PUSHBUTTON_FLAT)
    {
      SNIPPET_INSIDE_BRACES sips[] = { ANY_PUSHBUTTON, ANY_PUSHBUTTON_FLAT, ANY_PUSHBUTTON_CHECKED, ANY_PUSHBUTTON_PRESSING };
      const char* detailing[] = { "", ":flat", ":checked", ":pressed" };
      int sips_idx[] = { 0, 3, -1 };
      int sips_ckf_idx[] = { 0, 2, 3, -1 };
      int sips_cko_idx[] = { 2, -1 };
      int sips_flat_idx[] = { 1, 3, -1 };
      int* psidx =  prior_type == bss_item_prefix_t::PRIOR_PUSHBUTTON_CHECKED_UNCHECKED? sips_ckf_idx : 
                    prior_type == bss_item_prefix_t::PRIOR_PUSHBUTTON_CHECKED_ONLY? sips_cko_idx : 
                    prior_type == bss_item_prefix_t::PRIOR_PUSHBUTTON_FLAT? sips_flat_idx : 
                                                                                         sips_idx;
      
      for (int i=0; psidx[i] != -1; i++)
      {
        SNIPPET_INSIDE_BRACES sib = sips[psidx[i]];
        snippair_t sp = { is.pref.capture + detailing[psidx[i]], "", !isEmpty(pImpl->snippetron[sib].font) };
        bss_snippetron_t  cpy = merge_type == BIM_MERGE_ONLY_ITEM ? is.spt : 
                                    merge_snippetrons_inplace(is.spt, pImpl->snippetron[sib], 
                                      getMergnigMaskCPY(is.pref.merge_priority), getMergingMaskBAN(is.pref.merge_priority));
        append_snippetron(cpy, pImpl->c_current_assex->colorset, &sp.body);
        exsnip.push_back(sp);
      }
    }
  }
      
  for (unsigned int i=0; i<pImpl->mmscount; i++)
  {
    if (is.pref.applymods == false && i > 0)
      break;
    for (int j=0; j<exsnip.count(); j++)
    {
      QString head_full = /*(is.pref.tauid > 0? "." : "") + */exsnip[j].head + 
                          (is.pref.tauid > 0? QString("[T='%1'] ").arg(is.pref.tauid | pImpl->mms[i].code) : "");
      QString body_full = exsnip[j].body + pImpl->mms[i].snip_size + (exsnip[j].ownfont? "" : pImpl->mms[i].snip_font);
      pImpl->c_current_assex->stylesheet += head_full + " { " + body_full + " } \n";
    } // for exsnip
  } // for mms
  
}
BSStyleConstructor& operator <<(BSStyleConstructor& a, const bss_item_snippetron_t& bs){   a.toCurrentStyle(bs);  return a;   }

void BSStyleConstructor::toEachStyle(const bss_item_snippetron_t& bs)
{
  QList<QString> keys = pImpl->m_hash.keys();
  for (int i=0; i<keys.count(); i++)
  {
    at(keys[i]).toCurrentStyle(bs);
  }
}
BSStyleConstructor& operator *= (BSStyleConstructor& a, const bss_item_snippetron_t& bs){ a.toEachStyle(bs); return a; }
