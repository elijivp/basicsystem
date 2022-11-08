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
  ANY_FRAME, 
  ANY_LABEL, 
  ANY_TEXTEDIT, 
  ANY_PUSHBUTTON, 
  ANY_PUSHBUTTON_CHECKED, 
  ANY_PUSHBUTTON_PRESSING, 
  ANY_PUSHBUTTON_FLAT, 
  ANY_COMBOBOX, 
  ANY_SPINBOX, 
  ANY_LINEEDIT, 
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
  
  _DS_COUNT
};

typedef ssrgb_t (*fnrgb_fn)(const sscolorset_t&);

struct bss_snippet_t
{
  enum  { MAX_FUNCS = 8 };
  QString       code;
  unsigned int  funcscount;
  fnrgb_fn      funcs[MAX_FUNCS];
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

struct bss_patchframe_t
{
  int         declared_border;
  int         fb[4];  // l,t,r,b
  bss_patchframe_t(int lwdecl, int lwpix): 
    declared_border(lwdecl){  fb[0] = fb[1] = fb[2] = fb[3] = lwpix; }
  bss_patchframe_t(int lwdecl, int lwpix_l, int lwpix_t, int lwpix_r, int lwpix_b): 
    declared_border(lwdecl){  fb[0] = lwpix_l; fb[1] = lwpix_t; fb[2] = lwpix_r; fb[3] = lwpix_b; }
};

struct bss_patchgroupbox_t
{
  ssrgb_t     title;
  QString     titlesnip;
  int         fb[4];  // l,t,r,b
  bss_patchgroupbox_t(ssrgb_t titlecolor, QString titlesnippet, int lwpix): 
    title(titlecolor), titlesnip(titlesnippet){ fb[0] = fb[1] = fb[2] = fb[3] = lwpix; }
  bss_patchgroupbox_t(ssrgb_t titlecolor, QString titlesnippet, int lwpix_l, int lwpix_t, int lwpix_r, int lwpix_b): 
    title(titlecolor), titlesnip(titlesnippet){ fb[0] = lwpix_l; fb[1] = lwpix_t; fb[2] = lwpix_r; fb[3] = lwpix_b; }
};

struct bss_patchdialog_t
{
  bool        basiconly;
  int         fb[4];  // l,t,r,b
  bss_patchdialog_t(bool basic, int lwpix): basiconly(basic){ fb[0] = fb[1] = fb[2] = fb[3] = lwpix; }
  bss_patchdialog_t(bool basic, int lwpix_l, int lwpix_t, int lwpix_r, int lwpix_b): basiconly(basic)
  { fb[0] = lwpix_l; fb[1] = lwpix_t; fb[2] = lwpix_r; fb[3] = lwpix_b; }
};

//enum  DELIM_TYPE  
//{ 
//  DELIM_HORZ_1, DELIM_HORZ_2, DELIM_HORZ_3,  
//  DELIM_VERT_1, DELIM_VERT_2, DELIM_VERT_3 
//};

//struct bss_patchdelim_t
//{
//  enum  TYPE  { TYPE_1, TYPE_2, TYPE_3 };
//  TYPE        t;
//  int         fb[4];  // l,t,r,b
//  bss_patchdelim_t(TYPE type, bool horz, int lw1, int lw1sym): t(type) { fb[0] = fb[1] = fb[2] = fb[3] = lwpix; }
//  bss_patchdialog_t(bool basic, int lwpix_l, int lwpix_t, int lwpix_r, int lwpix_b): basiconly(basic)
//  { fb[0] = lwpix_l; fb[1] = lwpix_t; fb[2] = lwpix_r; fb[3] = lwpix_b; }
//};

struct bss_delim_horz_t
{
  int         fb[4];  // l,t,r,b
  bss_delim_horz_t(int lwpix, bool istop=true){ fb[istop? 1 : 3] = lwpix; fb[istop? 3 : 1] = fb[0] = fb[2] = 0; }
  bss_delim_horz_t(int lwpix_l, int lwpix_t, int lwpix_r, int lwpix_b){ fb[0] = lwpix_l; fb[1] = lwpix_t; fb[2] = lwpix_r; fb[3] = lwpix_b; }
};
struct bss_delim_vert_t
{
  int         fb[4];  // l,t,r,b
  bss_delim_vert_t(int lwpix, bool isleft=true){ fb[isleft? 0 : 2] = lwpix; fb[isleft? 2 : 0] = fb[1] = fb[3] = 0; }
  bss_delim_vert_t(int lwpix_l, int lwpix_t, int lwpix_r, int lwpix_b){ fb[0] = lwpix_l; fb[1] = lwpix_t; fb[2] = lwpix_r; fb[3] = lwpix_b; }
};


enum 
{
  BSRF_NO_SNIPS           =0x01,
  BSRF_NO_PATCHES         =0x02,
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
    SNIP_t&     operator=(const bss_snippet_t&);
    SNIP_t&     operator=(const SNIP_t&);
    void        clear();
    SNIP_t(BSStyleConstructor* _self, SNIPPET_INSIDE_BRACES _his): self(_self), his(_his){}
    private:    BSStyleConstructor*     self;   SNIPPET_INSIDE_BRACES   his;
  };
  struct PATCH_t
  {
    PATCH_t&    operator=(const QString&);
    PATCH_t&    operator=(const bss_snippet_t&);
    PATCH_t&    operator=(const PATCH_t&);
    PATCH_t(BSStyleConstructor* _self, QString _sp): self(_self), base(_sp){}
    private:    BSStyleConstructor*     self;   QString                 base;
  };
  struct DELIM_t
  {
    DELIM_t&    operator=(const QString&);
    DELIM_t&    operator=(const bss_snippet_t&);
    DELIM_t&    operator=(const DELIM_t&);
//    void        clear();
    DELIM_t(BSStyleConstructor* _self, int _type, QString _ctt): self(_self), type(_type), base(_ctt){}
    private:    BSStyleConstructor*     self;   int type;   QString base;
  };
  
  struct SP_holder_t
  {
    SNIP_t      operator[](SNIPPET_INSIDE_BRACES sib);
    PATCH_t     operator[](const bss_patchframe_t&);
    PATCH_t     operator[](const bss_patchgroupbox_t&);
    PATCH_t     operator[](const bss_patchdialog_t&);
    DELIM_t     operator[](const bss_delim_horz_t& det);
    DELIM_t     operator[](const bss_delim_vert_t& det);
    private:    BSStyleConstructor*     self;   friend class BSStyleConstructor;
  } SNIP;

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
};

#endif // BSQSTYLEGEN_H
