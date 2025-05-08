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
  ssrgb_t               lbl_bordered;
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


struct sshvlimits_t
{
  enum  { HORZ_MIN, HORZ_MAX, VERT_MIN, VERT_MAX, _HV_COUNT };
  int limits[_HV_COUNT];
  static sshvlimits_t   horz(int min, int max=-1)
  {   sshvlimits_t result;
      result.limits[sshvlimits_t::HORZ_MIN] = min; result.limits[sshvlimits_t::HORZ_MAX] = max;
      result.limits[sshvlimits_t::VERT_MIN] = result.limits[sshvlimits_t::VERT_MAX] = -1;
      return result; }
  static sshvlimits_t   vert(int min, int max=-1)
  {   sshvlimits_t result;
      result.limits[sshvlimits_t::HORZ_MIN] = result.limits[sshvlimits_t::HORZ_MAX] = -1;
      result.limits[sshvlimits_t::VERT_MIN] = min; result.limits[sshvlimits_t::VERT_MAX] = max;
      return result; }
  static sshvlimits_t   horzvert(int hmin, int hmax, int vmin, int vmax)
  {   sshvlimits_t result;
      result.limits[sshvlimits_t::HORZ_MIN] = hmin; result.limits[sshvlimits_t::HORZ_MAX] = hmax;
      result.limits[sshvlimits_t::VERT_MIN] = vmin; result.limits[sshvlimits_t::VERT_MAX] = vmax;
      return result; }
  static sshvlimits_t   empty()
  {   sshvlimits_t result = { {-1,-1, -1,-1} };
      return result;  }
};



struct  sizemods_t
{
  struct  svpair_t
  {
    sshvlimits_t  s;
    int           f;
  };
  
  enum  { _LS_COUNT=6 };
  sshvlimits_t    sizelims[_LS_COUNT];    // size limits
  int             fonts[_LS_COUNT];    // font size
  unsigned int  count;
  sizemods_t(): count(0){}
  sizemods_t(const svpair_t& V1): count(1)
      { sizelims[0] = V1.s; fonts[0] = V1.f; }
  sizemods_t(const svpair_t& V1, const svpair_t& V2): count(2)
      { sizelims[0] = V1.s; fonts[0] = V1.f;
        sizelims[1] = V2.s; fonts[1] = V2.f;
      }
  sizemods_t(const svpair_t& V1, const svpair_t& V2, const svpair_t& V3): count(3)
      { sizelims[0] = V1.s; fonts[0] = V1.f;
        sizelims[1] = V2.s; fonts[1] = V2.f;
        sizelims[2] = V3.s; fonts[2] = V3.f;
      }
  sizemods_t(const svpair_t& V1, const svpair_t& V2, const svpair_t& V3, const svpair_t& V4): count(4)
      { sizelims[0] = V1.s; fonts[0] = V1.f;
        sizelims[1] = V2.s; fonts[1] = V2.f;
        sizelims[2] = V3.s; fonts[2] = V3.f;
        sizelims[3] = V4.s; fonts[3] = V4.f;
      }
  sizemods_t(const svpair_t& V1, const svpair_t& V2, const svpair_t& V3, const svpair_t& V4, const svpair_t& V5): count(5)
      { sizelims[0] = V1.s; fonts[0] = V1.f;
        sizelims[1] = V2.s; fonts[1] = V2.f;
        sizelims[2] = V3.s; fonts[2] = V3.f;
        sizelims[3] = V4.s; fonts[3] = V4.f;
        sizelims[4] = V5.s; fonts[4] = V5.f;
      }
  sizemods_t(const svpair_t& V1, const svpair_t& V2, const svpair_t& V3, const svpair_t& V4, const svpair_t& V5, const svpair_t& V6): count(6)
      { sizelims[0] = V1.s; fonts[0] = V1.f;
        sizelims[1] = V2.s; fonts[1] = V2.f;
        sizelims[2] = V3.s; fonts[2] = V3.f;
        sizelims[3] = V4.s; fonts[3] = V4.f;
        sizelims[4] = V5.s; fonts[4] = V5.f;
        sizelims[5] = V6.s; fonts[5] = V6.f;
      }
  
  static svpair_t   horz(int min, int max, int fontsize=0){ return svpair_t{sshvlimits_t::horz(min, max), fontsize}; }
  static svpair_t   vert(int min, int max, int fontsize=0){ return svpair_t{sshvlimits_t::vert(min, max), fontsize}; }
  static svpair_t   horzvert(int hmin, int hmax, int vmin, int vmax, int fontsize=0){ return svpair_t{sshvlimits_t::horzvert(hmin, hmax, vmin, vmax), fontsize}; }
};

///////////

class BSStyle                         /// use BSStyleConstructor for construct new style
{                                     /// use   setStyleSheet(<obj_of_BSStyle>["name_of_style"].stylesheet); after
  class BSStylePrivate* pImpl;
  friend class BSStyleConstructor;
public:
  enum  SHADOW_DIRECTION  { 
                            SHD_OFF,
                            SHD_LEFT, SHD_TOP, SHD_RIGHT, SHD_BOTTOM,
                            SHD_LEFTTOP, SHD_RIGHTTOP, SHD_LEFTBOTTOM, SHD_RIGHTBOTTOM
                          };
  enum  BRIGHTNESS        {   BR_DARK, BR_MESH, BR_LIGHT };
public:
  struct  ass_t
  {
    sscolorset_t        colorset;
    QString             stylesheet;
    SHADOW_DIRECTION    dirshadow;
    BRIGHTNESS          bgbrightness;          
  };
  typedef ass_t areastylesheet_t;
public:
  BSStyle();
  ~BSStyle();
  const ass_t&    operator[](const char* name) const;
  const sizemods_t&   mods_X() const;     // size sizelims for buttons: TMOD_S_... (ICO, ABBR, SHORT, WORD..)
  const sizemods_t&   mods_L() const;     // special large sizelims: TMOD_SPECSIZE_L1..4
  const sizemods_t&   mods_S() const;     // special small sizelims: TMOD_SPECSIZE_S1..4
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
TTL_BORDERED_GREY,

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
TTB_REDDARK,        TTB_CHECKED_REDDARK,
TTB_GREENDARK,      TTB_CHECKED_GREENDARK,
TTB_ORANGE,         TTB_CHECKED_ORANGE,
TTB_BROWN,          TTB_CHECKED_BROWN,
TTB_BLUE,           TTB_CHECKED_BLUE,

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
