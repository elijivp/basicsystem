#include "bsqstylegen.h"

#include <QHash>
#include <QDebug>

//#define SSNL
#define SSNL "\n"

struct  modder_t
{
  int       code;
  QString   stylesub;
};

static bool extract_font(const bss_snippet_font_t& snip, QString* result)
{
  result->clear();
  if (snip.family)
    *result += QString("font-family: %1; ").arg(snip.family);
  if (snip.size)
    *result += QString("font-size: %1px; ").arg(snip.size);
  if (snip.weight)
    *result += QString("font-weight: %1; ").arg(snip.weight);
  return !result->isEmpty();
}

static bool extract_snippet(const bss_snippet_t& snip, const sscolorset_t& cs, QString* result)
{
  if (snip.code.isEmpty())
  {
    result->clear();
    return false;
  }
  
  if (snip.funcscount == 0)
    *result = snip.code;
  else if (snip.funcscount == 1)
    *result = snip.code.arg(snip.funcs[0](cs), SSFMT);
  else if (snip.funcscount == 2)
    *result = snip.code.arg(snip.funcs[0](cs), SSFMT).arg(snip.funcs[1](cs), SSFMT);
  else if (snip.funcscount == 3)
    *result = snip.code.arg(snip.funcs[0](cs), SSFMT).arg(snip.funcs[1](cs), SSFMT).arg(snip.funcs[2](cs), SSFMT);
  else if (snip.funcscount == 4)
    *result = snip.code.arg(snip.funcs[0](cs), SSFMT).arg(snip.funcs[1](cs), SSFMT).arg(snip.funcs[2](cs), SSFMT).arg(snip.funcs[3](cs), SSFMT);
  else if (snip.funcscount == 5)
    *result = snip.code.arg(snip.funcs[0](cs), SSFMT).arg(snip.funcs[1](cs), SSFMT).arg(snip.funcs[2](cs), SSFMT).arg(snip.funcs[3](cs), SSFMT)
      .arg(snip.funcs[4](cs), SSFMT);
  else if (snip.funcscount == 6)
    *result = snip.code.arg(snip.funcs[0](cs), SSFMT).arg(snip.funcs[1](cs), SSFMT).arg(snip.funcs[2](cs), SSFMT).arg(snip.funcs[3](cs), SSFMT)
      .arg(snip.funcs[4](cs), SSFMT).arg(snip.funcs[5](cs), SSFMT);
  else if (snip.funcscount == 7)
    *result = snip.code.arg(snip.funcs[0](cs), SSFMT).arg(snip.funcs[1](cs), SSFMT).arg(snip.funcs[2](cs), SSFMT).arg(snip.funcs[3](cs), SSFMT)
      .arg(snip.funcs[4](cs), SSFMT).arg(snip.funcs[5](cs), SSFMT).arg(snip.funcs[6](cs), SSFMT);
  else if (snip.funcscount == 8)
    *result = snip.code.arg(snip.funcs[0](cs), SSFMT).arg(snip.funcs[1](cs), SSFMT).arg(snip.funcs[2](cs), SSFMT).arg(snip.funcs[3](cs), SSFMT)
      .arg(snip.funcs[4](cs), SSFMT).arg(snip.funcs[5](cs), SSFMT).arg(snip.funcs[6](cs), SSFMT).arg(snip.funcs[7](cs), SSFMT);
  return true;
}


struct bss_antisnippetron_t
{
  QString   font;
  QString   snipexplicit;
  QString   margin;
  QString   padding;
  QString   border;
  bss_antisnippetron_t(
      const QString& _font=QString(), 
      const QString& _snipexplicit=QString(), 
      const QString& _margin=QString(), 
      const QString& _padding=QString(), 
      const QString& _border=QString()): font(_font), snipexplicit(_snipexplicit), margin(_margin), padding(_padding), border(_border){}
};

static bool test_snippetron(const bss_snippetron_t& snippetron)
{
  return !isEmpty(snippetron.font) || !isEmpty(snippetron.snipexplicit) || snippetron.margin.sideuse || snippetron.padding.sideuse || !isEmpty(snippetron.border);
}

