#ifndef BSQSTYLEGEN_H
#define BSQSTYLEGEN_H

#include "bsqstyle.h"

enum  ssdirection_t  { SD_LIGHT, SD_DARK, SD_OFF };

struct  colorex_t
{
  enum { RED, REDDARK, YELLOW, YELLOWDARK, GREEN, GREENDARK, ORANGE, BLUE, BROWN, _COUNT };
  unsigned int colors_bg[_COUNT];
  unsigned int colors_fg[_COUNT];
};

struct bss_button_t
{
  int       tauid;
  bool      isflat;
  QString   snippet, snippet_checked;
  int       applysips;
  int       tmodscount; //   0 - off, -1 - all, >0 - tmods[] count 
  int       tmods[32];
  enum  { 
    SIB_APPLY_OFF                 =0x0,
    SIB_APPLY_PUSHBUTTON          =0x1,
    SIB_APPLY_PUSHBUTTON_CHECKED  =0x2, 
    SIB_APPLY_PUSHBUTTON_PRESSING =0x4,
    SIB_APPLY_PUSHBUTTON_MARGIN_HUJARGIN          =0x10,
    SIB_APPLY_PUSHBUTTON_MARGIN_HUJARGIN_CHECKED  =0x20, 
    SIB_APPLY_PUSHBUTTON_MARGIN_HUJARGIN_PRESSING =0x40,
    SIB_APPLY_ALL                 =0xFF
  };
  
  bss_button_t(int _tauid, bool _isflat, const QString& snip_inside_braces, const QString& snip_inside_braces_checked, int applysipsflag, int _tmodscount, int* _tmods): 
  tauid(_tauid), isflat(_isflat), snippet(snip_inside_braces), snippet_checked(snip_inside_braces_checked), applysips(applysipsflag), tmodscount(_tmodscount) 
  {
    if (_tmodscount > 0)
      for (int i=0; i<_tmodscount; i++)
        tmods[i] = _tmods[i];
  }  
  
  static bss_button_t   pushbutton(int tauid, const QString& snip_inside_braces, int applysipsflag=SIB_APPLY_OFF, bool applyalltmods=false)
  { return bss_button_t(tauid, false, snip_inside_braces, QString(), applysipsflag, applyalltmods? -1 : 0, nullptr); }
  static bss_button_t   pushbutton(int tauid, const QString& snip_inside_braces, const QString& snip_inside_braces_checked, int applysipsflag=SIB_APPLY_OFF, bool applyalltmods=false)
  { return bss_button_t(tauid, false, snip_inside_braces, snip_inside_braces_checked, applysipsflag, applyalltmods? -1 : 0, nullptr); }
  static bss_button_t   pushbuttonflat(int tauid, const QString& snip_inside_braces, int applysipsflag=SIB_APPLY_OFF, bool applyalltmods=false)
  { return bss_button_t(tauid, true, snip_inside_braces, QString(), applysipsflag, applyalltmods? -1 : 0, nullptr); }
  static bss_button_t   pushbuttonflat(int tauid, const QString& snip_inside_braces, const QString& snip_inside_braces_checked, int applysipsflag=SIB_APPLY_OFF, bool applyalltmods=false)
  { return bss_button_t(tauid, true, snip_inside_braces, snip_inside_braces_checked, applysipsflag, applyalltmods? -1 : 0, nullptr); }
  
  bss_button_t(): tauid(0), isflat(false), applysips(SIB_APPLY_OFF), tmodscount(0) {} 
//               int tmodslist[], unsigned int tmodslistcount, int applysipsflag=SIB_APPLY_OFF): 
//  {  for (unsigned int i=0; i<tmodslistcount; i++)  tmods[i] = tmodslist[i];  }
};


enum  SNIPPET_INSIDE_BRACES
{ 
  ANY_LABEL, 
  ANY_PUSHBUTTON, 
  ANY_PUSHBUTTON_CHECKED, 
  ANY_PUSHBUTTON_PRESSING, 
  ANY_PUSHBUTTON_FLAT, 
  ANY_COMBOBOX, 
  ANY_SPINBOX, 
  ANY_LINEEDIT, 
  ANY_TEXTEDIT, 
  ANY_TABLEHEADER, 
  
  ANY_SLIDERHANDLE_HORZ, 
  ANY_SLIDERGROOVE_HORZ, 
  ANY_SLIDERHANDLE_VERT, 
  ANY_SLIDERGROOVE_VERT, 
  
  ANY_SCROLLHANDLE_HORZ, 
  ANY_SCROLLGROOVE_HORZ, 
  ANY_SCROLLHANDLE_VERT, 
  ANY_SCROLLGROOVE_VERT, 
  
  ONLY_LABEL_CAPTION,
  ONLY_LABEL_BORDERED,
  ONLY_LABEL_BORDERED_INVISIBLE, 
  
  ANY_FRAME,
  FRAME_LINEWIDTH1,     // pre-inited with border-width: 1px, border-style: solid
  FRAME_LINEWIDTH2,     // pre-inited with border-width: 2px, border-style: solid
  FRAME_LINEWIDTH3,     // pre-inited with border-width: 3px, border-style: solid
  FRAME_LINEWIDTH4,     // pre-inited with border-width: 4px, border-style: solid
  FRAME_LINEWIDTH5,     // pre-inited with border-width: 5px, border-style: solid
  FRAME_LINEWIDTH6,     // pre-inited with border-width: 6px, border-style: solid
  
  ANY_GROUPBOX_HEADER,
  ANY_GROUPBOX,
  
  ANY_DIALOG,
  ANY_DIALOG_BASIC,
  
  _DS_COUNT
};

struct bss_snippet_font_t
{
  const char*     family;
  int             size;     // 0..100
  int             weight;   // 400..2400
  bss_snippet_font_t(): family(nullptr), size(0), weight(0){}
};

inline bool             isEmpty(const bss_snippet_font_t& a){ return a.family == nullptr && a.size == 0 && a.weight == 0; }

typedef ssrgb_t (*fnrgb_fn)(const sscolorset_t&);

