#ifndef BSQSTYLEGEN_H
#define BSQSTYLEGEN_H

#include "bsqstyle.h"

enum  ssdirection_t  { SD_LIGHT, SD_DARK, SD_OFF };

struct  colorex_t
{
  enum { RED, REDDARK, YELLOW, YELLOWDARK, GREEN, GREENDARK, ORANGE, BLUE, BROWN, GREY, _COUNT };
  unsigned int colors_bg[_COUNT];
  unsigned int colors_fg[_COUNT];
  enum { ADDITION_RED, ADDITION_GREEN, ADDITION_YELLOW, _ADDITION_COUNT };
  unsigned int colors_ad[_ADDITION_COUNT];
};

enum  COLOREX_INDICIES { CLRI_DEFAULT_LIGHT, CLRI_DEFAULT_DARK, CLRI_OCCOM, CLRI_SOFTRED };

void getColors(COLOREX_INDICIES, colorex_t* result);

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
  
  ANY_TABBAR_SEL, 
  ANY_TABBAR_OTH, 
//  ANY_TABBAR_, 
  
  ANY_SLIDERHANDLE_HORZ, 
  ANY_SLIDERGROOVE_HORZ, 
  ANY_SLIDERHANDLE_VERT, 
  ANY_SLIDERGROOVE_VERT, 
  
  ANY_SCROLLHANDLE_HORZ, 
  ANY_SCROLLGROOVE_HORZ, 
  ANY_SCROLLHANDLE_VERT, 
  ANY_SCROLLGROOVE_VERT, 
  
  ANY_TABLEHEADER, 
  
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
  QString         ffamily;
  int             fsize;     // 0..100
  int             fweight;   // 400..2400
  bss_snippet_font_t(): fsize(0), fweight(0){}
  static bss_snippet_font_t   size(int sz, int weight=0){ bss_snippet_font_t r; r.fsize = sz; r.fweight = weight; return r; }
  static bss_snippet_font_t   font(QString family, int size=0, int weight=0){ bss_snippet_font_t r; r.ffamily = family; r.fsize = size; r.fweight = weight; return r; }
};
typedef bss_snippet_font_t      BSS_FONT;

inline bool             isEmpty(const bss_snippet_font_t& a){ return a.ffamily.isEmpty() && a.fsize == 0 && a.fweight == 0; }

typedef ssrgb_t (*fnrgb_fn)(const sscolorset_t&);



struct bss_snippet_size_t: public sshvlimits_t
{
  bss_snippet_size_t(): sshvlimits_t(sshvlimits_t::empty()){}
  bss_snippet_size_t(const sshvlimits_t& cpy): sshvlimits_t(cpy){} 
};

typedef bss_snippet_size_t      BSS_SIZE;
inline bss_snippet_size_t       operator+(const bss_snippet_size_t& a, const bss_snippet_size_t& b){  bss_snippet_size_t result;  for (int i=0; i<bss_snippet_size_t::_HV_COUNT; i++) result.limits[i] = a.limits[i] == -1 ? b.limits[i] : a.limits[i];   return result;   }
inline bss_snippet_size_t&      operator+=(bss_snippet_size_t& a, const bss_snippet_size_t& b){  a = a+b; return a; }
inline bool             isEmpty(const bss_snippet_size_t& a){ return a.limits[0] == -1 && a.limits[1] == -1 && a.limits[2] == -1 && a.limits[3] == -1; }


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
  enum  { BA_ALL = BA_LEFT|BA_TOP|BA_RIGHT|BA_BOTTOM };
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

inline bool   isEmpty(const bss_snippet_margin_t& a){ return a.sideuse == 0; }
inline bool   isEmpty(const bss_snippet_padding_t& a){ return a.sideuse == 0; }
inline bss_snippet_margin_t  operator+(const bss_snippet_margin_t& a1, const bss_snippet_margin_t& a2)
{ bss_snippet_margin_t result;  (bss_snippet_boxaddix_t&)result = (const bss_snippet_boxaddix_t&)a1 + (const bss_snippet_boxaddix_t&)a2; return result;  }
inline bss_snippet_padding_t  operator+(const bss_snippet_padding_t& a1, const bss_snippet_padding_t& a2)
{ bss_snippet_padding_t result;  (bss_snippet_boxaddix_t&)result = (const bss_snippet_boxaddix_t&)a1 + (const bss_snippet_boxaddix_t&)a2; return result;  }


static const char* _bss_prefix_gradi[][4] = 
{     
  {   // 1. INV_OFF
    "qlineargradient(x1:1, y1:0, x2:0, y2:0, ",
    "qlineargradient(x1:0, y1:1, x2:0, y2:0, ",
    "qlineargradient(x1:0, y1:0, x2:1, y2:0, ",
    "qlineargradient(x1:0, y1:0, x2:0, y2:1, "
  },
  {   // 2. INV_ON
    "qlineargradient(x1:0, y1:0, x2:1, y2:0, ",
    "qlineargradient(x1:0, y1:0, x2:0, y2:1, ",
    "qlineargradient(x1:1, y1:0, x2:0, y2:0, ",
    "qlineargradient(x1:0, y1:1, x2:0, y2:0, "
  },
  {   // 3. INV_PERPENDICULAR1
    "qlineargradient(x1:0, y1:1, x2:0, y2:0, ",
    "qlineargradient(x1:1, y1:0, x2:0, y2:0, ",
    "qlineargradient(x1:0, y1:0, x2:0, y2:1, ",
    "qlineargradient(x1:0, y1:0, x2:1, y2:0, ",
  },
  {   // 4. INV_PERPENDICULAR2
    "qlineargradient(x1:0, y1:0, x2:0, y2:1, ",
    "qlineargradient(x1:0, y1:0, x2:1, y2:0, ",
    "qlineargradient(x1:0, y1:1, x2:0, y2:0, ",
    "qlineargradient(x1:1, y1:0, x2:0, y2:0, "
  }
};


#define _BSS_BORDER_INIT(SIDE, IMP)       bss_snippet_border_t result; \
                                          if (IMP == false) \
                                          { result.sideuse = 0xF; result.sidelen[0] = result.sidelen[1] = result.sidelen[2] = result.sidelen[3] = 0; } \
                                          else  result.sideuse = 1 << (SIDE); \
                                          result.sidelen[SIDE] = len;

#define _BSS_BORDER_INIT_NONE(SIDE)        bss_snippet_border_t result; \
                                          result.sideuse = 1 << (SIDE); \
                                          result.sidelen[SIDE] = 0;

#define _BSS_BORDER_INIT2(SIDE1, SIDE2, IMP) \
                                          bss_snippet_border_t result; \
                                          if (IMP == false) \
                                          { result.sideuse = 0xF; result.sidelen[0] = result.sidelen[1] = result.sidelen[2] = result.sidelen[3] = 0; } \
                                          else  result.sideuse = (1 << (SIDE1)) | (1 << (SIDE2)); \
                                          result.sidelen[SIDE1] = result.sidelen[SIDE2] = len;

#define _BSS_BORDER_INIT2_NONE(SIDE1, SIDE2)   bss_snippet_border_t result; \
                                          result.sideuse = (1 << (SIDE1)) | (1 << (SIDE2)); \
                                          result.sidelen[SIDE1] = result.sidelen[SIDE2] = 0;


#define _BSS_BORDER_INIT4_L(SAME)         bss_snippet_border_t result; \
                                          result.sideuse = 0xF | (SAME? bss_snippet_border_t::SU_LOOKS_LIKE_SAME : 0); \
                                          result.sidelen[0] = result.sidelen[1] = result.sidelen[2] = result.sidelen[3] = len;