static bool extract_snippetron(const bss_snippetron_t& snippetron, const bss_antisnippetron_t& antisnippetron, const sscolorset_t& cs, QString* result/*, int parentlen=0*/)
{
  QString result_font, result_snipexplicit, result_margin, result_padding, result_border;
  extract_font(snippetron.font, &result_font);
  extract_snippet(snippetron.snipexplicit, cs, &result_snipexplicit);
  
  static const char*  side[] = {  "left", "top", "right", "bottom"  };
  for (int i=0; i<4; i++)
  {
    if ((snippetron.margin.sideuse & 1<<i) == 0)
      continue;
    result_margin += QString("margin-%1: %2px; ").arg(side[i]).arg(snippetron.margin.sideaddix[i]);
  }
  for (int i=0; i<4; i++)
  {
    if ((snippetron.padding.sideuse & 1<<i) == 0)
      continue;
    result_padding += QString("padding-%1: %2px; ").arg(side[i]).arg(snippetron.padding.sideaddix[i]);
  }
  
  if (snippetron.border.sideuse)
  {
    if (snippetron.border.sideuse & bss_snippet_border_t::SU_LOOKS_LIKE_SAME)
    {
      QString snip;
      extract_snippet(snippetron.border.snippet[0], cs, &snip);
      result_border += QString("border: %1px solid %2; ").arg(snippetron.border.sidelen[0]).arg(snip);
//      else
//      {
//        for (int i=0; i<4; i++)
//        {
//          QString snip;
//          extract_snippet(snippetron.border.snippet[i], cs, &snip);
//          result_border += QString("\n  border-%1-color: %2; ").arg(side[i]).arg(snip);
//        }
//      }
    }
    else
    {
      for (int i=0; i<4; i++)
      {
        if ((snippetron.border.sideuse & 1<<i) == 0)
          continue;
        if (snippetron.border.sidelen[i] == 0)
          result_border += QString("\n  border-%1: none; ").arg(side[i]);
        else
        {
          QString snip;
          extract_snippet(snippetron.border.snippet[i], cs, &snip);
          result_border += QString("\n  border-%1: %2px solid %3; ").arg(side[i]).arg(snippetron.border.sidelen[i]).arg(snip);
        }
      }
    }
    
    if (snippetron.border.sideuse & bss_snippet_border_t::SU_RADIUS)
    {
      result_border += QString("border-radius: %1px; ").arg(snippetron.border.radlen);
    }
  }
  result->clear();
  result->append(!result_font.isEmpty() ? result_font : !antisnippetron.font.isEmpty()? antisnippetron.font : "");
  result->append(!result_snipexplicit.isEmpty() ? result_snipexplicit : !antisnippetron.snipexplicit.isEmpty()? antisnippetron.snipexplicit : "");
  result->append(!result_margin.isEmpty() ? result_margin: !antisnippetron.margin.isEmpty()? antisnippetron.margin: "");
  result->append(!result_padding.isEmpty() ? result_padding: !antisnippetron.padding.isEmpty()? antisnippetron.padding: "");
  result->append(!result_border.isEmpty() ? result_border: !antisnippetron.border.isEmpty()? antisnippetron.border: "");
  return !result->isEmpty();
}

static bool extract_snippetron(const bss_snippetron_t& snip, const sscolorset_t& cs, QString* result/*, int parentlen=0*/)
{
  return extract_snippetron(snip, bss_antisnippetron_t(), cs, result/*, parentlen*/);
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
  sizemods_t    mods_X, mods_L, mods_S;
  modder_t      mms[1+4+8];
  unsigned int  mmscount;   // always >= 1
  
  bss_snippetron_t      snippetron[_DS_COUNT];
  bss_snippet_delim_t   snippetdelim[2][_TTD_COUNT];
public:
  QString           c_current_name;
  ass_ex_t*         c_current_assex;
public:
  
  void    append(ass_ex_t* assex, const QString& s);
  void    append(ass_ex_t* assex, const bss_button_t& s);
};


void BSStylePrivate::append(ass_ex_t* assex, const QString& s)
{
  assex->stylesheet += s + "\n";
}

void BSStylePrivate::append(ass_ex_t* assex, const bss_button_t& b)
{
  QString exsnip[4];
  if (b.applysips & bss_button_t::SIB_APPLY_PUSHBUTTON)
  {
    extract_snippetron(snippetron[ANY_PUSHBUTTON], assex->colorset, &exsnip[0]);
    extract_snippetron(snippetron[ANY_PUSHBUTTON_FLAT], assex->colorset, &exsnip[1]);
  }
  if (b.applysips & bss_button_t::SIB_APPLY_PUSHBUTTON_CHECKED)
    extract_snippetron(snippetron[ANY_PUSHBUTTON_CHECKED], assex->colorset, &exsnip[2]);
  if (b.applysips & bss_button_t::SIB_APPLY_PUSHBUTTON_PRESSING)
    extract_snippetron(snippetron[ANY_PUSHBUTTON_PRESSING], assex->colorset, &exsnip[3]);
      
  
  for (unsigned int i=0; i<mmscount; i++)
  {
    if (b.tmodscount != -1)
    {
      if (b.tmodscount > 0)
      {
        bool found=false;
        for (int j=0; j<b.tmodscount; j++)
          if (b.tmods[j] == mms[i].code)
          {
            found = true;
            break;
          }
        if (!found)
          continue;
      }
      else if (i > 0)
        break;
    }
    
    // 1. standard instance
    if (b.isflat == false)
      assex->stylesheet += QString("QPushButton[T='%1'] { %2; %3; %4; }" SSNL)
                   .arg(b.tauid | mms[i].code).arg(b.snippet).arg(mms[i].stylesub).arg(exsnip[0]);
    else
      assex->stylesheet += QString("QPushButton:flat [T='%1']{ %2; %3; %4; }" SSNL)
                   .arg(b.tauid | mms[i].code).arg(b.snippet).arg(mms[i].stylesub).arg(exsnip[1]);
    
    // 2. checked instance
    if (b.snippet_checked.isEmpty() == false || exsnip[2].isEmpty() == false)
      assex->stylesheet += QString("QPushButton:checked[T='%1'] { %2; %3; %4; }" SSNL)
                   .arg(b.tauid | mms[i].code).arg(b.snippet_checked).arg(mms[i].stylesub).arg(exsnip[2]);
    
    // 3. pressing instance
    if (exsnip[3].isEmpty() == false)
      assex->stylesheet += QString("QPushButton:pressed[T='%1'] { %2 }" SSNL)
                   .arg(b.tauid | mms[i].code).arg(exsnip[3]);
  }
}