struct bss_snippet_t
{
  enum  { MAX_FUNCS = 8 };
  QString       code;
  unsigned int  funcscount;
  fnrgb_fn      funcs[MAX_FUNCS];
  // off
  bss_snippet_t(): funcscount(0){}
  // static
  bss_snippet_t(const QString& c): code(c), funcscount(0) {}
  // dynamics:
  bss_snippet_t(const QString& c, fnrgb_fn pfn1): code(c), funcscount(1) { funcs[0] = pfn1; }
  bss_snippet_t(const QString& c, fnrgb_fn pfn1, fnrgb_fn pfn2): code(c), funcscount(2) { funcs[0] = pfn1; funcs[1] = pfn2; }
  bss_snippet_t(const QString& c, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3): code(c), funcscount(3) { funcs[0] = pfn1; funcs[1] = pfn2; funcs[2] = pfn3; }
  bss_snippet_t(const QString& c, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4): code(c), funcscount(4) 
  { funcs[0] = pfn1; funcs[1] = pfn2; funcs[2] = pfn3; funcs[3] = pfn4;  }
  bss_snippet_t(const QString& c, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5): code(c), funcscount(5) 
  { funcs[0] = pfn1; funcs[1] = pfn2; funcs[2] = pfn3; funcs[3] = pfn4; funcs[4] = pfn5;   }
  bss_snippet_t(const QString& c, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5, fnrgb_fn pfn6): code(c), funcscount(6) 
  { funcs[0] = pfn1; funcs[1] = pfn2; funcs[2] = pfn3; funcs[3] = pfn4; funcs[4] = pfn5; funcs[5] = pfn6; } 
  bss_snippet_t(const QString& c, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5, fnrgb_fn pfn6, fnrgb_fn pfn7): code(c), funcscount(7) 
  { funcs[0] = pfn1; funcs[1] = pfn2; funcs[2] = pfn3; funcs[3] = pfn4; funcs[4] = pfn5; funcs[5] = pfn6; funcs[6] = pfn7; } 
  bss_snippet_t(const QString& c, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5, fnrgb_fn pfn6, fnrgb_fn pfn7, fnrgb_fn pfn8): code(c), funcscount(8) 
  { funcs[0] = pfn1; funcs[1] = pfn2; funcs[2] = pfn3; funcs[3] = pfn4; funcs[4] = pfn5; funcs[5] = pfn6; funcs[6] = pfn7; funcs[7] = pfn8; } 
};
typedef bss_snippet_t BSS_SNIPPET;
typedef bss_snippet_t bss_snippet_explicit_t;

inline bss_snippet_t    operator+(const bss_snippet_t& a, const QString& s){  bss_snippet_t result(a);  result.code += s;   return result;    }
inline bss_snippet_t&   operator+=(bss_snippet_t& a, const QString& s){  a.code += s;   return a;    }
inline bool             isEmpty(const bss_snippet_t& a){ return a.code.isEmpty(); }




struct bss_snippet_boxaddix_t
{
  enum  { BA_LEFT=0x1, BA_TOP=0x2, BA_RIGHT=0x4, BA_BOTTOM=0x8 };
  int     sideuse;
  int     sideaddix[4];
  bss_snippet_boxaddix_t(): sideuse(0){}
};

inline bss_snippet_boxaddix_t  operator+(const bss_snippet_boxaddix_t& a1, const bss_snippet_boxaddix_t& a2)
{
  bss_snippet_boxaddix_t result;
  for (int i=0; i<4; i++)
  {
    const bss_snippet_boxaddix_t* pa = nullptr;
    int bit = 1<<i;
    if (a2.sideuse & bit)        pa = &a2;
    else if (a1.sideuse & bit)   pa = &a1;
    if (pa != nullptr)
    {
      result.sideuse |= bit;
      result.sideaddix[i] = pa->sideaddix[i];
    }
  }
  return result;
}

struct bss_snippet_margin_t: public bss_snippet_boxaddix_t
{
};
struct bss_snippet_padding_t: public bss_snippet_boxaddix_t
{
};

inline bss_snippet_margin_t  operator+(const bss_snippet_margin_t& a1, const bss_snippet_margin_t& a2)
{ bss_snippet_margin_t result;  (bss_snippet_boxaddix_t&)result = (const bss_snippet_boxaddix_t&)a1 + (const bss_snippet_boxaddix_t&)a2; return result;  }
inline bss_snippet_padding_t  operator+(const bss_snippet_padding_t& a1, const bss_snippet_padding_t& a2)
{ bss_snippet_padding_t result;  (bss_snippet_boxaddix_t&)result = (const bss_snippet_boxaddix_t&)a1 + (const bss_snippet_boxaddix_t&)a2; return result;  }


static const char* _bss_prefix_gradi[2][4] = 
{     
  {   // 1. standard
    "qlineargradient(x1:1, y1:0, x2:0, y2:0, ",
    "qlineargradient(x1:0, y1:1, x2:0, y2:0, ",
    "qlineargradient(x1:0, y1:0, x2:1, y2:0, ",
    "qlineargradient(x1:0, y1:0, x2:0, y2:1, "
  },
  {   // 2. inversed
    "qlineargradient(x1:0, y1:0, x2:1, y2:0, ",
    "qlineargradient(x1:0, y1:0, x2:0, y2:1, ",
    "qlineargradient(x1:1, y1:0, x2:0, y2:0, ",
    "qlineargradient(x1:0, y1:1, x2:0, y2:0, "
  }
};


#define _BSS_BORDER_INIT(SIDE)            bss_snippet_border_t result; \
                                          result.sideuse = 1 << (SIDE); \
                                          result.sidelen[SIDE] = len;

#define _BSS_BORDER_INIT2(SIDE1, SIDE2)   bss_snippet_border_t result; \
                                          result.sideuse = (1 << (SIDE1)) | (1 << (SIDE2)); \
                                          result.sidelen[SIDE1] = result.sidelen[SIDE2] = len;

#define _BSS_BORDER_INIT4_L(SAME)         bss_snippet_border_t result; \
                                          result.sideuse = 0xF | (SAME? bss_snippet_border_t::SU_LOOKS_LIKE_SAME : 0); \
                                          result.sidelen[0] = result.sidelen[1] = result.sidelen[2] = result.sidelen[3] = len;

#define _BSS_BORDER_INIT4_P(SAME)         bss_snippet_border_t result; \
                                          result.sideuse = 0xF | (SAME? bss_snippet_border_t::SU_LOOKS_LIKE_SAME : 0); \
                                          result.sidelen[0] = result.sidelen[1] = result.sidelen[2] = result.sidelen[3] = 0;

#define _BSS_BORDER_CLR(SIDE, clr)        result.snippet[SIDE] = bss_snippet_t(QString("#%1").arg(clr, SSFMT));
#define _BSS_BORDER_FCLR(SIDE, pfn)       result.snippet[SIDE] = bss_snippet_t(QString("#%1"), pfn);

#define _BSS_BORDER_GRADI_0(SIDE, ...)    result.snippet[SIDE] = bss_snippet_t(__VA_ARGS__); \
                                          result.snippet[SIDE].code = _bss_prefix_gradi[0][SIDE] + result.snippet[SIDE].code + ")";

