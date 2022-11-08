#ifndef BSQSTYLE_H
#define BSQSTYLE_H

#include <QString>

typedef unsigned int ssrgb_t;
typedef ssrgb_t (*move_fn)(const ssrgb_t& s, unsigned char v);
ssrgb_t move_plus(const ssrgb_t& s, unsigned char v);
ssrgb_t move_minus(const ssrgb_t& s, unsigned char v);
ssrgb_t move_none(const ssrgb_t& s, unsigned char);
ssrgb_t rgb_highest_to_all(const ssrgb_t& s);
ssrgb_t rgb_lowest_to_all(const ssrgb_t& s);
ssrgb_t rgb_dyndiap_to_highest(const ssrgb_t& s, float coeff01);
ssrgb_t rgb_dyndiap_to_lowest(const ssrgb_t& s, float coeff01);
ssrgb_t rgb_limit_up(const ssrgb_t& s, const ssrgb_t& limit);
ssrgb_t rgb_limit_down(const ssrgb_t& s, const ssrgb_t& limit);
ssrgb_t rgb_add(const ssrgb_t& s, ssrgb_t value);
ssrgb_t rgb_add(const ssrgb_t& s, ssrgb_t value, ssrgb_t lim);
ssrgb_t rgb_sub(const ssrgb_t& s, ssrgb_t value);
ssrgb_t rgb_sub(const ssrgb_t& s, ssrgb_t value, ssrgb_t lim);

struct  sscolorset_t
{
  ssrgb_t               ag; /// antiground, unusable color
  ssrgb_t               bg; /// background
  ssrgb_t               fg; /// foreground
  ssrgb_t               fg_shadow;
  
  ssrgb_t               lbl_full;
  ssrgb_t               lbl_title;
  ssrgb_t               lbl_capture;
  ssrgb_t               lbl_subtitle;
  ssrgb_t               lbl_medtitle;
  ssrgb_t               lbl_disabled;
  
  ssrgb_t               btn_contrast_less;
  ssrgb_t               btn_contrast;
  ssrgb_t               btn_contrast_great;
  
  ssrgb_t               el_def_border;
  ssrgb_t               el_def_input_background;
};

ssrgb_t mvag(const sscolorset_t& sc, const ssrgb_t& s, unsigned char v);
ssrgb_t mvfg(const sscolorset_t& sc, const ssrgb_t& s, unsigned char v);


#define SSVVV(v)      ((v)<<16)|((v)<<8)|(v)
#define SSRGB(r,g,b)  ((r&0xFF)<<16)|((g&0xFF)<<8)|(b&0xFF)
#define SSROTATE(v)   ((v&0xFF)<<16)|(v&0x00FF00)|((v>>16)&0xFF)

#define SSFMT 6,16,QChar('0')

///////////

struct  sizemods_t
{
  struct  sm_t
  {
    enum  { HORZ, VERT, _HV_COUNT };
    int limits[_HV_COUNT][2];
    int fontpts;
  };
  
  static sm_t   horz(int min, int max, int fontpts=0)
  {   sm_t result;
      result.limits[sm_t::HORZ][0] = min; result.limits[sm_t::HORZ][1] = max;
      result.limits[sm_t::VERT][0] = result.limits[sm_t::VERT][1] = 0;
      result.fontpts = fontpts;
      return result; }
  static sm_t   vert(int min, int max, int fontpts=0)
  {   sm_t result;
      result.limits[sm_t::HORZ][0] = result.limits[sm_t::HORZ][1] = 0;
      result.limits[sm_t::VERT][0] = min; result.limits[sm_t::VERT][1] = max;
      result.fontpts = fontpts;
      return result; }
  static sm_t   horzvert(int hmin, int hmax, int vmin, int vmax, int fontpts=0)
  {   sm_t result;
      result.limits[sm_t::HORZ][0] = hmin; result.limits[sm_t::HORZ][1] = hmax;
      result.limits[sm_t::VERT][0] = vmin; result.limits[sm_t::VERT][1] = vmax;
      result.fontpts = fontpts;
      return result; }
  
  
  enum  { _LS_COUNT=6 };
  sm_t   mods[_LS_COUNT];
  unsigned int mods_count;
  sizemods_t(): mods_count(0){}
  sizemods_t(const sm_t& V1): mods_count(0){  mods[mods_count++] = V1; }
  sizemods_t(const sm_t& V1, const sm_t& V2): mods_count(0) { mods[mods_count++] = V1; mods[mods_count++] = V2; }
  sizemods_t(const sm_t& V1, const sm_t& V2, const sm_t& V3): mods_count(0)
  { mods[mods_count++] = V1; mods[mods_count++] = V2; mods[mods_count++] = V3; }
  sizemods_t(const sm_t& V1, const sm_t& V2, const sm_t& V3, const sm_t& V4): mods_count(0)
  { mods[mods_count++] = V1; mods[mods_count++] = V2; mods[mods_count++] = V3; mods[mods_count++] = V4; }
  sizemods_t(const sm_t& V1, const sm_t& V2, const sm_t& V3, const sm_t& V4, const sm_t& V5): mods_count(0)
  { mods[mods_count++] = V1; mods[mods_count++] = V2; mods[mods_count++] = V3; mods[mods_count++] = V4; mods[mods_count++] = V5; }
  sizemods_t(const sm_t& V1, const sm_t& V2, const sm_t& V3, const sm_t& V4, const sm_t& V5, const sm_t& V6): mods_count(0)
  { mods[mods_count++] = V1; mods[mods_count++] = V2; mods[mods_count++] = V3; mods[mods_count++] = V4; mods[mods_count++] = V5; mods[mods_count++] = V6; }
};