BSStyle::BSStyle()
{
  pImpl = new BSStylePrivate;
  pImpl->implicitFlags = 0;
  pImpl->labelPaddingPG = 32;
  pImpl->mmscount = 0;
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
    "QWidget { selection-background-color: #%1 }" SSNL// FOCUS /*selection-color: blue;  TEXT!!*/ 
              ).arg(cs.bg,SSFMT).arg(cs.fg,SSFMT).arg(cs.fg_shadow,SSFMT);
  
  if (usesnips)
  {
    QString snipcode;
    if (extract_snippetron(snips[ANY_LABEL], cs, &snipcode))
      result += QString("QLabel { %1; }" SSNL).arg(snipcode);
#if 0
    if (extract_snippetron(snips[ANY_PUSHBUTTON], cs, &snipcode))
      result += QString(".QPushButton { %1; }" SSNL).arg(snipcode);
    if (extract_snippetron(snips[ANY_PUSHBUTTON_CHECKED], cs, &snipcode))
      result += QString(".QPushButton:checked { %1; }" SSNL).arg(snipcode);
    if (extract_snippetron(snips[ANY_PUSHBUTTON_FLAT], cs, &snipcode))
      result += QString(".QPushButton:flat { %1; }" SSNL).arg(snipcode);
    else
      result += QString(".QPushButton:flat { background-color: #%1; color: #%2; border: none; }" SSNL).arg(cs.bg,SSFMT).arg(cs.fg,SSFMT);
#else
    if (extract_snippetron(snips[ANY_PUSHBUTTON], cs, &snipcode))
      result += QString("QPushButton { %1; }" SSNL).arg(snipcode);
    if (extract_snippetron(snips[ANY_PUSHBUTTON_CHECKED], cs, &snipcode))
      result += QString("QPushButton:checked { %1; }" SSNL).arg(snipcode);
    if (extract_snippetron(snips[ANY_PUSHBUTTON_PRESSING], cs, &snipcode))
      result += QString("QPushButton:pressed { %1; }" SSNL).arg(snipcode);
    if (extract_snippetron(snips[ANY_PUSHBUTTON_FLAT], cs, &snipcode))
      result += QString("QPushButton:flat { %1; }" SSNL).arg(snipcode);
    else
      result += QString("QPushButton:flat { background-color: #%1; color: #%2; border: none; }" SSNL).arg(cs.bg,SSFMT).arg(cs.fg,SSFMT);
#endif
    if (extract_snippetron(snips[ANY_COMBOBOX], cs, &snipcode))
      result += QString("QComboBox { %1; }" SSNL).arg(snipcode);
//    result += QString("QComboBox QAbstractItemView { background: #%1; color: #%2; }" SSNL).arg(cs.lbl_full, SSFMT).arg(cs.lbl_full, SSFMT);
//    result += QString("QComboBox::drop-down { background: #%1; color: #%2; }" SSNL).arg(cs.ag, SSFMT).arg(cs.lbl_full, SSFMT);
//    result += QString("QComboBox:on { background-color: #%1; color: #%2; }" SSNL).arg(cs.ag, SSFMT).arg(cs.lbl_full, SSFMT);
    if (extract_snippetron(snips[ANY_SPINBOX], cs, &snipcode))
      result += QString("QSpinBox { %1; }" SSNL
                        "QDoubleSpinBox { %1; }" SSNL).arg(snipcode);
    if (extract_snippetron(snips[ANY_LINEEDIT], cs, &snipcode))
      result += QString("QLineEdit { %1; }" SSNL).arg(snipcode);
    if (extract_snippetron(snips[ANY_TEXTEDIT], cs, &snipcode))
      result += QString("QTextEdit { %1; }" SSNL).arg(snipcode);
  }
  
  result += QString(
    "QMenu { border: 1px solid #%1; }" SSNL
    "QCheckBox:disabled { color: #%2; } " SSNL
    ).arg(cs.el_def_input_background,SSFMT).arg(cs.fg,SSFMT);
  
  if (usesnips)
  {
    QString snipcode;
    if (extract_snippetron(snips[ANY_SLIDERGROOVE_HORZ], cs, &snipcode))
      result += QString("QSlider::groove:horizontal { %1; }" SSNL).arg(snipcode);
    else
      result += QString("QSlider::groove:horizontal { background: #%1; height: 4px; border: 1px solid #%2; margin: 6px 0; }" SSNL).arg(cs.bg,SSFMT).arg(cs.fg_shadow,SSFMT);
    if (extract_snippetron(snips[ANY_SLIDERGROOVE_VERT], cs, &snipcode))
      result += QString("QSlider::groove:vertical { %1; }" SSNL).arg(snipcode);
    else
      result += QString("QSlider::groove:vertical { background: #%1; height: 4px; border: 1px solid #%2; margin: 6px 0; }" SSNL).arg(cs.bg,SSFMT).arg(cs.fg_shadow,SSFMT);
    
    if (extract_snippetron(snips[ANY_SLIDERHANDLE_HORZ], cs, &snipcode))
      result += QString("QSlider::handle:horizontal { %1; }" SSNL).arg(snipcode);
    else
      result += QString("QSlider::handle:horizontal { background: #%1; border: 1px solid #%2; width: 8px; margin: -6px 0; border-radius: 2px; }" SSNL).arg(cs.fg,SSFMT).arg(cs.fg_shadow,SSFMT);
    if (extract_snippetron(snips[ANY_SLIDERHANDLE_VERT], cs, &snipcode))
      result += QString("QSlider::handle:vertical { %1; }" SSNL).arg(snipcode);
    else
      result += QString("QSlider::handle:vertical { background: #%1; border: 1px solid #%2; width: 8px; margin: -6px 0; border-radius: 2px; }" SSNL).arg(cs.fg,SSFMT).arg(cs.fg_shadow,SSFMT);
    
    
//    "QHeaderView { border-bottom: 2px solid #%3; border-left: none; border-right: none; border-top: none; min-height: 28;  }" SSNL
    
    result += QString(
      "QTableWidget::item { background-color: #%1; border-color: #%3 }" SSNL
      "QTableWidget::item:selected { background-color: #%1; border: 1px solid #%2; border-left: none; border-right: none; }" SSNL
      ).arg(cs.bg,SSFMT).arg(cs.fg,SSFMT).arg(cs.fg_shadow,SSFMT);
    if (extract_snippetron(snips[ANY_TABLEHEADER], cs, &snipcode))
      result += QString("QHeaderView::section { %1; }" SSNL
                        "QTableCornerButton::section { %1; }" SSNL
                        ).arg(snipcode);
    else
      result += QString("QHeaderView::section { background-color:  #%1; border: 1px solid #%2; margin: -1px 0px 0px -1px; }" SSNL
                        "QTableCornerButton::section { background-color:  #%1; border: 1px solid #%2; margin: -1px 0px 0px -1px;  }" SSNL
                        ).arg(cs.bg,SSFMT).arg(cs.fg_shadow,SSFMT);
    
    if (extract_snippetron(snips[ANY_SCROLLGROOVE_HORZ], cs, &snipcode))
      result += QString("QScrollBar:horizontal { %1; }" SSNL).arg(snipcode);
    else
      result += QString("QScrollBar:horizontal { background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #%1, stop: 0.25 #%1, stop:0.3 #%2 stop:0.7 #%2 stop:0.75 #%1  stop:1.0 #%1); }" SSNL
                        ).arg(cs.bg,SSFMT).arg(cs.el_def_border,SSFMT);
    if (extract_snippetron(snips[ANY_SCROLLHANDLE_HORZ], cs, &snipcode))
      result += QString("QScrollBar::handle:horizontal { %1; }" SSNL).arg(snipcode);
    else
      result += QString("QScrollBar::handle:horizontal { background-color: #%1; min-width: 60px; border: 2px solid #%2; }" SSNL
                        ).arg(cs.fg,SSFMT).arg(cs.fg_shadow,SSFMT);
    if (extract_snippetron(snips[ANY_SCROLLGROOVE_VERT], cs, &snipcode))
      result += QString("QScrollBar:vertical { %1; }" SSNL).arg(snipcode);
    else
      result += QString("QScrollBar:vertical { background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #%1, stop: 0.25 #%1, stop:0.3 #%2 stop:0.7 #%2 stop:0.75 #%1  stop:1.0 #%1); }" SSNL
                        ).arg(cs.bg,SSFMT).arg(cs.el_def_border,SSFMT);
    if (extract_snippetron(snips[ANY_SCROLLHANDLE_VERT], cs, &snipcode))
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
  }
  
  {
    QString snipcode;
    bool anyframe_snippetron = test_snippetron(snips[ANY_FRAME]);
    SNIPPET_INSIDE_BRACES frame_ds[] = {  FRAME_LINEWIDTH1, FRAME_LINEWIDTH2, FRAME_LINEWIDTH3, FRAME_LINEWIDTH4, FRAME_LINEWIDTH5, FRAME_LINEWIDTH6  };
    for (unsigned int i=0; i<sizeof(frame_ds)/sizeof(SNIPPET_INSIDE_BRACES); i++)
    {
      if (extract_snippetron(snips[frame_ds[i]], cs, &snipcode))
        result += QString(".QFrame[lineWidth='%1'] { %2; }" SSNL).arg(i+1).arg(snipcode);
      else if (!anyframe_snippetron)
      {
        result += QString(".QFrame[lineWidth='%1'] { border: %1px solid; }" SSNL).arg(i+1);
      }
    }
    if (extract_snippetron(snips[ANY_FRAME], cs, &snipcode))
      result += QString(".QFrame { %1; }" SSNL).arg(snipcode);
    
    
    
    
    if (extract_snippetron(snips[ANY_GROUPBOX_HEADER], cs, &snipcode))
      result += QString(".QGroupBox::title { %1; }" SSNL).arg(snipcode);
    if (extract_snippetron(snips[ANY_GROUPBOX], cs, &snipcode))
      result += QString(".QGroupBox { %1; }" SSNL).arg(snipcode);
    
    if (extract_snippetron(snips[ANY_DIALOG_BASIC], cs, &snipcode))
      result += QString(".QDialog { %1; }" SSNL).arg(snipcode);
    if (extract_snippetron(snips[ANY_DIALOG], cs, &snipcode))
      result += QString("QDialog { %1; }" SSNL).arg(snipcode);
  }
  
  for (unsigned int i=1; i<mmscount; i++)
  {
    result += QString("QPushButton[T='%1']{ %2 } " SSNL
                      "QPushButton:checked[T='%1']{ %2 } " SSNL)
                           .arg(0 | mms[i].code).arg(mms[i].stylesub);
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
      if (usesnips == true && snips[0][i].sideuse != 0 && extract_snippet(snips[0][i].snippet, cs, &snipcode))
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
      if (usesnips == true && snips[1][i].sideuse != 0 && extract_snippet(snips[1][i].snippet, cs, &snipcode))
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
    extract_snippetron(snips[ONLY_LABEL_CAPTION], cs, &snip);
    
    QString padstr(QString("padding-left: %1; ").arg(padding));
    
    for (unsigned int i=0; i<mmscount; i++)
    {
      result += QString("QLabel[T='%1'] { color: #%2; %3; %4; } " SSNL).arg(TTL_FULL | mms[i].code).arg(cs.lbl_full,SSFMT).arg(snip).arg(mms[i].stylesub);
      result += QString("QLabel[T='%1'] { color: #%2; %3; %4; } " SSNL).arg(TTL_TITLE | mms[i].code).arg(cs.lbl_title,SSFMT).arg(snip).arg(mms[i].stylesub);
      result += QString("QLabel[T='%1'] { color: #%2; %3; %4; } " SSNL).arg(TTL_CAPTURE | mms[i].code).arg(cs.lbl_capture, SSFMT).arg(snip).arg(mms[i].stylesub);
      result += QString("QLabel[T='%1'] { color: #%2; %3; %4; } " SSNL).arg(TTL_SUBTITLE | mms[i].code).arg(cs.lbl_subtitle,SSFMT).arg(snip).arg(mms[i].stylesub);
      result += QString("QLabel[T='%1'] { color: #%2; %3; %4; } " SSNL).arg(TTL_MEDTITLE | mms[i].code).arg(cs.lbl_medtitle,SSFMT).arg(snip).arg(mms[i].stylesub);
      result += QString("QLabel[T='%1'] { color: #%2; %3; %4; %5; } " SSNL).arg(TTL_FULL_PG | mms[i].code).arg(cs.lbl_full,SSFMT).arg(snip).arg(mms[i].stylesub).arg(padstr);
      result += QString("QLabel[T='%1'] { color: #%2; %3; %4; %5; } " SSNL).arg(TTL_TITLE_PG | mms[i].code).arg(cs.lbl_title,SSFMT).arg(snip).arg(mms[i].stylesub).arg(padstr);
      result += QString("QLabel[T='%1'] { color: #%2; %3; %4; %5; } " SSNL).arg(TTL_CAPTURE_PG | mms[i].code).arg(cs.lbl_capture, SSFMT).arg(snip).arg(mms[i].stylesub).arg(padstr);
      result += QString("QLabel[T='%1'] { color: #%2; %3; %4; %5; } " SSNL).arg(TTL_SUBTITLE_PG | mms[i].code).arg(cs.lbl_subtitle,SSFMT).arg(snip).arg(mms[i].stylesub).arg(padstr);
      result += QString("QLabel[T='%1'] { color: #%2; %3; %4; %5; } " SSNL).arg(TTL_MEDTITLE_PG | mms[i].code).arg(cs.lbl_medtitle,SSFMT).arg(snip).arg(mms[i].stylesub).arg(padstr);
    }
  }
  
  snip.clear();
  if (extract_snippetron(snips[ONLY_LABEL_BORDERED], cs, &snip) == false)
    snip = QString("border: 1px solid #%1; border-radius: 2px;").arg(cs.el_def_border,SSFMT);
  extract_snippetron(snips[ONLY_LABEL_BORDERED_INVISIBLE], cs, &snipinv);
  
  result += QString("QLabel[T='%1'] { color: #%2; %3 } " SSNL
                    "QLabel:disabled[T='%1'] { color: #%4; }" SSNL).arg(TTL_BORDERED).arg(cs.lbl_title,SSFMT).arg(snip).arg(cs.lbl_disabled,SSFMT);
  result += QString("QLabel[T='%1'] { color: #%2; %3 } " SSNL
                    "QLabel:disabled[T='%1'] { color: #%4; }" SSNL).arg(TTL_BORDERED_INVISIBLE).arg(cs.lbl_title,SSFMT).arg(snipinv).arg(cs.lbl_disabled,SSFMT);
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
  
  result += QString("QLabel[T='%1'] { color: #%2; font-size: 28pt } " SSNL).arg(TTL_MEGAMARKUP).arg(cs.lbl_full,SSFMT);
  result += QString("QLabel[T='%1'] { color: #EE0000; border: 1px solid #990000 } " SSNL).arg(TTL_CRITICAL);
  