#define _BSS_BORDER_GRADI_I(SIDE, ...)    result.snippet[SIDE] = bss_snippet_t(__VA_ARGS__); \
                                          result.snippet[SIDE].code = _bss_prefix_gradi[inversebit & (1 << SIDE)? 1 : 0][SIDE] + result.snippet[SIDE].code + ")";
                                    
#define _BSS_RETURN                       return result;

struct bss_snippet_border_t
{
  enum  { 
    SU_LEFT=0x1, SU_TOP=0x2, SU_RIGHT=0x4, SU_BOTTOM=0x8, 
    SU_RADIUS=0x10,
    SU_LOOKS_LIKE_SAME=0x20
        };
  int             sideuse;
  int             sidelen[4];
  bss_snippet_t   snippet[4];
  int             radlen;
  bss_snippet_border_t(): sideuse(0){}
  
  static bss_snippet_border_t    radius(int len){ bss_snippet_border_t result;  result.sideuse = SU_RADIUS; result.radlen = len; return result; }
  
  static bss_snippet_border_t    left(int len, ssrgb_t code){ _BSS_BORDER_INIT(0); _BSS_BORDER_CLR(0, code); _BSS_RETURN }
  static bss_snippet_border_t    left(int len, fnrgb_fn pfn){ _BSS_BORDER_INIT(0); _BSS_BORDER_FCLR(0, pfn); _BSS_RETURN }
  static bss_snippet_border_t    left(int len, QString gradi_stop_snip){ _BSS_BORDER_INIT(0) _BSS_BORDER_GRADI_0(0, gradi_stop_snip); _BSS_RETURN }
  static bss_snippet_border_t    left(int len, QString gradi_stop_snip, fnrgb_fn pfn1){ _BSS_BORDER_INIT(0) _BSS_BORDER_GRADI_0(0, gradi_stop_snip, pfn1); _BSS_RETURN }
  static bss_snippet_border_t    left(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2){ _BSS_BORDER_INIT(0) _BSS_BORDER_GRADI_0(0, gradi_stop_snip, pfn1, pfn2); _BSS_RETURN }
  static bss_snippet_border_t    left(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3){ _BSS_BORDER_INIT(0) _BSS_BORDER_GRADI_0(0, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_RETURN }
  static bss_snippet_border_t    left(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4){ _BSS_BORDER_INIT(0) _BSS_BORDER_GRADI_0(0, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_RETURN }
  static bss_snippet_border_t    left(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5){ _BSS_BORDER_INIT(0) _BSS_BORDER_GRADI_0(0, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_RETURN }
  
  static bss_snippet_border_t    top(int len, ssrgb_t code){ _BSS_BORDER_INIT(1) _BSS_BORDER_CLR(1, code); _BSS_RETURN }
  static bss_snippet_border_t    top(int len, fnrgb_fn pfn){ _BSS_BORDER_INIT(1); _BSS_BORDER_FCLR(1, pfn); _BSS_RETURN }
  static bss_snippet_border_t    top(int len, QString gradi_stop_snip){ _BSS_BORDER_INIT(1) _BSS_BORDER_GRADI_0(1, gradi_stop_snip); _BSS_RETURN }
  static bss_snippet_border_t    top(int len, QString gradi_stop_snip, fnrgb_fn pfn1){ _BSS_BORDER_INIT(1) _BSS_BORDER_GRADI_0(1, gradi_stop_snip, pfn1); _BSS_RETURN }
  static bss_snippet_border_t    top(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2){ _BSS_BORDER_INIT(1) _BSS_BORDER_GRADI_0(1, gradi_stop_snip, pfn1, pfn2); _BSS_RETURN }
  static bss_snippet_border_t    top(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3){ _BSS_BORDER_INIT(1) _BSS_BORDER_GRADI_0(1, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_RETURN }
  static bss_snippet_border_t    top(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4){ _BSS_BORDER_INIT(1) _BSS_BORDER_GRADI_0(1, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_RETURN }
  static bss_snippet_border_t    top(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5){ _BSS_BORDER_INIT(1) _BSS_BORDER_GRADI_0(1, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_RETURN }
  
  static bss_snippet_border_t    right(int len, ssrgb_t code){ _BSS_BORDER_INIT(2) _BSS_BORDER_CLR(2, code); _BSS_RETURN }
  static bss_snippet_border_t    right(int len, fnrgb_fn pfn){ _BSS_BORDER_INIT(2); _BSS_BORDER_FCLR(2, pfn); _BSS_RETURN }
  static bss_snippet_border_t    right(int len, QString gradi_stop_snip){ _BSS_BORDER_INIT(2) _BSS_BORDER_GRADI_0(2, gradi_stop_snip); _BSS_RETURN }
  static bss_snippet_border_t    right(int len, QString gradi_stop_snip, fnrgb_fn pfn1){ _BSS_BORDER_INIT(2) _BSS_BORDER_GRADI_0(2, gradi_stop_snip, pfn1); _BSS_RETURN }
  static bss_snippet_border_t    right(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2){ _BSS_BORDER_INIT(2) _BSS_BORDER_GRADI_0(2, gradi_stop_snip, pfn1, pfn2); _BSS_RETURN }
  static bss_snippet_border_t    right(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3){ _BSS_BORDER_INIT(2) _BSS_BORDER_GRADI_0(2, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_RETURN }
  static bss_snippet_border_t    right(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4){ _BSS_BORDER_INIT(2) _BSS_BORDER_GRADI_0(2, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_RETURN }
  static bss_snippet_border_t    right(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5){ _BSS_BORDER_INIT(2) _BSS_BORDER_GRADI_0(2, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_RETURN }
  
  static bss_snippet_border_t    bottom(int len, ssrgb_t code){ _BSS_BORDER_INIT(3) _BSS_BORDER_CLR(3, code); _BSS_RETURN }
  static bss_snippet_border_t    bottom(int len, fnrgb_fn pfn){ _BSS_BORDER_INIT(3); _BSS_BORDER_FCLR(3, pfn); _BSS_RETURN }
  static bss_snippet_border_t    bottom(int len, QString gradi_stop_snip){ _BSS_BORDER_INIT(3) _BSS_BORDER_GRADI_0(3, gradi_stop_snip); _BSS_RETURN }
  static bss_snippet_border_t    bottom(int len, QString gradi_stop_snip, fnrgb_fn pfn1){ _BSS_BORDER_INIT(3) _BSS_BORDER_GRADI_0(3, gradi_stop_snip, pfn1); _BSS_RETURN }
  static bss_snippet_border_t    bottom(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2){ _BSS_BORDER_INIT(3) _BSS_BORDER_GRADI_0(3, gradi_stop_snip, pfn1, pfn2); _BSS_RETURN }
  static bss_snippet_border_t    bottom(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3){ _BSS_BORDER_INIT(3) _BSS_BORDER_GRADI_0(3, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_RETURN }
  static bss_snippet_border_t    bottom(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4){ _BSS_BORDER_INIT(3) _BSS_BORDER_GRADI_0(3, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_RETURN }
  static bss_snippet_border_t    bottom(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5){ _BSS_BORDER_INIT(3) _BSS_BORDER_GRADI_0(3, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_RETURN }
  
  static bss_snippet_border_t    lt(int len, ssrgb_t code){ _BSS_BORDER_INIT2(0,1) _BSS_BORDER_CLR(0, code); _BSS_BORDER_CLR(1, code); _BSS_RETURN }
  static bss_snippet_border_t    lt(int len, fnrgb_fn pfn){ _BSS_BORDER_INIT2(0,1); _BSS_BORDER_FCLR(0, pfn); _BSS_BORDER_FCLR(1, pfn); _BSS_RETURN }
  static bss_snippet_border_t    lt(int len, QString gradi_stop_snip, int inversebit=0){ _BSS_BORDER_INIT2(0,1) _BSS_BORDER_GRADI_I(0, gradi_stop_snip); _BSS_BORDER_GRADI_I(1, gradi_stop_snip); _BSS_RETURN }
  static bss_snippet_border_t    lt(int len, QString gradi_stop_snip, fnrgb_fn pfn1, int inversebit=0){ _BSS_BORDER_INIT2(0,1) _BSS_BORDER_GRADI_I(0, gradi_stop_snip, pfn1); _BSS_BORDER_GRADI_I(1, gradi_stop_snip, pfn1); _BSS_RETURN }
  static bss_snippet_border_t    lt(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, int inversebit=0){ _BSS_BORDER_INIT2(0,1) _BSS_BORDER_GRADI_I(0, gradi_stop_snip, pfn1, pfn2); _BSS_BORDER_GRADI_I(1, gradi_stop_snip, pfn1, pfn2); _BSS_RETURN }
  static bss_snippet_border_t    lt(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, int inversebit=0){ _BSS_BORDER_INIT2(0,1) _BSS_BORDER_GRADI_I(0, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_BORDER_GRADI_I(1, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_RETURN }
  static bss_snippet_border_t    lt(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, int inversebit=0){ _BSS_BORDER_INIT2(0,1) _BSS_BORDER_GRADI_I(0, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_BORDER_GRADI_I(1, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_RETURN }
  static bss_snippet_border_t    lt(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5, int inversebit=0){ _BSS_BORDER_INIT2(0,1) _BSS_BORDER_GRADI_I(0, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_BORDER_GRADI_I(1, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_RETURN }
  
  static bss_snippet_border_t    rb(int len, ssrgb_t code){ _BSS_BORDER_INIT2(2,3) _BSS_BORDER_CLR(2, code); _BSS_BORDER_CLR(3, code); _BSS_RETURN }
  static bss_snippet_border_t    rb(int len, fnrgb_fn pfn){ _BSS_BORDER_INIT2(2,3); _BSS_BORDER_FCLR(2, pfn); _BSS_BORDER_FCLR(3, pfn); _BSS_RETURN }
  static bss_snippet_border_t    rb(int len, QString gradi_stop_snip, int inversebit=0){ _BSS_BORDER_INIT2(2,3) _BSS_BORDER_GRADI_I(2, gradi_stop_snip); _BSS_BORDER_GRADI_I(3, gradi_stop_snip); _BSS_RETURN }
  static bss_snippet_border_t    rb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, int inversebit=0){ _BSS_BORDER_INIT2(2,3) _BSS_BORDER_GRADI_I(2, gradi_stop_snip, pfn1); _BSS_BORDER_GRADI_I(3, gradi_stop_snip, pfn1); _BSS_RETURN }
  static bss_snippet_border_t    rb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, int inversebit=0){ _BSS_BORDER_INIT2(2,3) _BSS_BORDER_GRADI_I(2, gradi_stop_snip, pfn1, pfn2); _BSS_BORDER_GRADI_I(3, gradi_stop_snip, pfn1, pfn2); _BSS_RETURN }
  static bss_snippet_border_t    rb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, int inversebit=0){ _BSS_BORDER_INIT2(2,3) _BSS_BORDER_GRADI_I(2, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_BORDER_GRADI_I(3, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_RETURN }
  static bss_snippet_border_t    rb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, int inversebit=0){ _BSS_BORDER_INIT2(2,3) _BSS_BORDER_GRADI_I(2, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_BORDER_GRADI_I(3, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_RETURN }
  static bss_snippet_border_t    rb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5, int inversebit=0){ _BSS_BORDER_INIT2(2,3) _BSS_BORDER_GRADI_I(2, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_BORDER_GRADI_I(3, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_RETURN }
  
  static bss_snippet_border_t    lr(int len, ssrgb_t code){ _BSS_BORDER_INIT2(0,2) _BSS_BORDER_CLR(0, code); _BSS_BORDER_CLR(2, code); _BSS_RETURN }
  static bss_snippet_border_t    lr(int len, fnrgb_fn pfn){ _BSS_BORDER_INIT2(0,2); _BSS_BORDER_FCLR(0, pfn); _BSS_BORDER_FCLR(2, pfn); _BSS_RETURN }
  static bss_snippet_border_t    lr(int len, QString gradi_stop_snip, int inversebit=0){ _BSS_BORDER_INIT2(0,2) _BSS_BORDER_GRADI_I(0, gradi_stop_snip); _BSS_BORDER_GRADI_I(2, gradi_stop_snip); _BSS_RETURN }
  static bss_snippet_border_t    lr(int len, QString gradi_stop_snip, fnrgb_fn pfn1, int inversebit=0){ _BSS_BORDER_INIT2(0,2) _BSS_BORDER_GRADI_I(0, gradi_stop_snip, pfn1); _BSS_BORDER_GRADI_I(2, gradi_stop_snip, pfn1); _BSS_RETURN }
  static bss_snippet_border_t    lr(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, int inversebit=0){ _BSS_BORDER_INIT2(0,2) _BSS_BORDER_GRADI_I(0, gradi_stop_snip, pfn1, pfn2); _BSS_BORDER_GRADI_I(2, gradi_stop_snip, pfn1, pfn2); _BSS_RETURN }
  static bss_snippet_border_t    lr(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, int inversebit=0){ _BSS_BORDER_INIT2(0,2) _BSS_BORDER_GRADI_I(0, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_BORDER_GRADI_I(2, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_RETURN }
  static bss_snippet_border_t    lr(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, int inversebit=0){ _BSS_BORDER_INIT2(0,2) _BSS_BORDER_GRADI_I(0, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_BORDER_GRADI_I(2, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_RETURN }
  static bss_snippet_border_t    lr(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5, int inversebit=0){ _BSS_BORDER_INIT2(0,2) _BSS_BORDER_GRADI_I(0, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_BORDER_GRADI_I(2, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_RETURN }
  
  static bss_snippet_border_t    tb(int len, ssrgb_t code){ _BSS_BORDER_INIT2(1,3) _BSS_BORDER_CLR(1, code); _BSS_BORDER_CLR(3, code); _BSS_RETURN }
  static bss_snippet_border_t    tb(int len, fnrgb_fn pfn){ _BSS_BORDER_INIT2(1,3); _BSS_BORDER_FCLR(1, pfn); _BSS_BORDER_FCLR(3, pfn); _BSS_RETURN }
  static bss_snippet_border_t    tb(int len, QString gradi_stop_snip, int inversebit=0){ _BSS_BORDER_INIT2(1,3) _BSS_BORDER_GRADI_I(1, gradi_stop_snip); _BSS_BORDER_GRADI_I(3, gradi_stop_snip); _BSS_RETURN }
  static bss_snippet_border_t    tb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, int inversebit=0){ _BSS_BORDER_INIT2(1,3) _BSS_BORDER_GRADI_I(1, gradi_stop_snip, pfn1); _BSS_BORDER_GRADI_I(3, gradi_stop_snip, pfn1); _BSS_RETURN }
  static bss_snippet_border_t    tb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, int inversebit=0){ _BSS_BORDER_INIT2(1,3) _BSS_BORDER_GRADI_I(1, gradi_stop_snip, pfn1, pfn2); _BSS_BORDER_GRADI_I(3, gradi_stop_snip, pfn1, pfn2); _BSS_RETURN }
  static bss_snippet_border_t    tb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, int inversebit=0){ _BSS_BORDER_INIT2(1,3) _BSS_BORDER_GRADI_I(1, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_BORDER_GRADI_I(3, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_RETURN }
  static bss_snippet_border_t    tb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, int inversebit=0){ _BSS_BORDER_INIT2(1,3) _BSS_BORDER_GRADI_I(1, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_BORDER_GRADI_I(3, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_RETURN }
  static bss_snippet_border_t    tb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5, int inversebit=0){ _BSS_BORDER_INIT2(1,3) _BSS_BORDER_GRADI_I(1, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_BORDER_GRADI_I(3, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_RETURN }
  
  static bss_snippet_border_t    ltrb(int len, ssrgb_t code){ _BSS_BORDER_INIT4_L(true) _BSS_BORDER_CLR(0, code); _BSS_BORDER_CLR(1, code); _BSS_BORDER_CLR(2, code); _BSS_BORDER_CLR(3, code); _BSS_RETURN }
  static bss_snippet_border_t    ltrb(int len, fnrgb_fn pfn){ _BSS_BORDER_INIT4_L(true) _BSS_BORDER_FCLR(0, pfn); _BSS_BORDER_FCLR(1, pfn); _BSS_BORDER_FCLR(2, pfn); _BSS_BORDER_FCLR(3, pfn); _BSS_RETURN }
  static bss_snippet_border_t    ltrb(int len, QString gradi_stop_snip, int inversebit=0){ _BSS_BORDER_INIT4_L(true) _BSS_BORDER_GRADI_I(0, gradi_stop_snip); _BSS_BORDER_GRADI_I(1, gradi_stop_snip); _BSS_BORDER_GRADI_I(2, gradi_stop_snip); _BSS_BORDER_GRADI_I(3, gradi_stop_snip); _BSS_RETURN }
  static bss_snippet_border_t    ltrb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, int inversebit=0){ _BSS_BORDER_INIT4_L(false) _BSS_BORDER_GRADI_I(0, gradi_stop_snip, pfn1); _BSS_BORDER_GRADI_I(1, gradi_stop_snip, pfn1); _BSS_BORDER_GRADI_I(2, gradi_stop_snip, pfn1); _BSS_BORDER_GRADI_I(3, gradi_stop_snip, pfn1); _BSS_RETURN }
  static bss_snippet_border_t    ltrb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, int inversebit=0){ _BSS_BORDER_INIT4_L(false) _BSS_BORDER_GRADI_I(0, gradi_stop_snip, pfn1, pfn2); _BSS_BORDER_GRADI_I(1, gradi_stop_snip, pfn1, pfn2); _BSS_BORDER_GRADI_I(2, gradi_stop_snip, pfn1, pfn2); _BSS_BORDER_GRADI_I(3, gradi_stop_snip, pfn1, pfn2); _BSS_RETURN }
  static bss_snippet_border_t    ltrb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, int inversebit=0){ _BSS_BORDER_INIT4_L(false) _BSS_BORDER_GRADI_I(0, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_BORDER_GRADI_I(1, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_BORDER_GRADI_I(2, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_BORDER_GRADI_I(3, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_RETURN }
  static bss_snippet_border_t    ltrb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, int inversebit=0){ _BSS_BORDER_INIT4_L(false) _BSS_BORDER_GRADI_I(0, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_BORDER_GRADI_I(1, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_BORDER_GRADI_I(2, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_BORDER_GRADI_I(3, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_RETURN }
  static bss_snippet_border_t    ltrb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5, int inversebit=0){ _BSS_BORDER_INIT4_L(false) _BSS_BORDER_GRADI_I(0, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_BORDER_GRADI_I(1, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_BORDER_GRADI_I(2, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_BORDER_GRADI_I(3, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_RETURN }
  
//  static bss_snippet_border_t    ltrb_parentlen(ssrgb_t code){ _BSS_BORDER_INIT4_P(true) _BSS_BORDER_CLR(0, code); _BSS_BORDER_CLR(1, code); _BSS_BORDER_CLR(2, code); _BSS_BORDER_CLR(3, code); _BSS_RETURN }
//  static bss_snippet_border_t    ltrb_parentlen(fnrgb_fn pfn){ _BSS_BORDER_INIT4_P(true) _BSS_BORDER_FCLR(0, pfn); _BSS_BORDER_FCLR(1, pfn); _BSS_BORDER_FCLR(2, pfn); _BSS_BORDER_FCLR(3, pfn); _BSS_RETURN }
//  static bss_snippet_border_t    ltrb_parentlen(QString gradi_stop_snip, int inversebit=0){ _BSS_BORDER_INIT4_P(true) _BSS_BORDER_MONO(0, gradi_stop_snip); _BSS_BORDER_MONO(1, gradi_stop_snip); _BSS_BORDER_MONO(2, gradi_stop_snip); _BSS_BORDER_MONO(3, gradi_stop_snip); _BSS_RETURN }
//  static bss_snippet_border_t    ltrb_parentlen(QString gradi_stop_snip, fnrgb_fn pfn1){ _BSS_BORDER_INIT4_P(false) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1); _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1); _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1); _BSS_RETURN }
//  static bss_snippet_border_t    ltrb_parentlen(QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2){ _BSS_BORDER_INIT4_P(false) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2); _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2); _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2); _BSS_RETURN }
//  static bss_snippet_border_t    ltrb_parentlen(QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3){ _BSS_BORDER_INIT4_P(false) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_RETURN }
//  static bss_snippet_border_t    ltrb_parentlen(QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4){ _BSS_BORDER_INIT4_P(false) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_RETURN }
//  static bss_snippet_border_t    ltrb_parentlen(QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5){ _BSS_BORDER_INIT4_P(false) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_RETURN }
};

typedef bss_snippet_border_t BSS_BORDER;


inline bss_snippet_border_t  operator+(const bss_snippet_border_t& a1, const bss_snippet_border_t& a2)
{
  bss_snippet_border_t result;
  for (int i=0; i<5; i++)
  {
    const bss_snippet_border_t* pa = nullptr;
    int bit = 1<<i;
    if (a2.sideuse & bit)        pa = &a2;
    else if (a1.sideuse & bit)   pa = &a1;
    if (pa != nullptr)
    {
      result.sideuse |= bit;
      if (i < 4)
      {
        result.sidelen[i] = pa->sidelen[i];
        result.snippet[i] = pa->snippet[i];
      }
      else
        result.radlen = pa->radlen;
    }
  }
  return result;
}

inline bss_snippet_border_t replaceLength(const bss_snippet_border_t& sb, int newlen)
{
  bss_snippet_border_t result(sb);
  for (int i=0; i<4; i++)
    if (sb.sideuse & 1<<i && sb.sidelen[i])
      result.sidelen[i] = newlen;
  return result;
}

inline bss_snippet_border_t replaceLength_I(bss_snippet_border_t& sb, int newlen)
{
  for (int i=0; i<4; i++)
    if (sb.sideuse & 1<<i && sb.sidelen[i])
      sb.sidelen[i] = newlen;
  return sb;
}

inline bss_snippet_border_t disableBorderLeft(const bss_snippet_border_t& sb){ bss_snippet_border_t result(sb); result.sideuse &= ~BSS_BORDER::SU_LEFT; return result; }
inline bss_snippet_border_t disableBorderTop(const bss_snippet_border_t& sb){ bss_snippet_border_t result(sb); result.sideuse &= ~BSS_BORDER::SU_TOP; return result; }
inline bss_snippet_border_t disableBorderRight(const bss_snippet_border_t& sb){ bss_snippet_border_t result(sb); result.sideuse &= ~BSS_BORDER::SU_RIGHT; return result; }
inline bss_snippet_border_t disableBorderBottom(const bss_snippet_border_t& sb){ bss_snippet_border_t result(sb); result.sideuse &= ~BSS_BORDER::SU_BOTTOM; return result; }



inline bool             isEmpty(const bss_snippet_border_t& a){ return a.sideuse == 0; }

struct  bss_snippetron_t
{
  bss_snippet_font_t      font;
  bss_snippet_explicit_t  snipexplicit;
  bss_snippet_margin_t    margin;
  bss_snippet_padding_t   padding;
  bss_snippet_border_t    border;
};
typedef struct  bss_snippetron_t BSS_SNIPPETRON;


struct  BSS_MARGIN
{
  static bss_snippet_margin_t   left(int len){  bss_snippet_margin_t result; result.sideuse = bss_snippet_margin_t::BA_LEFT; result.sideaddix[0] = len; return result; }
  static bss_snippet_margin_t   top(int len){  bss_snippet_margin_t result; result.sideuse = bss_snippet_margin_t::BA_TOP; result.sideaddix[1] = len; return result; }
  static bss_snippet_margin_t   right(int len){  bss_snippet_margin_t result; result.sideuse = bss_snippet_margin_t::BA_RIGHT; result.sideaddix[2] = len; return result; }
  static bss_snippet_margin_t   bottom(int len){  bss_snippet_margin_t result; result.sideuse = bss_snippet_margin_t::BA_BOTTOM; result.sideaddix[3] = len; return result; }
  static bss_snippet_margin_t   lt(int llen, int tlen){  bss_snippet_margin_t result; result.sideuse = bss_snippet_margin_t::BA_LEFT | bss_snippet_margin_t::BA_TOP; result.sideaddix[0] = llen; result.sideaddix[1] = tlen; return result; }
  static bss_snippet_margin_t   rb(int rlen, int blen){  bss_snippet_margin_t result; result.sideuse = bss_snippet_margin_t::BA_RIGHT| bss_snippet_margin_t::BA_BOTTOM; result.sideaddix[2] = rlen; result.sideaddix[3] = blen; return result; }
  static bss_snippet_margin_t   lr(int llen, int rlen){  bss_snippet_margin_t result; result.sideuse = bss_snippet_margin_t::BA_LEFT | bss_snippet_margin_t::BA_RIGHT; result.sideaddix[0] = llen; result.sideaddix[2] = rlen; return result; }
  static bss_snippet_margin_t   tb(int tlen, int blen){  bss_snippet_margin_t result; result.sideuse = bss_snippet_margin_t::BA_TOP | bss_snippet_margin_t::BA_BOTTOM; result.sideaddix[1] = tlen; result.sideaddix[3] = blen; return result; }
  static bss_snippet_margin_t   ltrb(int llen, int tlen, int rlen, int blen){  bss_snippet_margin_t result; result.sideuse = bss_snippet_margin_t::BA_LEFT | bss_snippet_margin_t::BA_RIGHT | bss_snippet_margin_t::BA_TOP | bss_snippet_margin_t::BA_BOTTOM; result.sideaddix[0] = llen; result.sideaddix[1] = tlen; result.sideaddix[2] = rlen; result.sideaddix[3] = blen; return result; }
};
struct  BSS_PADDING
{
  static bss_snippet_padding_t   left(int len){  bss_snippet_padding_t result; result.sideuse = bss_snippet_padding_t::BA_LEFT; result.sideaddix[0] = len; return result; }
  static bss_snippet_padding_t   top(int len){  bss_snippet_padding_t result; result.sideuse = bss_snippet_padding_t::BA_TOP; result.sideaddix[1] = len; return result; }
  static bss_snippet_padding_t   right(int len){  bss_snippet_padding_t result; result.sideuse = bss_snippet_padding_t::BA_RIGHT; result.sideaddix[2] = len; return result; }
  static bss_snippet_padding_t   bottom(int len){  bss_snippet_padding_t result; result.sideuse = bss_snippet_padding_t::BA_BOTTOM; result.sideaddix[3] = len; return result; }
  static bss_snippet_padding_t   lt(int llen, int tlen){  bss_snippet_padding_t result; result.sideuse = bss_snippet_padding_t::BA_LEFT | bss_snippet_padding_t::BA_TOP; result.sideaddix[0] = llen; result.sideaddix[1] = tlen; return result; }
  static bss_snippet_padding_t   rb(int rlen, int blen){  bss_snippet_padding_t result; result.sideuse = bss_snippet_padding_t::BA_RIGHT| bss_snippet_padding_t::BA_BOTTOM; result.sideaddix[2] = rlen; result.sideaddix[3] = blen; return result; }
  static bss_snippet_padding_t   lr(int llen, int rlen){  bss_snippet_padding_t result; result.sideuse = bss_snippet_padding_t::BA_LEFT | bss_snippet_padding_t::BA_RIGHT; result.sideaddix[0] = llen; result.sideaddix[2] = rlen; return result; }
  static bss_snippet_padding_t   tb(int tlen, int blen){  bss_snippet_padding_t result; result.sideuse = bss_snippet_padding_t::BA_TOP | bss_snippet_padding_t::BA_BOTTOM; result.sideaddix[1] = tlen; result.sideaddix[3] = blen; return result; }
  static bss_snippet_padding_t   ltrb(int llen, int tlen, int rlen, int blen){  bss_snippet_padding_t result; result.sideuse = bss_snippet_padding_t::BA_LEFT | bss_snippet_padding_t::BA_RIGHT | bss_snippet_padding_t::BA_TOP | bss_snippet_padding_t::BA_BOTTOM; result.sideaddix[0] = llen; result.sideaddix[1] = tlen; result.sideaddix[2] = rlen; result.sideaddix[3] = blen; return result; }
};


inline BSS_SNIPPETRON  operator+(const bss_snippet_explicit_t& s, const bss_snippet_margin_t& m){ bss_snippetron_t result;  result.snipexplicit = s; result.margin = m; return result; }
inline BSS_SNIPPETRON  operator+(const bss_snippet_explicit_t& s, const bss_snippet_padding_t& p){ bss_snippetron_t result;  result.snipexplicit = s; result.padding = p; return result; }
inline BSS_SNIPPETRON  operator+(const bss_snippet_explicit_t& s, const bss_snippet_border_t& m){ bss_snippetron_t result;  result.snipexplicit = s; result.border = m; return result; }
inline BSS_SNIPPETRON  operator+(const bss_snippet_margin_t& m, const bss_snippet_padding_t& p){ bss_snippetron_t result;  result.margin = m; result.padding = p; return result; }
inline BSS_SNIPPETRON  operator+(const bss_snippet_margin_t& m, const bss_snippet_border_t& b){ bss_snippetron_t result;  result.margin = m; result.border = b; return result; }
inline BSS_SNIPPETRON  operator+(const bss_snippet_padding_t& p, const bss_snippet_border_t& b){ bss_snippetron_t result;  result.padding = p; result.border = b; return result; }
inline BSS_SNIPPETRON  operator+(const BSS_SNIPPETRON& s, const QString& m){  bss_snippetron_t result(s);  result.snipexplicit = result.snipexplicit + m; return result;  }
inline BSS_SNIPPETRON  operator+(const BSS_SNIPPETRON& s, const bss_snippet_explicit_t& m){  bss_snippetron_t result(s);  result.snipexplicit = m; return result;  }
inline BSS_SNIPPETRON  operator+(const BSS_SNIPPETRON& s, const bss_snippet_margin_t& m){  bss_snippetron_t result(s);  result.margin = result.margin + m; return result;  }
inline BSS_SNIPPETRON  operator+(const BSS_SNIPPETRON& s, const bss_snippet_padding_t& m){  bss_snippetron_t result(s);  result.padding = result.padding + m; return result;  }
inline BSS_SNIPPETRON  operator+(const BSS_SNIPPETRON& s, const bss_snippet_border_t& m){  bss_snippetron_t result(s);  result.border = result.border + m; return result;  }


#define _BSS_DELIM_GRADI(...)       r.snippet = bss_snippet_t(__VA_ARGS__); \
                                    r.related = inversed? 2 : 1;

struct bss_snippet_delim_t
{
  bool            sideuse;
  int             related;
  int             sidelen;
  bss_snippet_t   snippet;
  bss_snippet_delim_t(): sideuse(0), related(0){}
  
  static bss_snippet_delim_t    delim(int len, ssrgb_t code){ bss_snippet_delim_t r; r.sideuse = 1; r.sidelen = len; r.snippet = bss_snippet_t(QString("#%1").arg(code, SSFMT));  return r; }
  static bss_snippet_delim_t    delim(int len, fnrgb_fn pfn){ bss_snippet_delim_t r; r.sideuse = 1; r.sidelen = len; r.snippet = bss_snippet_t(QString("#%1"), pfn);  return r; }
  static bss_snippet_delim_t    delim(int len, QString gradi_stop_snip, bool inversed=false){ bss_snippet_delim_t r; r.sideuse = 1; r.sidelen = len; _BSS_DELIM_GRADI(gradi_stop_snip);  return r; }
  static bss_snippet_delim_t    delim(int len, QString gradi_stop_snip, fnrgb_fn pfn1, bool inversed=false){ bss_snippet_delim_t r; r.sideuse = 1; r.sidelen = len; _BSS_DELIM_GRADI(gradi_stop_snip, pfn1); return r; }
  static bss_snippet_delim_t    delim(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, bool inversed=false){ bss_snippet_delim_t r; r.sideuse = 1; r.sidelen = len; _BSS_DELIM_GRADI(gradi_stop_snip, pfn1, pfn2);  return r; }
  static bss_snippet_delim_t    delim(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, bool inversed=false){ bss_snippet_delim_t r; r.sideuse = 1; r.sidelen = len; _BSS_DELIM_GRADI(gradi_stop_snip, pfn1, pfn2, pfn3);  return r; }
  static bss_snippet_delim_t    delim(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, bool inversed=false){ bss_snippet_delim_t r; r.sideuse = 1; r.sidelen = len; _BSS_DELIM_GRADI(gradi_stop_snip, pfn1, pfn2, pfn3, pfn4);  return r; }
  static bss_snippet_delim_t    delim(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5, bool inversed=false){ bss_snippet_delim_t r; r.sideuse = 1; r.sidelen = len; _BSS_DELIM_GRADI(gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5);  return r; }
};

typedef bss_snippet_delim_t BSS_DELIM;

inline bss_snippet_delim_t replaceLength(const bss_snippet_delim_t& sb, int newlen){  bss_snippet_delim_t result(sb);  result.sidelen = newlen;  return result;   }
inline bss_snippet_delim_t& replaceLength_I(bss_snippet_delim_t& sb, int newlen){  sb.sidelen = newlen;  return sb;   }


struct  bss_item_prefix_t
{
  enum  {   WIDGET, FRAME, BUTTON, LABEL   };
  int                     type;
  int                     tauid;
};
inline bss_item_prefix_t  BSS_WIDGET(int tauid){ return  bss_item_prefix_t { bss_item_prefix_t::WIDGET, tauid }; }
inline bss_item_prefix_t  BSS_FRAME(int tauid){ return  bss_item_prefix_t { bss_item_prefix_t::FRAME, tauid }; }
inline bss_item_prefix_t  BSS_BUTTON(int tauid){ return  bss_item_prefix_t { bss_item_prefix_t::BUTTON, tauid }; }
inline bss_item_prefix_t  BSS_LABEL(int tauid){ return  bss_item_prefix_t { bss_item_prefix_t::LABEL, tauid }; }


struct  bss_item_snippetron_t
{
  bss_item_prefix_t       pref;
  bss_snippetron_t        spt;
};
typedef struct  bss_item_snippetron_t BSS_ITEM;
inline BSS_ITEM  operator+(bss_item_prefix_t pref, const bss_snippetron_t& m){ bss_item_snippetron_t result = { pref, m }; return result; }




enum 
{
  BSRF_NO_SNIPS           =0x01,
  BSRF_NO_TTL_LABELS      =0x04,
  BSRF_NO_TTB_BUTTONS     =0x08,
  BSRF_NO_DELIMS          =0x10,
  BSRF_EMPTY              =0xFF,
  
  BSRF_NO_CONTRAST_BUTTONS  =0x100,
  BSRF_NO_COLORED_BUTTONS   =0x200,
};

class BSStyleConstructor
{
  class BSStylePrivate* pImpl;
public:
  enum  COLOREX { CR_DEFAULT_LIGHT, CR_DEFAULT_DARK, CR_OCCOM };
  BSStyleConstructor(BSStyle* pstyle, const sizemods_t& mods_X, const sizemods_t& mods_L, const sizemods_t& mods_S, COLOREX=CR_DEFAULT_LIGHT);
  BSStyleConstructor(BSStyle* pstyle, const colorex_t& clrex, const sizemods_t& mods_X, const sizemods_t& mods_L, const sizemods_t& mods_S);
private:
  void    _init_pimpl(BSStyle* pstyle, const colorex_t& clrex, const sizemods_t& mods_X, const sizemods_t& mods_L, const sizemods_t& mods_S);
public:
  void    setButtonsColoredDisabled(bool disableCB);
  bool    buttonsColoredDisabled() const;
  void    setButtonsContrastDisabled(bool disableCB);
  bool    buttonsContrastDisabled() const;
public:
  QList<QString>          keys() const;
  QString                 keyCurrent() const;
  const BSStyle::ass_t*   current() const;
public:  /// All styles snippet setup
  struct SNIP_t
  {
    SNIP_t&     operator=(const QString&);
    SNIP_t&     operator=(const bss_snippetron_t&);
    SNIP_t&     operator=(const bss_snippet_t&);
    SNIP_t&     operator=(const bss_snippet_margin_t&);
    SNIP_t&     operator=(const bss_snippet_padding_t&);
    SNIP_t&     operator=(const bss_snippet_border_t&);
    SNIP_t&     operator=(const SNIP_t&);
    void        clear();
    SNIP_t(BSStyleConstructor* _self, SNIPPET_INSIDE_BRACES _his): self(_self), his(_his){}
    private:    BSStyleConstructor*     self;   SNIPPET_INSIDE_BRACES   his;
  };
  struct SNIP_DELIM_t
  {
    enum DIR { DIR_HORZ, DIR_VERT };
    SNIP_DELIM_t& operator=(const bss_snippet_delim_t& sp);
    SNIP_DELIM_t& operator=(const SNIP_DELIM_t&);
    void        clear();
    SNIP_DELIM_t(BSStyleConstructor* _self, DIR _dir, int _tidx): self(_self), dir(_dir), tidx(_tidx){}
    private:    BSStyleConstructor*     self; DIR dir; int tidx;
  };
  
public:
  struct SP_holder_t
  {
    SNIP_t        operator[](SNIPPET_INSIDE_BRACES sib);
    private:  BSStyleConstructor*     self;   friend class BSStyleConstructor;
  } SNIP;
  
  struct DL_holder_t
  {
    SNIP_DELIM_t  operator[](int tidx);
  private:  BSStyleConstructor*     self; SNIP_DELIM_t::DIR dir; friend class BSStyleConstructor;
  } SNIP_DELIM_HORZ, SNIP_DELIM_VERT;
  
  
public: /// Concrete style setup
  BSStyleConstructor&   addstyle(const char* name, const sscolorset_t&, int BSRF_flags);  
  BSStyleConstructor&   operator[](const char* name);
  BSStyleConstructor&   at(const char* name);
  
  void      toCurrentStyle(const QString&);
  friend BSStyleConstructor& operator << (BSStyleConstructor& , const QString&);
  void      toCurrentStyle(const bss_button_t&);
  friend BSStyleConstructor& operator << (BSStyleConstructor& , const bss_button_t&);
  
  void      toEachStyle(const QString&);
  friend void operator *= (BSStyleConstructor&, const QString&);
  void      toEachStyle(const bss_button_t&);
  friend void operator *= (BSStyleConstructor&, const bss_button_t&);
  
public:
  void      toCurrentStyle(const bss_item_snippetron_t&);
  friend BSStyleConstructor& operator << (BSStyleConstructor& , const bss_item_snippetron_t&);
};

#endif // BSQSTYLEGEN_H