///////////

class BSStyle                         /// use BSStyleConstructor for construct new style
{                                     /// use   setStyleSheet(<obj_of_BSStyle>["name_of_style"].stylesheet); after
  class BSStylePrivate* pImpl;
  friend class BSStyleConstructor;
public:
  struct  ass_t
  {
    sscolorset_t        colorset;
    QString             stylesheet;
  };
  typedef ass_t areastylesheet_t;
public:
  BSStyle();
  ~BSStyle();
  const ass_t&    operator[](const char* name) const;
  const sizemods_t&   mods_X() const;     // size mods for buttons: TMOD_S_... (ICO, ABBR, SHORT, WORD..)
  const sizemods_t&   mods_L() const;     // special large mods: TMOD_SPECSIZE_L1..4
  const sizemods_t&   mods_S() const;     // special small mods: TMOD_SPECSIZE_S1..4
public:
  int                 label_PG_padding() const;
};


enum
{
_TTL_RESERVED=0,
TT_SELF1, TT_SELF2, TT_SELF3, TT_SELF4, TT_SELF5, TT_SELF6, TT_SELF7, TT_SELF8, TT_SELF9,
///         LABELS - CAPTIONS
TTL_FULL,       TTL_FULL_PG,
TTL_TITLE,      TTL_TITLE_PG,
TTL_CAPTURE,    TTL_CAPTURE_PG,
TTL_MEDTITLE,   TTL_MEDTITLE_PG,
TTL_SUBTITLE,   TTL_SUBTITLE_PG,

///         LABELS - VALUES  
TTL_BORDERED, 
TTL_BORDERED_INVISIBLE, 
TTL_BORDERED_GREEN, 
TTL_BORDERED_RED,
TTL_BORDERED_ORANGE,
TTL_BORDERED_BLUE,
TTL_BORDERED_YELLOW,

TTL_CRITICAL,
TTL_MEGAMARKUP,
  
///         DELIMITERS
_TTD_BEGIN,
_TTD_COUNT=3,
TTD_HORZ=_TTD_BEGIN,     
TTD_VERT=TTD_HORZ + _TTD_COUNT, 
_TTD_END=TTD_VERT + _TTD_COUNT,
 
///         BUTTONS
TTB_RED,            TTB_CHECKED_RED,          TTB_RED_FRIEND,     // _EXPLICIT_RED ...
TTB_GREEN,          TTB_CHECKED_GREEN,        TTB_GREEN_FRIEND,
TTB_YELLOW,         TTB_CHECKED_YELLOW,       TTB_YELLOW_FRIEND,
TTB_YELLOWDARK,     TTB_CHECKED_YELLOWDARK,
TTB_GREENDARK,      TTB_CHECKED_GREENDARK,
TTB_ORANGE,         TTB_CHECKED_ORANGE,
TTB_BROWN,          TTB_CHECKED_BROWN,

TTB_CONTRAST_LESS,  TTB_CHECKED_CONTRAST_LESS,
TTB_CONTRAST,       TTB_CHECKED_CONTRAST,
TTB_CONTRAST_GREAT, TTB_CHECKED_CONTRAST_GREAT,

_TT_COUNT,
  
  
TMOD_S_ICO          =0x00010000,
TMOD_S_ABBR         =0x00020000,
TMOD_S_SHORT        =0x00030000, 
TMOD_S_WORD_1       =0x00040000, 
TMOD_S_WORD_15      =0x00050000, 
TMOD_S_WORD_2       =0x00060000, 
  
TMOD_SPECSIZE_L1   =0x00070000,
TMOD_SPECSIZE_L2   =0x00080000,
TMOD_SPECSIZE_L3   =0x00090000, 
TMOD_SPECSIZE_L4   =0x000A0000, 
TMOD_SPECSIZE_S1   =0x000B0000,
TMOD_SPECSIZE_S2   =0x000C0000,
TMOD_SPECSIZE_S3   =0x000D0000, 
TMOD_SPECSIZE_S4   =0x000E0000, 
};


#endif // BSQSTYLE_H