//??????????  result += QString("QGroupBox::title { subcontrol-origin: border;  subcontrol-position: top left; padding: 8px 4px; color: #%2; } " SSNL).arg(cs.lbl_title,SSFMT);
  snip.clear();
//  if (extract_snippet(snips[ANY_GROUPBOX_TITLE], cs, &snip))
//    result += QString("QGroupBox::title { %1; }" SSNL).arg(snip);
  
  for (unsigned int i=1; i<mmscount; i++)
  {
    result += QString("QSpinBox[T='%1']{ %3 } " SSNL
                      "QDoubleSpinBox[T='%1']{ %3 } " SSNL
                      )
                      .arg(0 | mms[i].code).arg(mms[i].stylesub);
  }
  
  return result;
}


static QString style_addPatches(const sscolorset_ex_t& cs, unsigned int patchescount, const bss_snippet_t patches[])
{
  QString result, snip;
  for (unsigned int i=0; i<patchescount; i++)
  {
    extract_snippet(patches[i], cs, &snip);
    result += snip + SSNL;
  }
  return result;
}



inline QString _style_button(ssrgb_t selfcolor, int tauid_simple, int tauid_checked, const modder_t& mms, const sscolorset_ex_t& cs, QString snip_pressing, ssrgb_t pressed_text_color)
{
  QString result;
  result += QString("QPushButton[T='%1']{ background-color: #%2; %3 color: #%4; } " SSNL).arg(tauid_simple | mms.code).arg(selfcolor, SSFMT).arg(mms.stylesub).arg(pressed_text_color, SSFMT);
  if (!snip_pressing.isEmpty())
    result += QString("QPushButton:pressed[T='%1']{ %2 } " SSNL).arg(tauid_simple | mms.code).arg(snip_pressing);
  
  result += QString("QPushButton[T='%1']{ %3 } " SSNL
                    "QPushButton:checked[T='%1']{ background-color: #%2; %3 color: #%4; } " SSNL)
                    .arg(tauid_checked | mms.code).arg(selfcolor, SSFMT).arg(mms.stylesub).arg(pressed_text_color, SSFMT);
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
  result += QString("QPushButton[T='%1']{ background-color: #%2;  %3 } " SSNL)
            .arg(tauid_friend | mms.code).arg(mvsign_friend(cs.bg, friendcolor, cs.direction), SSFMT).arg(mms.stylesub);
  result += QString("QPushButton:checked[T='%1']{ background-color: #%2; %3; color: #%4; } " SSNL)
            .arg(tauid_friend | mms.code).arg(selfcolor, SSFMT).arg(mms.stylesub).arg(colorfg, SSFMT);
  if (!snip_pressing.isEmpty())
    result += QString("QPushButton:pressed[T='%1']{ %2 } " SSNL).arg(tauid_friend | mms.code).arg(snip_pressing);
  return result;
}