#define _BSS_BORDER_INIT4_P(SAME)         bss_snippet_border_t result; \
                                          result.sideuse = 0xF | (SAME? bss_snippet_border_t::SU_LOOKS_LIKE_SAME : 0); \
                                          result.sidelen[0] = result.sidelen[1] = result.sidelen[2] = result.sidelen[3] = 0;

#define _BSS_BORDER_INIT4_NONE            bss_snippet_border_t result; \
                                          result.sideuse = 0xF | bss_snippet_border_t::SU_LOOKS_LIKE_SAME; \
                                          result.sidelen[0] = result.sidelen[1] = result.sidelen[2] = result.sidelen[3] = 0;

#define _BSS_BORDER_CLR(SIDE, clr)        result.snippet[SIDE] = bss_snippet_t(QString("#%1").arg(clr, SSFMT));
#define _BSS_BORDER_FCLR(SIDE, pfn)       result.snippet[SIDE] = bss_snippet_t(QString("#%1"), pfn);

#define _BSS_BORDER_GRADI(SIDE, ...)      result.snippet[SIDE] = bss_snippet_t(__VA_ARGS__); \
                                          result.snippet[SIDE].code = _bss_prefix_gradi[(inv & (1<<SIDE))? inv & INV_PERPENDICULAR? 2 : inv & INV_PERPENDICULAR2 ? 3 : 1 : 0][SIDE] + result.snippet[SIDE].code + ")";
                                    
#define _BSS_RETURN                       return result;

struct bss_snippet_border_t
{
  enum  { 
    SU_LEFT=0x1, SU_TOP=0x2, SU_RIGHT=0x4, SU_BOTTOM=0x8, 
    SU_ANY = 0xF,
    SU_ALL = 0xF,
    SU_RADIUS=0x10,
    SU_LOOKS_LIKE_SAME=0x20
        };
  
  enum  INVERSING_DIRECTION {  INV_STANDARD=0x00, INV_PERPENDICULAR=0x10, INV_PERPENDICULAR2=0x20,
                               
                            }; 
  int             sideuse;
  int             sidelen[4];
  bss_snippet_t   snippet[4];
  int             radlen;
  bss_snippet_border_t(): sideuse(0){}
  
  static bss_snippet_border_t    none(){ _BSS_BORDER_INIT4_NONE _BSS_RETURN }
  static bss_snippet_border_t    radius(int len){ bss_snippet_border_t result;  result.sideuse = SU_RADIUS; result.radlen = len; return result; }
  