static QString style_addButtons(const sscolorset_ex_t& cs, const colorex_t& clrex, bool nocoloredbtns, bool nocontrastbtns, const modder_t mms[], unsigned int mmscount, const bss_snippetron_t snips[])
{
  QString result; /// 501212 cool red color!
  QString snip_pressing;
  extract_snippetron(snips[ANY_PUSHBUTTON_PRESSING], cs, &snip_pressing);
  
  for (unsigned int i=0; i<mmscount; i++)
  {
    if (nocoloredbtns)
    {
      const int coloredlist[] = {       TTB_RED,            TTB_CHECKED_RED,          TTB_RED_FRIEND,
                                        TTB_GREEN,          TTB_CHECKED_GREEN,        TTB_GREEN_FRIEND,
                                        TTB_YELLOW,         TTB_CHECKED_YELLOW,       TTB_YELLOW_FRIEND,
                                        TTB_YELLOWDARK,     TTB_CHECKED_YELLOWDARK,
                                        TTB_GREENDARK,      TTB_CHECKED_GREENDARK,
                                        TTB_ORANGE,         TTB_CHECKED_ORANGE,
                                        TTB_BROWN,          TTB_CHECKED_BROWN
                                };
      
      for (unsigned int c=0; c<sizeof(coloredlist)/sizeof(int); c++)
        result += QString("QPushButton[T='%1']{ %2 } " SSNL).arg(coloredlist[c] | mms[i].code).arg(mms[i].stylesub);
    }
    else
    {
      result += _style_button(clrex.colors_bg[clrex.RED], TTB_RED, TTB_CHECKED_RED, TTB_RED_FRIEND, mms[i], cs, snip_pressing, 0x1F0000);
      result += _style_button(clrex.colors_bg[clrex.GREEN], TTB_GREEN, TTB_CHECKED_GREEN, TTB_GREEN_FRIEND, mms[i], cs, snip_pressing, 0x001F00);
      result += _style_button(clrex.colors_bg[clrex.YELLOW], TTB_YELLOW, TTB_CHECKED_YELLOW, TTB_YELLOW_FRIEND, mms[i], cs, snip_pressing, 0x1F1F00);
      
      result += _style_button(clrex.colors_bg[clrex.YELLOWDARK], TTB_YELLOWDARK, TTB_CHECKED_YELLOWDARK, mms[i], cs, snip_pressing, 0xFFFFFF);
      result += _style_button(clrex.colors_bg[clrex.GREENDARK], TTB_GREENDARK, TTB_CHECKED_GREENDARK, mms[i], cs, snip_pressing, 0xFFFFFF);
      result += _style_button(clrex.colors_bg[clrex.ORANGE], TTB_ORANGE, TTB_CHECKED_ORANGE, mms[i], cs, snip_pressing, 0x000000);
      result += _style_button(clrex.colors_bg[clrex.BROWN], TTB_BROWN, TTB_CHECKED_BROWN, mms[i], cs, snip_pressing, 0xFFFFFF);
    }
    
    if (nocontrastbtns)
    {
      const int contrastedlist[] = {    TTB_CONTRAST_LESS,  TTB_CHECKED_CONTRAST_LESS,
                                        TTB_CONTRAST,       TTB_CHECKED_CONTRAST,
                                        TTB_CONTRAST_GREAT, TTB_CHECKED_CONTRAST_GREAT
                                   };
      
      for (unsigned int c=0; c<sizeof(contrastedlist)/sizeof(int); c++)
      {
        result += QString("QPushButton[T='%1']{ %2 } " SSNL).arg(contrastedlist[c] | mms[i].code).arg(mms[i].stylesub);
//        result += QString("QPushButton:checked[T='%1']{ } " SSNL).arg(contrastedlist[c] | mms[i].code);
//        result += QString("QPushButton:pressed[T='%1']{ } " SSNL).arg(contrastedlist[c] | mms[i].code);
      }
    }
    else
    {
      const int contrast[] = { TTB_CONTRAST, TTB_CONTRAST_LESS, TTB_CONTRAST_GREAT };
      const int contrastc[] = { TTB_CHECKED_CONTRAST, TTB_CHECKED_CONTRAST_LESS, TTB_CHECKED_CONTRAST_GREAT };
      const ssrgb_t concolor[] = { cs.btn_contrast, cs.btn_contrast_less, cs.btn_contrast_great };
      for (unsigned int c=0; c<sizeof(contrast)/sizeof(int); c++)
      {
        result += QString("QPushButton[T='%1']{ background-color: #%2; %3 } " SSNL).arg(contrast[c] | mms[i].code).arg(concolor[c], SSFMT).arg(mms[i].stylesub);
        if (!snip_pressing.isEmpty())
          result += QString("QPushButton:pressed[T='%1']{ %2 } " SSNL).arg(contrast[c] | mms[i].code).arg(snip_pressing);
        
        result += QString("QPushButton[T='%1']{ %3 } " SSNL
                          "QPushButton:checked[T='%1']{ background-color: #%2; %3 } " SSNL
                          ).arg(contrastc[c] | mms[i].code).arg(concolor[c], SSFMT).arg(mms[i].stylesub);
        if (!snip_pressing.isEmpty())
          result += QString("QPushButton:pressed[T='%1']{ %2 } " SSNL).arg(contrastc[c] | mms[i].code).arg(snip_pressing);
      }
    }
  }
  return result;
}


static const colorex_t  g_defcolorex[] = { 
  //        RED,  REDDARK,   YELLOW, YELLOWDARK,  GREEN, GREENDARK,  ORANGE,     BLUE,    BROWN
  {   {0xFF3333, 0xA10000, 0x998900, 0x776700, 0x358836, 0x216020, 0xFF8033, 0x0070A0, 0x805013 }, 
      {0xE06060, 0xA10000, 0xE0E070, 0x909000, 0x60E060, 0x208020, 0xE0A070, 0x4874EE, 0xE0B033} }, 
  
  {   {0xFF3333, 0xA10000, 0xFFFF00, 0x998900, 0x358836, 0x216020, 0xFF8033, 0x0070A0, 0x805013}, 
      {0x700000, 0xA10000, 0x707000, 0x404000, 0x007000, 0x004000, 0x705000, 0x003570, 0x604000} }, 
  
  {   {0xFF0000, 0xA10000, 0xFFFA00, 0xA1A100, 0x81FFA1, 0x00A128, 0xFB7900, 0x0082FB, 0x998265}, 
      {0xFF0000, 0xA10000, 0xFFFA00, 0xA1A100, 0x81FFA1, 0x00A128, 0xFB7900, 0x0082FB, 0x998265} }
};

BSStyleConstructor::BSStyleConstructor(BSStyle* pstyle, const sizemods_t& mods_X, const sizemods_t& mods_L, const sizemods_t& mods_S, COLOREX clrex)
{
  _init_pimpl(pstyle, g_defcolorex[clrex], mods_X, mods_L, mods_S);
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
  pImpl->mms[0].stylesub = "";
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
    for (unsigned int i=0; i<modset.mods_count; i++)
    {
      QString ss;
      if (modset.mods[i].limits[sizemods_t::sm_t::VERT][0] > 0)
        ss += QString("min-height: %1px; ").arg(modset.mods[i].limits[sizemods_t::sm_t::VERT][0]);
      if (modset.mods[i].limits[sizemods_t::sm_t::VERT][1] > 0)
        ss += QString("max-height: %1px; ").arg(modset.mods[i].limits[sizemods_t::sm_t::VERT][1]);
      if (modset.mods[i].limits[sizemods_t::sm_t::HORZ][0] > 0)
        ss += QString("min-width: %1px; ").arg(modset.mods[i].limits[sizemods_t::sm_t::HORZ][0]);
      if (modset.mods[i].limits[sizemods_t::sm_t::HORZ][1] > 0)
        ss += QString("max-width: %1px; ").arg(modset.mods[i].limits[sizemods_t::sm_t::HORZ][1]);
      if (modset.mods[i].fontpts > 0)
        ss += QString("font-size: %1pt; ").arg(modset.mods[i].fontpts);
      
      pImpl->mms[pImpl->mmscount].code = mods_codes[m][i];
      pImpl->mms[pImpl->mmscount].stylesub = ss;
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

BSStyleConstructor& BSStyleConstructor::addstyle(const char* name, const sscolorset_t& cs, int BSRF_flags)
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
  Q_ASSERT(RGBVALID(cs.lbl_disabled));
    
  Q_ASSERT(RGBVALID(cs.btn_contrast_less));
  Q_ASSERT(RGBVALID(cs.btn_contrast));
  Q_ASSERT(RGBVALID(cs.btn_contrast_great));
    
  Q_ASSERT(RGBVALID(cs.el_def_border));
  Q_ASSERT(RGBVALID(cs.el_def_input_background));
  
  
  BSStylePrivate::ass_ex_t assex;
  assex.colorset = cs;
  (sscolorset_t&)assex.replica = cs;
  {
    int cmpag[] = { int(cs.ag >> 16) & 0xFF, int(cs.ag >> 8) & 0xFF, int(cs.ag) & 0xFF };
    int cmpfg[] = { int(cs.fg >> 16) & 0xFF, int(cs.fg >> 8) & 0xFF, int(cs.fg) & 0xFF };
    int direction = 0;
    for (int i=0; i<3; i++)
      direction += cmpfg[i] <= cmpag[i] ? -1 : 1;
    assex.replica.direction = direction > 0? 1 : -1;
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
  pImpl->c_current_name = name;
  pImpl->c_current_assex = &pImpl->m_hash[name];
  
  return *this;
}


BSStyleConstructor& BSStyleConstructor::operator[](const char* name)
{
  return at(name);
}

BSStyleConstructor& BSStyleConstructor::at(const char* name)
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

void BSStyleConstructor::toCurrentStyle(const bss_button_t& b)
{
  pImpl->append(pImpl->c_current_assex, b);
}

BSStyleConstructor& operator <<(BSStyleConstructor& a, const bss_button_t& b){  a.toCurrentStyle(b);  return a;   }


void BSStyleConstructor::toEachStyle(const QString& s)
{
  QList<QString> keys = pImpl->m_hash.keys();
  for (int i=0; i<keys.count(); i++)
    pImpl->append(&pImpl->m_hash[keys[i]], s);
}

void operator *= (BSStyleConstructor& a, const QString& s){ a.toEachStyle(s); }

void BSStyleConstructor::toEachStyle(const bss_button_t& s)
{
  QList<QString> keys = pImpl->m_hash.keys();
  for (int i=0; i<keys.count(); i++)
    pImpl->append(&pImpl->m_hash[keys[i]], s);
}

void operator *= (BSStyleConstructor& a, const bss_button_t& s){  a.toEachStyle(s); }


/////////////////////////////////////



//void BSStyleConstructor::toCurrentStyle(const bss_item_snippetron_t& is)
//{
//  pImpl->c_current_assex->stylesheet += s + "\n";
//}
//BSStyleConstructor& operator <<(BSStyleConstructor& a, const QString& s){   a.toCurrentStyle(s);  return a;   }

//void BSStyleConstructor::toCurrentStyle(const bss_button_t& b)
//{
//  pImpl->append(pImpl->c_current_assex, b);
//}