  static bss_snippet_border_t    left(int len, ssrgb_t code){ _BSS_BORDER_INIT(0, false); _BSS_BORDER_CLR(0, code); _BSS_RETURN }
  static bss_snippet_border_t    left(int len, fnrgb_fn pfn){ _BSS_BORDER_INIT(0, false); _BSS_BORDER_FCLR(0, pfn); _BSS_RETURN }
  static bss_snippet_border_t    left(int len, QString gradi_stop_snip, int inv=0){ _BSS_BORDER_INIT(0, false) _BSS_BORDER_GRADI(0, gradi_stop_snip); _BSS_RETURN }
  static bss_snippet_border_t    left(int len, QString gradi_stop_snip, fnrgb_fn pfn1, int inv=0){ _BSS_BORDER_INIT(0, false) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1); _BSS_RETURN }
  static bss_snippet_border_t    left(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, int inv=0){ _BSS_BORDER_INIT(0, false) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2); _BSS_RETURN }
  static bss_snippet_border_t    left(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, int inv=0){ _BSS_BORDER_INIT(0, false) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_RETURN }
  static bss_snippet_border_t    left(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, int inv=0){ _BSS_BORDER_INIT(0, false) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_RETURN }
  static bss_snippet_border_t    left(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5, int inv=0){ _BSS_BORDER_INIT(0, false) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_RETURN }
  static bss_snippet_border_t    left_imp(int len, ssrgb_t code){ _BSS_BORDER_INIT(0, true); _BSS_BORDER_CLR(0, code); _BSS_RETURN }
  static bss_snippet_border_t    left_imp(int len, fnrgb_fn pfn){ _BSS_BORDER_INIT(0, true); _BSS_BORDER_FCLR(0, pfn); _BSS_RETURN }
  static bss_snippet_border_t    left_imp(int len, QString gradi_stop_snip, int inv=0){ _BSS_BORDER_INIT(0, true) _BSS_BORDER_GRADI(0, gradi_stop_snip); _BSS_RETURN }
  static bss_snippet_border_t    left_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, int inv=0){ _BSS_BORDER_INIT(0, true) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1); _BSS_RETURN }
  static bss_snippet_border_t    left_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, int inv=0){ _BSS_BORDER_INIT(0, true) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2); _BSS_RETURN }
  static bss_snippet_border_t    left_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, int inv=0){ _BSS_BORDER_INIT(0, true) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_RETURN }
  static bss_snippet_border_t    left_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, int inv=0){ _BSS_BORDER_INIT(0, true) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_RETURN }
  static bss_snippet_border_t    left_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5, int inv=0){ _BSS_BORDER_INIT(0, true) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_RETURN }
  static bss_snippet_border_t    left_none(){ _BSS_BORDER_INIT_NONE(0); _BSS_RETURN }
  
  static bss_snippet_border_t    top(int len, ssrgb_t code){ _BSS_BORDER_INIT(1, false); _BSS_BORDER_CLR(1, code); _BSS_RETURN }
  static bss_snippet_border_t    top(int len, fnrgb_fn pfn){ _BSS_BORDER_INIT(1, false); _BSS_BORDER_FCLR(1, pfn); _BSS_RETURN }
  static bss_snippet_border_t    top(int len, QString gradi_stop_snip, int inv=0){ _BSS_BORDER_INIT(1, false) _BSS_BORDER_GRADI(1, gradi_stop_snip); _BSS_RETURN }
  static bss_snippet_border_t    top(int len, QString gradi_stop_snip, fnrgb_fn pfn1, int inv=0){ _BSS_BORDER_INIT(1, false) _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1); _BSS_RETURN }
  static bss_snippet_border_t    top(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, int inv=0){ _BSS_BORDER_INIT(1, false) _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2); _BSS_RETURN }
  static bss_snippet_border_t    top(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, int inv=0){ _BSS_BORDER_INIT(1, false) _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_RETURN }
  static bss_snippet_border_t    top(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, int inv=0){ _BSS_BORDER_INIT(1, false) _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_RETURN }
  static bss_snippet_border_t    top(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5, int inv=0){ _BSS_BORDER_INIT(1, false) _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_RETURN }
  static bss_snippet_border_t    top_imp(int len, ssrgb_t code){ _BSS_BORDER_INIT(1, true); _BSS_BORDER_CLR(1, code); _BSS_RETURN }
  static bss_snippet_border_t    top_imp(int len, fnrgb_fn pfn){ _BSS_BORDER_INIT(1, true); _BSS_BORDER_FCLR(1, pfn); _BSS_RETURN }
  static bss_snippet_border_t    top_imp(int len, QString gradi_stop_snip, int inv=0){ _BSS_BORDER_INIT(1, true) _BSS_BORDER_GRADI(1, gradi_stop_snip); _BSS_RETURN }
  static bss_snippet_border_t    top_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, int inv=0){ _BSS_BORDER_INIT(1, true) _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1); _BSS_RETURN }
  static bss_snippet_border_t    top_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, int inv=0){ _BSS_BORDER_INIT(1, true) _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2); _BSS_RETURN }
  static bss_snippet_border_t    top_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, int inv=0){ _BSS_BORDER_INIT(1, true) _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_RETURN }
  static bss_snippet_border_t    top_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, int inv=0){ _BSS_BORDER_INIT(1, true) _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_RETURN }
  static bss_snippet_border_t    top_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5, int inv=0){ _BSS_BORDER_INIT(1, true) _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_RETURN }
  static bss_snippet_border_t    top_none(){ _BSS_BORDER_INIT_NONE(1); _BSS_RETURN }
  
  static bss_snippet_border_t    right(int len, ssrgb_t code){ _BSS_BORDER_INIT(2, false); _BSS_BORDER_CLR(2, code); _BSS_RETURN }
  static bss_snippet_border_t    right(int len, fnrgb_fn pfn){ _BSS_BORDER_INIT(2, false); _BSS_BORDER_FCLR(2, pfn); _BSS_RETURN }
  static bss_snippet_border_t    right(int len, QString gradi_stop_snip, int inv=0){ _BSS_BORDER_INIT(2, false) _BSS_BORDER_GRADI(2, gradi_stop_snip); _BSS_RETURN }
  static bss_snippet_border_t    right(int len, QString gradi_stop_snip, fnrgb_fn pfn1, int inv=0){ _BSS_BORDER_INIT(2, false) _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1); _BSS_RETURN }
  static bss_snippet_border_t    right(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, int inv=0){ _BSS_BORDER_INIT(2, false) _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2); _BSS_RETURN }
  static bss_snippet_border_t    right(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, int inv=0){ _BSS_BORDER_INIT(2, false) _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_RETURN }
  static bss_snippet_border_t    right(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, int inv=0){ _BSS_BORDER_INIT(2, false) _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_RETURN }
  static bss_snippet_border_t    right(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5, int inv=0){ _BSS_BORDER_INIT(2, false) _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_RETURN }
  static bss_snippet_border_t    right_imp(int len, ssrgb_t code){ _BSS_BORDER_INIT(2, true); _BSS_BORDER_CLR(2, code); _BSS_RETURN }
  static bss_snippet_border_t    right_imp(int len, fnrgb_fn pfn){ _BSS_BORDER_INIT(2, true); _BSS_BORDER_FCLR(2, pfn); _BSS_RETURN }
  static bss_snippet_border_t    right_imp(int len, QString gradi_stop_snip, int inv=0){ _BSS_BORDER_INIT(2, true) _BSS_BORDER_GRADI(2, gradi_stop_snip); _BSS_RETURN }
  static bss_snippet_border_t    right_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, int inv=0){ _BSS_BORDER_INIT(2, true) _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1); _BSS_RETURN }
  static bss_snippet_border_t    right_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, int inv=0){ _BSS_BORDER_INIT(2, true) _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2); _BSS_RETURN }
  static bss_snippet_border_t    right_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, int inv=0){ _BSS_BORDER_INIT(2, true) _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_RETURN }
  static bss_snippet_border_t    right_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, int inv=0){ _BSS_BORDER_INIT(2, true) _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_RETURN }
  static bss_snippet_border_t    right_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5, int inv=0){ _BSS_BORDER_INIT(2, true) _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_RETURN }
  static bss_snippet_border_t    right_none(){ _BSS_BORDER_INIT_NONE(2); _BSS_RETURN }
  
  static bss_snippet_border_t    bottom(int len, ssrgb_t code){ _BSS_BORDER_INIT(3, false); _BSS_BORDER_CLR(3, code); _BSS_RETURN }
  static bss_snippet_border_t    bottom(int len, fnrgb_fn pfn){ _BSS_BORDER_INIT(3, false); _BSS_BORDER_FCLR(3, pfn); _BSS_RETURN }
  static bss_snippet_border_t    bottom(int len, QString gradi_stop_snip, int inv=0){ _BSS_BORDER_INIT(3, false) _BSS_BORDER_GRADI(3, gradi_stop_snip); _BSS_RETURN }
  static bss_snippet_border_t    bottom(int len, QString gradi_stop_snip, fnrgb_fn pfn1, int inv=0){ _BSS_BORDER_INIT(3, false) _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1); _BSS_RETURN }
  static bss_snippet_border_t    bottom(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, int inv=0){ _BSS_BORDER_INIT(3, false) _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2); _BSS_RETURN }
  static bss_snippet_border_t    bottom(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, int inv=0){ _BSS_BORDER_INIT(3, false) _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_RETURN }
  static bss_snippet_border_t    bottom(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, int inv=0){ _BSS_BORDER_INIT(3, false) _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_RETURN }
  static bss_snippet_border_t    bottom(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5, int inv=0){ _BSS_BORDER_INIT(3, false) _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_RETURN }
  static bss_snippet_border_t    bottom_imp(int len, ssrgb_t code){ _BSS_BORDER_INIT(3, true); _BSS_BORDER_CLR(3, code); _BSS_RETURN }
  static bss_snippet_border_t    bottom_imp(int len, fnrgb_fn pfn){ _BSS_BORDER_INIT(3, true); _BSS_BORDER_FCLR(3, pfn); _BSS_RETURN }
  static bss_snippet_border_t    bottom_imp(int len, QString gradi_stop_snip, int inv=0){ _BSS_BORDER_INIT(3, true) _BSS_BORDER_GRADI(3, gradi_stop_snip); _BSS_RETURN }
  static bss_snippet_border_t    bottom_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, int inv=0){ _BSS_BORDER_INIT(3, true) _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1); _BSS_RETURN }
  static bss_snippet_border_t    bottom_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, int inv=0){ _BSS_BORDER_INIT(3, true) _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2); _BSS_RETURN }
  static bss_snippet_border_t    bottom_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, int inv=0){ _BSS_BORDER_INIT(3, true) _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_RETURN }
  static bss_snippet_border_t    bottom_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, int inv=0){ _BSS_BORDER_INIT(3, true) _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_RETURN }
  static bss_snippet_border_t    bottom_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5, int inv=0){ _BSS_BORDER_INIT(3, true) _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_RETURN }
  static bss_snippet_border_t    bottom_none(){ _BSS_BORDER_INIT_NONE(3); _BSS_RETURN }
  
  static bss_snippet_border_t    lt(int len, ssrgb_t code){ _BSS_BORDER_INIT2(0,1, false); _BSS_BORDER_CLR(0, code); _BSS_BORDER_CLR(1, code); _BSS_RETURN }
  static bss_snippet_border_t    lt(int len, fnrgb_fn pfn){ _BSS_BORDER_INIT2(0,1, false); _BSS_BORDER_FCLR(0, pfn); _BSS_BORDER_FCLR(1, pfn); _BSS_RETURN }
  static bss_snippet_border_t    lt(int len, QString gradi_stop_snip, int inv=0){ _BSS_BORDER_INIT2(0,1, false) _BSS_BORDER_GRADI(0, gradi_stop_snip); _BSS_BORDER_GRADI(1, gradi_stop_snip); _BSS_RETURN }
  static bss_snippet_border_t    lt(int len, QString gradi_stop_snip, fnrgb_fn pfn1, int inv=0){ _BSS_BORDER_INIT2(0,1, false) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1); _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1); _BSS_RETURN }
  static bss_snippet_border_t    lt(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, int inv=0){ _BSS_BORDER_INIT2(0,1, false) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2); _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2); _BSS_RETURN }
  static bss_snippet_border_t    lt(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, int inv=0){ _BSS_BORDER_INIT2(0,1, false) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_RETURN }
  static bss_snippet_border_t    lt(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, int inv=0){ _BSS_BORDER_INIT2(0,1, false) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_RETURN }
  static bss_snippet_border_t    lt(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5, int inv=0){ _BSS_BORDER_INIT2(0,1, false) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_RETURN }
  static bss_snippet_border_t    lt_imp(int len, ssrgb_t code){ _BSS_BORDER_INIT2(0,1, true); _BSS_BORDER_CLR(0, code); _BSS_BORDER_CLR(1, code); _BSS_RETURN }
  static bss_snippet_border_t    lt_imp(int len, fnrgb_fn pfn){ _BSS_BORDER_INIT2(0,1, true); _BSS_BORDER_FCLR(0, pfn); _BSS_BORDER_FCLR(1, pfn); _BSS_RETURN }
  static bss_snippet_border_t    lt_imp(int len, QString gradi_stop_snip, int inv=0){ _BSS_BORDER_INIT2(0,1, true) _BSS_BORDER_GRADI(0, gradi_stop_snip); _BSS_BORDER_GRADI(1, gradi_stop_snip); _BSS_RETURN }
  static bss_snippet_border_t    lt_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, int inv=0){ _BSS_BORDER_INIT2(0,1, true) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1); _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1); _BSS_RETURN }
  static bss_snippet_border_t    lt_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, int inv=0){ _BSS_BORDER_INIT2(0,1, true) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2); _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2); _BSS_RETURN }
  static bss_snippet_border_t    lt_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, int inv=0){ _BSS_BORDER_INIT2(0,1, true) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_RETURN }
  static bss_snippet_border_t    lt_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, int inv=0){ _BSS_BORDER_INIT2(0,1, true) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_RETURN }
  static bss_snippet_border_t    lt_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5, int inv=0){ _BSS_BORDER_INIT2(0,1, true) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_RETURN }
  static bss_snippet_border_t    lt_none(){ _BSS_BORDER_INIT2_NONE(0,1); _BSS_RETURN }
  
  static bss_snippet_border_t    rb(int len, ssrgb_t code){ _BSS_BORDER_INIT2(2,3, false); _BSS_BORDER_CLR(2, code); _BSS_BORDER_CLR(3, code); _BSS_RETURN }
  static bss_snippet_border_t    rb(int len, fnrgb_fn pfn){ _BSS_BORDER_INIT2(2,3, false); _BSS_BORDER_FCLR(2, pfn); _BSS_BORDER_FCLR(3, pfn); _BSS_RETURN }
  static bss_snippet_border_t    rb(int len, QString gradi_stop_snip, int inv=0){ _BSS_BORDER_INIT2(2,3, false) _BSS_BORDER_GRADI(2, gradi_stop_snip); _BSS_BORDER_GRADI(3, gradi_stop_snip); _BSS_RETURN }
  static bss_snippet_border_t    rb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, int inv=0){ _BSS_BORDER_INIT2(2,3, false) _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1); _BSS_RETURN }
  static bss_snippet_border_t    rb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, int inv=0){ _BSS_BORDER_INIT2(2,3, false) _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2); _BSS_RETURN }
  static bss_snippet_border_t    rb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, int inv=0){ _BSS_BORDER_INIT2(2,3, false) _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_RETURN }
  static bss_snippet_border_t    rb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, int inv=0){ _BSS_BORDER_INIT2(2,3, false) _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_RETURN }
  static bss_snippet_border_t    rb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5, int inv=0){ _BSS_BORDER_INIT2(2,3, false) _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_RETURN }
  static bss_snippet_border_t    rb_imp(int len, ssrgb_t code){ _BSS_BORDER_INIT2(2,3, true); _BSS_BORDER_CLR(2, code); _BSS_BORDER_CLR(3, code); _BSS_RETURN }
  static bss_snippet_border_t    rb_imp(int len, fnrgb_fn pfn){ _BSS_BORDER_INIT2(2,3, true); _BSS_BORDER_FCLR(2, pfn); _BSS_BORDER_FCLR(3, pfn); _BSS_RETURN }
  static bss_snippet_border_t    rb_imp(int len, QString gradi_stop_snip, int inv=0){ _BSS_BORDER_INIT2(2,3, true) _BSS_BORDER_GRADI(2, gradi_stop_snip); _BSS_BORDER_GRADI(3, gradi_stop_snip); _BSS_RETURN }
  static bss_snippet_border_t    rb_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, int inv=0){ _BSS_BORDER_INIT2(2,3, true) _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1); _BSS_RETURN }
  static bss_snippet_border_t    rb_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, int inv=0){ _BSS_BORDER_INIT2(2,3, true) _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2); _BSS_RETURN }
  static bss_snippet_border_t    rb_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, int inv=0){ _BSS_BORDER_INIT2(2,3, true) _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_RETURN }
  static bss_snippet_border_t    rb_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, int inv=0){ _BSS_BORDER_INIT2(2,3, true) _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_RETURN }
  static bss_snippet_border_t    rb_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5, int inv=0){ _BSS_BORDER_INIT2(2,3, true) _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_RETURN }
  static bss_snippet_border_t    rb_none(){ _BSS_BORDER_INIT2_NONE(2,3); _BSS_RETURN }
  
  static bss_snippet_border_t    lr(int len, ssrgb_t code){ _BSS_BORDER_INIT2(0,2, false); _BSS_BORDER_CLR(0, code); _BSS_BORDER_CLR(2, code); _BSS_RETURN }
  static bss_snippet_border_t    lr(int len, fnrgb_fn pfn){ _BSS_BORDER_INIT2(0,2, false); _BSS_BORDER_FCLR(0, pfn); _BSS_BORDER_FCLR(2, pfn); _BSS_RETURN }
  static bss_snippet_border_t    lr(int len, QString gradi_stop_snip, int inv=0){ _BSS_BORDER_INIT2(0,2, false) _BSS_BORDER_GRADI(0, gradi_stop_snip); _BSS_BORDER_GRADI(2, gradi_stop_snip); _BSS_RETURN }
  static bss_snippet_border_t    lr(int len, QString gradi_stop_snip, fnrgb_fn pfn1, int inv=0){ _BSS_BORDER_INIT2(0,2, false) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1); _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1); _BSS_RETURN }
  static bss_snippet_border_t    lr(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, int inv=0){ _BSS_BORDER_INIT2(0,2, false) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2); _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2); _BSS_RETURN }
  static bss_snippet_border_t    lr(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, int inv=0){ _BSS_BORDER_INIT2(0,2, false) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_RETURN }
  static bss_snippet_border_t    lr(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, int inv=0){ _BSS_BORDER_INIT2(0,2, false) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_RETURN }
  static bss_snippet_border_t    lr(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5, int inv=0){ _BSS_BORDER_INIT2(0,2, false) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_RETURN }
  static bss_snippet_border_t    lr_imp(int len, ssrgb_t code){ _BSS_BORDER_INIT2(0,2, true); _BSS_BORDER_CLR(0, code); _BSS_BORDER_CLR(2, code); _BSS_RETURN }
  static bss_snippet_border_t    lr_imp(int len, fnrgb_fn pfn){ _BSS_BORDER_INIT2(0,2, true); _BSS_BORDER_FCLR(0, pfn); _BSS_BORDER_FCLR(2, pfn); _BSS_RETURN }
  static bss_snippet_border_t    lr_imp(int len, QString gradi_stop_snip, int inv=0){ _BSS_BORDER_INIT2(0,2, true) _BSS_BORDER_GRADI(0, gradi_stop_snip); _BSS_BORDER_GRADI(2, gradi_stop_snip); _BSS_RETURN }
  static bss_snippet_border_t    lr_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, int inv=0){ _BSS_BORDER_INIT2(0,2, true) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1); _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1); _BSS_RETURN }
  static bss_snippet_border_t    lr_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, int inv=0){ _BSS_BORDER_INIT2(0,2, true) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2); _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2); _BSS_RETURN }
  static bss_snippet_border_t    lr_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, int inv=0){ _BSS_BORDER_INIT2(0,2, true) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_RETURN }
  static bss_snippet_border_t    lr_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, int inv=0){ _BSS_BORDER_INIT2(0,2, true) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_RETURN }
  static bss_snippet_border_t    lr_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5, int inv=0){ _BSS_BORDER_INIT2(0,2, true) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_RETURN }
  static bss_snippet_border_t    lr_none(){ _BSS_BORDER_INIT2_NONE(0,2); _BSS_RETURN }
  
  static bss_snippet_border_t    tb(int len, ssrgb_t code){ _BSS_BORDER_INIT2(1,3, false); _BSS_BORDER_CLR(1, code); _BSS_BORDER_CLR(3, code); _BSS_RETURN }
  static bss_snippet_border_t    tb(int len, fnrgb_fn pfn){ _BSS_BORDER_INIT2(1,3, false); _BSS_BORDER_FCLR(1, pfn); _BSS_BORDER_FCLR(3, pfn); _BSS_RETURN }
  static bss_snippet_border_t    tb(int len, QString gradi_stop_snip, int inv=0){ _BSS_BORDER_INIT2(1,3, false) _BSS_BORDER_GRADI(1, gradi_stop_snip); _BSS_BORDER_GRADI(3, gradi_stop_snip); _BSS_RETURN }
  static bss_snippet_border_t    tb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, int inv=0){ _BSS_BORDER_INIT2(1,3, false) _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1); _BSS_RETURN }
  static bss_snippet_border_t    tb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, int inv=0){ _BSS_BORDER_INIT2(1,3, false) _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2); _BSS_RETURN }
  static bss_snippet_border_t    tb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, int inv=0){ _BSS_BORDER_INIT2(1,3, false) _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_RETURN }
  static bss_snippet_border_t    tb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, int inv=0){ _BSS_BORDER_INIT2(1,3, false) _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_RETURN }
  static bss_snippet_border_t    tb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5, int inv=0){ _BSS_BORDER_INIT2(1,3, false) _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_RETURN }
  static bss_snippet_border_t    tb_imp(int len, ssrgb_t code){ _BSS_BORDER_INIT2(1,3, true); _BSS_BORDER_CLR(1, code); _BSS_BORDER_CLR(3, code); _BSS_RETURN }
  static bss_snippet_border_t    tb_imp(int len, fnrgb_fn pfn){ _BSS_BORDER_INIT2(1,3, true); _BSS_BORDER_FCLR(1, pfn); _BSS_BORDER_FCLR(3, pfn); _BSS_RETURN }
  static bss_snippet_border_t    tb_imp(int len, QString gradi_stop_snip, int inv=0){ _BSS_BORDER_INIT2(1,3, true) _BSS_BORDER_GRADI(1, gradi_stop_snip); _BSS_BORDER_GRADI(3, gradi_stop_snip); _BSS_RETURN }
  static bss_snippet_border_t    tb_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, int inv=0){ _BSS_BORDER_INIT2(1,3, true) _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1); _BSS_RETURN }
  static bss_snippet_border_t    tb_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, int inv=0){ _BSS_BORDER_INIT2(1,3, true) _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2); _BSS_RETURN }
  static bss_snippet_border_t    tb_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, int inv=0){ _BSS_BORDER_INIT2(1,3, true) _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_RETURN }
  static bss_snippet_border_t    tb_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, int inv=0){ _BSS_BORDER_INIT2(1,3, true) _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_RETURN }
  static bss_snippet_border_t    tb_imp(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5, int inv=0){ _BSS_BORDER_INIT2(1,3, true) _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_RETURN }
  static bss_snippet_border_t    tb_none(){ _BSS_BORDER_INIT2_NONE(1,3); _BSS_RETURN }
  
  static bss_snippet_border_t    ltrb(int len, ssrgb_t code){ _BSS_BORDER_INIT4_L(true) _BSS_BORDER_CLR(0, code); _BSS_BORDER_CLR(1, code); _BSS_BORDER_CLR(2, code); _BSS_BORDER_CLR(3, code); _BSS_RETURN }
  static bss_snippet_border_t    ltrb(int len, fnrgb_fn pfn){ _BSS_BORDER_INIT4_L(true) _BSS_BORDER_FCLR(0, pfn); _BSS_BORDER_FCLR(1, pfn); _BSS_BORDER_FCLR(2, pfn); _BSS_BORDER_FCLR(3, pfn); _BSS_RETURN }
  static bss_snippet_border_t    ltrb(int len, QString gradi_stop_snip, int inv=0){ _BSS_BORDER_INIT4_L(true) _BSS_BORDER_GRADI(0, gradi_stop_snip); _BSS_BORDER_GRADI(1, gradi_stop_snip); _BSS_BORDER_GRADI(2, gradi_stop_snip); _BSS_BORDER_GRADI(3, gradi_stop_snip); _BSS_RETURN }
  static bss_snippet_border_t    ltrb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, int inv=0){ _BSS_BORDER_INIT4_L(false) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1); _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1); _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1); _BSS_RETURN }
  static bss_snippet_border_t    ltrb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, int inv=0){ _BSS_BORDER_INIT4_L(false) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2); _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2); _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2); _BSS_RETURN }
  static bss_snippet_border_t    ltrb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, int inv=0){ _BSS_BORDER_INIT4_L(false) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2, pfn3); _BSS_RETURN }
  static bss_snippet_border_t    ltrb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, int inv=0){ _BSS_BORDER_INIT4_L(false) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4); _BSS_RETURN }
  static bss_snippet_border_t    ltrb(int len, QString gradi_stop_snip, fnrgb_fn pfn1, fnrgb_fn pfn2, fnrgb_fn pfn3, fnrgb_fn pfn4, fnrgb_fn pfn5, int inv=0){ _BSS_BORDER_INIT4_L(false) _BSS_BORDER_GRADI(0, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_BORDER_GRADI(1, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_BORDER_GRADI(2, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_BORDER_GRADI(3, gradi_stop_snip, pfn1, pfn2, pfn3, pfn4, pfn5); _BSS_RETURN }
  static bss_snippet_border_t    ltrb_none(){ _BSS_BORDER_INIT4_NONE _BSS_RETURN }
};

typedef bss_snippet_border_t BSS_BORDER;


inline bss_snippet_border_t  operator+(const bss_snippet_border_t& a1, const bss_snippet_border_t& a2)
{
  bss_snippet_border_t result;
  for (int i=0; i<5; i++)
  {
    int bit = 1<<i;
    const bss_snippet_border_t* pa = nullptr;
    if (a2.sideuse & bit)
    {
      if (a2.sidelen[i] == 0 && a1.sideuse & bit)
        pa = &a1;
      else
        pa = &a2;
    }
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

struct bss_snippet_tricks_t
{
//  enum  { ROT_VERT=0x1, ROT_HORZ=0x2 };
  int rotate;
  enum  { 
    SU_LEFT=0x1, SU_TOP=0x2, SU_RIGHT=0x4, SU_BOTTOM=0x8, 
    SU_ANY = 0xF,
    SU_ALL = 0xF,
        };
  int aura;
  bss_snippet_tricks_t(): rotate(0), aura(0){}
  static bss_snippet_tricks_t  coverup_left(){ bss_snippet_tricks_t result; result.aura = SU_RIGHT; return result; }
  static bss_snippet_tricks_t  coverup_right(){ bss_snippet_tricks_t result; result.aura = SU_LEFT; return result; }
  static bss_snippet_tricks_t  coverup_top(){ bss_snippet_tricks_t result; result.aura = SU_BOTTOM; return result; }
  static bss_snippet_tricks_t  coverup_bottom(){ bss_snippet_tricks_t result; result.aura = SU_TOP; return result; }
  static bss_snippet_tricks_t  coverup_lt(){ bss_snippet_tricks_t result; result.aura = SU_RIGHT | SU_BOTTOM; return result; }
  static bss_snippet_tricks_t  coverup_lr(){ bss_snippet_tricks_t result; result.aura = SU_RIGHT | SU_RIGHT; return result; }
  static bss_snippet_tricks_t  coverup_lb(){ bss_snippet_tricks_t result; result.aura = SU_RIGHT | SU_TOP; return result; }
  static bss_snippet_tricks_t  coverup_rt(){ bss_snippet_tricks_t result; result.aura = SU_LEFT | SU_BOTTOM; return result; }
  static bss_snippet_tricks_t  coverup_rb(){ bss_snippet_tricks_t result; result.aura = SU_LEFT | SU_TOP; return result; }
  static bss_snippet_tricks_t  coverup_tb(){ bss_snippet_tricks_t result; result.aura = SU_BOTTOM | SU_TOP; return result; }
};

typedef bss_snippet_tricks_t BSS_TRICKS;


inline bss_snippet_tricks_t  operator+(const bss_snippet_tricks_t& /*a1*/, const bss_snippet_tricks_t& a2)
{
  return a2;
}

enum  // bss_snippetron mask
{
  BSSP_FONT     =0x1,
  BSSP_SIZE     =0x2,
  BSSP_SNIPPET  =0x4,
  BSSP_MARGIN   =0x8,
  BSSP_PADDING  =0x10,
  BSSP_BORDER   =0x20,
};

struct  bss_snippetron_t
{
  bss_snippet_font_t        font;
  bss_snippet_size_t        size;
  bss_snippet_explicit_t    snipexplicit;
  bss_snippet_margin_t      margin;
  bss_snippet_padding_t     padding;
  bss_snippet_border_t      border;
  bss_snippet_tricks_t  autorot;
  
  bss_snippetron_t(){}
  bss_snippetron_t(const bss_snippet_font_t& arg): font(arg){}
  bss_snippetron_t(const bss_snippet_size_t& arg): size(arg){}
  bss_snippetron_t(const bss_snippet_explicit_t& arg): snipexplicit(arg){}
  bss_snippetron_t(const bss_snippet_margin_t& arg): margin(arg){}
  bss_snippetron_t(const bss_snippet_padding_t& arg): padding(arg){}
  bss_snippetron_t(const bss_snippet_border_t& arg): border(arg){}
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
  static bss_snippet_margin_t   ltrb(int llen, int tlen, int rlen, int blen){  bss_snippet_margin_t result; result.sideuse = bss_snippet_boxaddix_t::BA_ALL; result.sideaddix[0] = llen; result.sideaddix[1] = tlen; result.sideaddix[2] = rlen; result.sideaddix[3] = blen; return result; }
  static bss_snippet_margin_t   none(){  bss_snippet_margin_t result; result.sideuse = bss_snippet_boxaddix_t::BA_ALL; result.sideaddix[0] = result.sideaddix[1] = result.sideaddix[2] = result.sideaddix[3] = 0; return result; }  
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
  static bss_snippet_padding_t   ltrb(int llen, int tlen, int rlen, int blen){  bss_snippet_padding_t result; result.sideuse = bss_snippet_boxaddix_t::BA_ALL; result.sideaddix[0] = llen; result.sideaddix[1] = tlen; result.sideaddix[2] = rlen; result.sideaddix[3] = blen; return result; }
  static bss_snippet_padding_t   none(){  bss_snippet_padding_t result; result.sideuse = bss_snippet_boxaddix_t::BA_ALL; result.sideaddix[0] = result.sideaddix[1] = result.sideaddix[2] = result.sideaddix[3] = 0; return result; }  
};


/////////// summators


inline BSS_SNIPPETRON  operator+(const bss_snippet_font_t& arg, const bss_snippet_explicit_t& s){ bss_snippetron_t result;  result.snipexplicit = s; result.font = arg; return result; }
  inline BSS_SNIPPETRON  operator+(const bss_snippet_explicit_t& s, const bss_snippet_font_t& arg){ bss_snippetron_t result;  result.snipexplicit = s; result.font = arg; return result; }
inline BSS_SNIPPETRON  operator+(const bss_snippet_size_t& arg, const bss_snippet_explicit_t& s){ bss_snippetron_t result;  result.snipexplicit = s; result.size = arg; return result; }
  inline BSS_SNIPPETRON  operator+(const bss_snippet_explicit_t& s, const bss_snippet_size_t& arg){ bss_snippetron_t result;  result.snipexplicit = s; result.size = arg; return result; }
inline BSS_SNIPPETRON  operator+(const bss_snippet_explicit_t& s, const bss_snippet_margin_t& arg){ bss_snippetron_t result;  result.snipexplicit = s; result.margin = arg; return result; }
  inline BSS_SNIPPETRON  operator+(const bss_snippet_margin_t& arg, const bss_snippet_explicit_t& s){ return s + arg; }
inline BSS_SNIPPETRON  operator+(const bss_snippet_explicit_t& s, const bss_snippet_padding_t& arg){ bss_snippetron_t result;  result.snipexplicit = s; result.padding = arg; return result; }
  inline BSS_SNIPPETRON  operator+(const bss_snippet_padding_t& arg, const bss_snippet_explicit_t& s){ return s + arg; }
inline BSS_SNIPPETRON  operator+(const bss_snippet_explicit_t& s, const bss_snippet_border_t& arg){ bss_snippetron_t result;  result.snipexplicit = s; result.border = arg; return result; }
  inline BSS_SNIPPETRON  operator+(const bss_snippet_border_t& arg, const bss_snippet_explicit_t& s){ return s + arg; }
inline BSS_SNIPPETRON  operator+(const bss_snippet_explicit_t& s, const bss_snippet_tricks_t& arg){ bss_snippetron_t result;  result.snipexplicit = s; result.autorot = arg; return result; }
  inline BSS_SNIPPETRON  operator+(const bss_snippet_tricks_t& arg, const bss_snippet_explicit_t& s){ return s + arg; }

inline BSS_SNIPPETRON  operator+(const bss_snippet_font_t& s, const bss_snippet_size_t& arg){ bss_snippetron_t result;  result.font = s; result.size = arg; return result; }
  inline BSS_SNIPPETRON  operator+(const bss_snippet_size_t& arg, const bss_snippet_font_t& s){ return s + arg; }
inline BSS_SNIPPETRON  operator+(const bss_snippet_font_t& s, const bss_snippet_margin_t& arg){ bss_snippetron_t result;  result.font = s; result.margin = arg; return result; }
  inline BSS_SNIPPETRON  operator+(const bss_snippet_margin_t& arg, const bss_snippet_font_t& s){ return s + arg; }
inline BSS_SNIPPETRON  operator+(const bss_snippet_font_t& s, const bss_snippet_padding_t& arg){ bss_snippetron_t result;  result.font = s; result.padding = arg; return result; }
  inline BSS_SNIPPETRON  operator+(const bss_snippet_padding_t& arg, const bss_snippet_font_t& s){ return s + arg; }
inline BSS_SNIPPETRON  operator+(const bss_snippet_font_t& s, const bss_snippet_border_t& arg){ bss_snippetron_t result;  result.font = s; result.border = arg; return result; }
  inline BSS_SNIPPETRON  operator+(const bss_snippet_border_t& arg, const bss_snippet_font_t& s){ return s + arg; }
inline BSS_SNIPPETRON  operator+(const bss_snippet_font_t& s, const bss_snippet_tricks_t& arg){ bss_snippetron_t result;  result.font = s; result.autorot = arg; return result; }
  inline BSS_SNIPPETRON  operator+(const bss_snippet_tricks_t& arg, const bss_snippet_font_t& s){ return s + arg; }

inline BSS_SNIPPETRON  operator+(const bss_snippet_size_t& s, const bss_snippet_margin_t& arg){ bss_snippetron_t result;  result.size = s; result.margin = arg; return result; }
  inline BSS_SNIPPETRON  operator+(const bss_snippet_margin_t& arg, const bss_snippet_size_t& s){ return s + arg; }
inline BSS_SNIPPETRON  operator+(const bss_snippet_size_t& s, const bss_snippet_padding_t& arg){ bss_snippetron_t result;  result.size = s; result.padding = arg; return result; }
  inline BSS_SNIPPETRON  operator+(const bss_snippet_padding_t& arg, const bss_snippet_size_t& s){ return s + arg; }
inline BSS_SNIPPETRON  operator+(const bss_snippet_size_t& s, const bss_snippet_border_t& arg){ bss_snippetron_t result;  result.size = s; result.border = arg; return result; }
  inline BSS_SNIPPETRON  operator+(const bss_snippet_border_t& arg, const bss_snippet_size_t& s){ return s + arg; }
inline BSS_SNIPPETRON  operator+(const bss_snippet_size_t& s, const bss_snippet_tricks_t& arg){ bss_snippetron_t result;  result.size = s; result.autorot = arg; return result; }
  inline BSS_SNIPPETRON  operator+(const bss_snippet_tricks_t& arg, const bss_snippet_size_t& s){ return s + arg; }

inline BSS_SNIPPETRON  operator+(const bss_snippet_margin_t& s, const bss_snippet_padding_t& arg){ bss_snippetron_t result;  result.margin = s; result.padding = arg; return result; }
  inline BSS_SNIPPETRON  operator+(const bss_snippet_padding_t& arg, const bss_snippet_margin_t& s){ return s + arg; }
inline BSS_SNIPPETRON  operator+(const bss_snippet_margin_t& s, const bss_snippet_border_t& arg){ bss_snippetron_t result;  result.margin = s; result.border = arg; return result; }
  inline BSS_SNIPPETRON  operator+(const bss_snippet_border_t& arg, const bss_snippet_margin_t& s){ return s + arg; }
inline BSS_SNIPPETRON  operator+(const bss_snippet_margin_t& s, const bss_snippet_tricks_t& arg){ bss_snippetron_t result;  result.margin = s; result.autorot = arg; return result; }
  inline BSS_SNIPPETRON  operator+(const bss_snippet_tricks_t& arg, const bss_snippet_margin_t& s){ return s + arg; }

inline BSS_SNIPPETRON  operator+(const bss_snippet_padding_t& s, const bss_snippet_border_t& arg){ bss_snippetron_t result;  result.padding = s; result.border = arg; return result; }
  inline BSS_SNIPPETRON  operator+(const bss_snippet_border_t& arg, const bss_snippet_padding_t& s){ return s + arg; }
inline BSS_SNIPPETRON  operator+(const bss_snippet_padding_t& s, const bss_snippet_tricks_t& arg){ bss_snippetron_t result;  result.padding = s; result.autorot = arg; return result; }
  inline BSS_SNIPPETRON  operator+(const bss_snippet_tricks_t& arg, const bss_snippet_padding_t& s){ return s + arg; }
  
inline BSS_SNIPPETRON  operator+(const bss_snippet_border_t& s, const bss_snippet_tricks_t& arg){ bss_snippetron_t result;  result.border = s; result.autorot = arg; return result; }
  inline BSS_SNIPPETRON  operator+(const bss_snippet_tricks_t& arg, const bss_snippet_border_t& s){ return s + arg; }

inline BSS_SNIPPETRON  operator+(const BSS_SNIPPETRON& s, const QString& snipexplicit){  bss_snippetron_t result(s);  result.snipexplicit = result.snipexplicit + snipexplicit; return result;  }
inline BSS_SNIPPETRON  operator+(const BSS_SNIPPETRON& s, const bss_snippet_explicit_t& arg){  bss_snippetron_t result(s);  result.snipexplicit = arg; return result;  }
inline BSS_SNIPPETRON  operator+(const BSS_SNIPPETRON& s, const bss_snippet_font_t& arg){ bss_snippetron_t result(s);  result.font = arg; return result; }
inline BSS_SNIPPETRON  operator+(const BSS_SNIPPETRON& s, const bss_snippet_size_t& arg){ bss_snippetron_t result(s);  result.size = arg; return result; }
inline BSS_SNIPPETRON  operator+(const BSS_SNIPPETRON& s, const bss_snippet_margin_t& arg){  bss_snippetron_t result(s);  result.margin = result.margin + arg; return result;  }
inline BSS_SNIPPETRON  operator+(const BSS_SNIPPETRON& s, const bss_snippet_padding_t& arg){  bss_snippetron_t result(s);  result.padding = result.padding + arg; return result;  }
inline BSS_SNIPPETRON  operator+(const BSS_SNIPPETRON& s, const bss_snippet_border_t& arg){  bss_snippetron_t result(s);  result.border = result.border + arg; return result;  }
inline BSS_SNIPPETRON  operator+(const BSS_SNIPPETRON& s, const bss_snippet_tricks_t& arg){  bss_snippetron_t result(s);  result.autorot = result.autorot + arg; return result;  }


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


// how to merge
enum  BSS_ITEM_MERGING  {  BIM_MERGE_ONLY_ITEM=0x0000, BIM_MERGE_PRIOR_ITEM=0x1000, BIM_MERGE_PRIOR_SNIPS=0x2000,
                           BIM_MERGE_OFF_SNIPPET=0x1, BIM_MERGE_OFF_MARGIN=0x2, BIM_MERGE_OFF_PADDING=0x4, BIM_MERGE_OFF_FONT=0x8,
                           BIM_MERGE_INVPRIOR_SNIPPET=0x10, BIM_MERGE_INVPRIOR_MARGIN=0x20, BIM_MERGE_INVPRIOR_PADDING=0x40, BIM_MERGE_INVPRIOR_FONT=0x80,
                        };

struct  bss_item_prefix_t
{
  QString                 capture;
  enum  { 
    PRIOR_OFF                 =0,
    PRIOR_SIB                 =1,
    PRIOR_PUSHBUTTON          =2,
    PRIOR_PUSHBUTTON_CHECKED_UNCHECKED  =3,
    PRIOR_PUSHBUTTON_CHECKED_ONLY  =4,
    PRIOR_PUSHBUTTON_FLAT     =5,
  };
  int                     priority;
  SNIPPET_INSIDE_BRACES   merge_target;
  int                     merge_priority;
  bool                    applymods;
  int                     tauid;
};
inline bss_item_prefix_t  BSS_WIDGET(int tauid)
                  { return  bss_item_prefix_t { "QWidget", bss_item_prefix_t::PRIOR_OFF, _DS_COUNT, BIM_MERGE_ONLY_ITEM, false, tauid }; }
inline bss_item_prefix_t  BSS_FRAME(int tauid)
                  { return  bss_item_prefix_t { ".QFrame", bss_item_prefix_t::PRIOR_OFF, _DS_COUNT, BIM_MERGE_ONLY_ITEM, false, tauid }; }
inline bss_item_prefix_t  BSS_FRAME(int tauid, SNIPPET_INSIDE_BRACES merge_target, int merge_priority=BIM_MERGE_ONLY_ITEM)
                  { return  bss_item_prefix_t { ".QFrame", bss_item_prefix_t::PRIOR_SIB, merge_target, merge_priority, false, tauid }; }
inline bss_item_prefix_t  BSS_FRAMESELF(int six=1)
                  { return  bss_item_prefix_t { ".QFrame", bss_item_prefix_t::PRIOR_OFF, _DS_COUNT, BIM_MERGE_ONLY_ITEM, false, 0 + six }; }
inline bss_item_prefix_t  BSS_BUTTON(int tauid, bool apply_size_modifiers, int merge_priority=BIM_MERGE_ONLY_ITEM)
                  { return  bss_item_prefix_t { "QPushButton", bss_item_prefix_t::PRIOR_PUSHBUTTON, _DS_COUNT, merge_priority, apply_size_modifiers, tauid }; }
inline bss_item_prefix_t  BSS_BUTTON_CHECKED_UNCHECKED(int tauid, bool apply_size_modifiers, int merge_priority=BIM_MERGE_ONLY_ITEM)
                  { return  bss_item_prefix_t { "QPushButton", bss_item_prefix_t::PRIOR_PUSHBUTTON_CHECKED_UNCHECKED, _DS_COUNT, merge_priority, apply_size_modifiers, tauid }; }
inline bss_item_prefix_t  BSS_BUTTON_CHECKED_ONLY(int tauid, int merge_priority=BIM_MERGE_ONLY_ITEM)
                  { return  bss_item_prefix_t { "QPushButton", bss_item_prefix_t::PRIOR_PUSHBUTTON_CHECKED_ONLY, _DS_COUNT, merge_priority, false, tauid }; }
inline bss_item_prefix_t  BSS_BUTTON_FLAT(int tauid, bool apply_size_modifiers, int merge_priority=BIM_MERGE_ONLY_ITEM)
                  { return  bss_item_prefix_t { "QPushButton", bss_item_prefix_t::PRIOR_PUSHBUTTON_FLAT, _DS_COUNT, merge_priority, apply_size_modifiers, tauid }; }
inline bss_item_prefix_t  BSS_LABEL(int tauid)
                  { return  bss_item_prefix_t { "QLabel", bss_item_prefix_t::PRIOR_OFF, _DS_COUNT, BIM_MERGE_ONLY_ITEM, false, tauid }; }
inline bss_item_prefix_t  BSS_LABEL(int tauid, SNIPPET_INSIDE_BRACES merge_target, int merge_priority=BIM_MERGE_ONLY_ITEM)
                  { return  bss_item_prefix_t { "QLabel", bss_item_prefix_t::PRIOR_SIB, merge_target, merge_priority, false, tauid }; }
inline bss_item_prefix_t  BSS_CUSTOM(QString prefix, int tauid)
                  { return  bss_item_prefix_t { prefix, bss_item_prefix_t::PRIOR_OFF, _DS_COUNT, BIM_MERGE_ONLY_ITEM, false, tauid }; }
inline bss_item_prefix_t  BSS_CUSTOM(QString prefix, int tauid, SNIPPET_INSIDE_BRACES merge_target, int merge_priority=BIM_MERGE_ONLY_ITEM)
                  { return  bss_item_prefix_t { prefix, bss_item_prefix_t::PRIOR_SIB, merge_target, merge_priority, false, tauid }; }


struct  bss_item_snippetron_t
{
  bss_item_prefix_t       pref;
  bss_snippetron_t        spt;
};
typedef struct  bss_item_snippetron_t BSS_ITEM;
inline bss_item_snippetron_t  operator+(bss_item_prefix_t pref, const bss_snippetron_t& arg){ bss_item_snippetron_t result = { pref, arg }; return result; }
inline bss_item_snippetron_t  operator+(bss_item_prefix_t pref, const bss_snippet_font_t& arg){ bss_item_snippetron_t result; result.pref = pref; result.spt.font = arg; return result; }
inline bss_item_snippetron_t  operator+(bss_item_prefix_t pref, const bss_snippet_size_t& arg){ bss_item_snippetron_t result; result.pref = pref; result.spt.size = arg; return result; }
inline bss_item_snippetron_t  operator+(bss_item_prefix_t pref, const bss_snippet_explicit_t& arg){ bss_item_snippetron_t result; result.pref = pref; result.spt.snipexplicit = arg; return result; }
inline bss_item_snippetron_t  operator+(bss_item_prefix_t pref, const bss_snippet_margin_t& arg){ bss_item_snippetron_t result; result.pref = pref; result.spt.margin = arg; return result; }
inline bss_item_snippetron_t  operator+(bss_item_prefix_t pref, const bss_snippet_padding_t& arg){ bss_item_snippetron_t result; result.pref = pref; result.spt.padding = arg; return result; }
inline bss_item_snippetron_t  operator+(bss_item_prefix_t pref, const bss_snippet_border_t& arg){ bss_item_snippetron_t result; result.pref = pref; result.spt.border = arg; return result; }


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
  BSStyleConstructor(BSStyle* pstyle, const sizemods_t& mods_X, const sizemods_t& mods_L, const sizemods_t& mods_S, COLOREX_INDICIES=CLRI_DEFAULT_LIGHT);
  BSStyleConstructor(BSStyle* pstyle, const colorex_t& clrex, const sizemods_t& mods_X, const sizemods_t& mods_L, const sizemods_t& mods_S);
private:
  void    _init_pimpl(BSStyle* pstyle, const colorex_t& clrex, const sizemods_t& mods_X, const sizemods_t& mods_L, const sizemods_t& mods_S);
public:
  void    setButtonsColoredDisabled(bool disableCB);
  bool    buttonsColoredDisabled() const;
  void    setButtonsContrastDisabled(bool disableCB);
  bool    buttonsContrastDisabled() const;
public:
  void    setShadowDirectionGeneral(BSStyle::SHADOW_DIRECTION dir);
  void    setShadowDirectionCurrent(BSStyle::SHADOW_DIRECTION dir);
public:
  QList<QString>          keys() const;
  QString                 keyCurrent() const;
  const BSStyle::ass_t*   current() const;
public:  /// All styles snippet setup
  struct SNIP_t
  {
    SNIP_t&     operator=(const QString&);
    SNIP_t&     operator=(const bss_snippetron_t&);
    
    SNIP_t&     operator=(const bss_snippet_font_t&);
    SNIP_t&     operator=(const bss_snippet_explicit_t&);
    SNIP_t&     operator=(const bss_snippet_margin_t&);
    SNIP_t&     operator=(const bss_snippet_padding_t&);
    SNIP_t&     operator=(const bss_snippet_border_t&);
    SNIP_t&     operator=(const SNIP_t&);
    
    SNIP_t&     operator+=(const bss_snippet_font_t&);
    SNIP_t&     operator+=(const bss_snippet_explicit_t&);
    SNIP_t&     operator+=(const bss_snippet_margin_t&);
    SNIP_t&     operator+=(const bss_snippet_padding_t&);
    SNIP_t&     operator+=(const bss_snippet_border_t&);
    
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
  BSStyleConstructor&   addstyle(const QString& name, const sscolorset_t&, int BSRF_flags);  
  BSStyleConstructor&   operator[](const QString& name);
  BSStyleConstructor&   at(const QString& name);
public:
  void      toCurrentStyle(const QString&);
  friend BSStyleConstructor& operator << (BSStyleConstructor& , const QString&);  
  void      toEachStyle(const QString&);
  friend void operator *= (BSStyleConstructor&, const QString&);
public:
  void      toCurrentStyle(const bss_item_snippetron_t&);
  friend BSStyleConstructor& operator << (BSStyleConstructor& , const bss_item_snippetron_t&);
  void      toEachStyle(const bss_item_snippetron_t&);
  friend BSStyleConstructor& operator *= (BSStyleConstructor& , const bss_item_snippetron_t&);
};

#endif // BSQSTYLEGEN_H
