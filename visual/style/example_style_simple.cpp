#include <QString>
#include "visual/style/bsqstyle.h"
#include "example_tags.h"

void  style_simple(unsigned int background, BSStyle* result)
{
  sscolorset_t ss;
  ss.ag = SSVVV(0x00);
  ss.bg = background;
  ss.fg = SSVVV(0xEE);
  ss.fg_shadow = SSVVV(0x66);
  const move_fn mvag = move_minus;
  const move_fn mvfg = move_plus;
  
  ss.lbl_full = SSVVV(0xFF);
  ss.lbl_title = mvag(ss.lbl_full, 0x1F);
  ss.lbl_capture = mvag(ss.lbl_full, 0x3F);
  ss.lbl_subtitle = mvag(ss.lbl_full, 0x80);
  ss.lbl_medtitle = mvag(ss.lbl_full, 0x40);
  ss.lbl_hidden = mvag(ss.lbl_full, 0x99);
  
  ss.btn_contrast = mvfg(ss.bg, 0x24);
  ss.btn_contrast_less = mvfg(ss.bg, 0x12);
  ss.btn_contrast_great = mvfg(ss.bg, 0x48);
  
  ss.el_input_background = SSVVV(0x55);  // 0x66
  ss.el_border = SSVVV(0x55);
 
  BSStyleConstructor  stylesreg(result, 
                                sizemods_t( 
                                            sizemods_t::horz(22, 22), 
                                            sizemods_t::horz(44, 44), //sizemods_t::horz(35, 35), 
                                            sizemods_t::horz(60, 60), 
                                            sizemods_t::horz(84, 84), 
                                            sizemods_t::horz(160, 160),
                                            sizemods_t::horz(160, 160)
                                          ), 
                                sizemods_t(sizemods_t::horzvert(92, 92, 32, 32), 
                                                      sizemods_t::horzvert(86, 86, 44, 44, 16), 
                                                      sizemods_t::horzvert(140, 140, 48, 48)
                                                      ), sizemods_t());
  {
      ssrgb_t color_btnback = mvfg(ss.bg, 0x24);
//    ssrgb_t color_btnback = 0xD9D9D9; //silver
    ssrgb_t color_btnback_checked = mvfg(color_btnback, 0x5);
    ssrgb_t color_btnbord_checked = 0xFF7887;
    stylesreg << SIP_ANY_PUSHBUTTON 
              << BSS_SNIPPET( QString(  "background-color:  qradialgradient(cx:0, cy:0, radius: 1.0, fx:0.5, fy:0.5, stop:0 #%1, stop:1 #%2); ").arg(color_btnback, SSFMT).arg(mvag(color_btnback, 0x14), SSFMT) + 
                              QString(  "border-left: 2px solid; border-top: 2px solid; border-right: 2px solid; border-bottom: 2px solid; border-radius: 2px; "
                                        "border-color: #%1; "
                              )
                              ,[](const sscolorset_t& cs) { return ::mvfg(cs, cs.bg, 0x30); }
    );
//                .arg(color_btnbord_clickable, SSFMT);
    stylesreg << SIP_ANY_PUSHBUTTON_CHECKED <<
            QString(  "background-color:  qradialgradient(cx:0.1, cy:0.1, radius: 1.0, fx:0.7, fy:0.7, stop:0 #%1, stop:1 #%2); ").arg(color_btnback_checked, SSFMT).arg(mvag(color_btnback_checked, 0x14), SSFMT) + 
            QString(  "border-left: 2px solid; border-top: 2px solid; border-right: 2px solid; border-bottom: 2px solid; border-radius: 2px; "
                      "border-color: #%1; "
                      ).arg(color_btnbord_checked, SSFMT);
    
    stylesreg << SIP_LABEL_BORDERED << QString("border: 1px solid #%1; border-radius: 2px; ").arg(ss.el_border, SSFMT);
  }
  
  {
    stylesreg << bss_frame_t(1, 2) << bss_frame_t(2, 2) << 
                BSS_SNIPPET( QString(
                   "border-left-color:   qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #%1, stop:0.49 #%1, stop:0.51 #%2, stop:1 #%2); "
                   "border-top-color:    qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #%1, stop:0.49 #%1, stop:0.51 #%2, stop:1 #%2); "
                   "border-right-color:  qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #%1, stop:0.49 #%1, stop:0.51 #%2, stop:1 #%2); "
                   "border-bottom-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #%1, stop:0.49 #%1, stop:0.51 #%2, stop:1 #%2); "
                              )
                               ,[](const sscolorset_t& cs) { return ::mvag(cs, cs.bg, 0x16); }
                               ,[](const sscolorset_t& cs) { return ::mvfg(cs, cs.bg, 0x13); }
                  );
    
    stylesreg << bss_frame_t(3, 3) << bss_frame_t(4, 3) << bss_frame_t(5, 5)
               << BSS_SNIPPET( QString(
                   "border-left-color:   qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #%1, stop:0.25 #%2, stop:0.55 #%2, stop:1 #%3); "
                   "border-top-color:    qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #%1, stop:0.25 #%2, stop:0.55 #%2, stop:1 #%3); "
                   "border-right-color:  qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #%1, stop:0.25 #%2, stop:0.55 #%2, stop:1 #%3); "
                   "border-bottom-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #%1, stop:0.25 #%2, stop:0.55 #%2, stop:1 #%3); "
                                  )
                                ,[](const sscolorset_t& cs) { return ::mvag(cs, cs.bg, 0x1E); }
                                ,[](const sscolorset_t& cs) { return ::mvag(cs, cs.bg, 0x2); }
                                ,[](const sscolorset_t& cs) { return ::mvfg(cs, cs.bg, 0x1B); }
    );
    
    QString groupboxborder2 = QString(
                "border-left-color:   qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #%1, stop:0.49 #%1, stop:0.51 #%2, stop:1 #%2); "
                "border-top-color:    qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #%1, stop:0.49 #%1, stop:0.51 #%2, stop:1 #%2); "
                "border-right-color:  qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #%1, stop:0.49 #%1, stop:0.51 #%2, stop:1 #%2); "
                     ).arg(mvag(ss.bg, 0x16), SSFMT).arg(mvfg(ss.bg, 0x13), SSFMT);
    stylesreg << bss_groupbox_t(ss.lbl_capture,  QString("subcontrol-origin: margin;  subcontrol-position: top left; "
                                                                "background-color: #%1; "
                                                                "margin: 0px 8px 0px 16px; padding: 0px 12px 0px 12px; "
                                                                "border: 2px solid; border-bottom: none; ").arg(mvag(ss.bg, 0x8), SSFMT) 
                                                        + groupboxborder2,  2)
              << BSS_SNIPPET( QString("margin-top: 19px; "
                                        "border-left-color:   qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #%1, stop:0.49 #%1, stop:0.51 #%2, stop:1 #%2); "
                                        "border-top-color:    qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #%1, stop:0.49 #%1, stop:0.51 #%2, stop:1 #%2); "
                                        "border-right-color:  qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #%1, stop:0.49 #%1, stop:0.51 #%2, stop:1 #%2); "
                                        "border-bottom-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #%1, stop:0.49 #%1, stop:0.51 #%2, stop:1 #%2); "
                               )
                                ,[](const sscolorset_t& cs) { return ::mvag(cs, cs.bg, 0x16); }
                                ,[](const sscolorset_t& cs) { return ::mvfg(cs, cs.bg, 0x13); }
                   );
  }
  
  {               /// Monitor titleline title
    sscolorset_t ssloc = ss;
    ssloc.bg = mvag(ss.bg, 0x6);
    ssloc.fg = mvag(ss.fg, 0x30);
    stylesreg.construct("monitor_titleline", ssloc, BSRF_NOBUTTONS);
    stylesreg["monitor_titleline"] << QString(
      ".QFrame[lineWidth='4']{ margin: 2px 0px 0px 0px; padding-bottom: 2px; padding-left: 10px; padding-right: 10px; min-height: 22; max-height: 22; "     /// Monitor titleline ///*border: 3px solid; */
          "border-left: 1px solid; border-left-color: #%1; "
          "border-top: 1px solid; border-top-color: #%1; "
          "border-right: 3px solid; border-right-color: qlineargradient(x1:1, y1:1, x2:0, y2:1, stop:0 #%1, stop: 0.5 #%2, stop:1 #%3); "
          "border-bottom: 3px solid; border-bottom-color: qlineargradient(x1:0, y1:1, x2:0, y2:0, stop:0 #%1, stop: 0.5 #%2, stop:1 #%3); "
        " }"
      ).arg(mvag(ss.bg, 0x10),SSFMT).arg(mvag(ss.bg, 0x16),SSFMT).arg(mvag(ss.bg, 0x1F),SSFMT);
  }
  
  {               /// statusline
    sscolorset_t ssloc = ss;
    ssloc.bg = mvag(ss.bg, 0x8);
    stylesreg.construct("statusline", ssloc, BSRF_NOBUTTONS);
    stylesreg["statusline"] << QString(".QFrame[lineWidth='3'] { min-height: 36; border: none; background-color: #%2; }").arg(ss.bg,SSFMT);
  }
  
  {               /// Monitor CMDS selector
    sscolorset_t ssloc = ss;
    ssloc.bg = mvag(ss.bg, 0x04);
    ssrgb_t bg_cmdsborder = mvag(ssloc.bg, 0x04);
    stylesreg.construct("monitor_cmds_selector", ssloc, BSRF_NOBUTTONS);
    stylesreg["monitor_cmds_selector"] << QString(
                                        ".QWidget { border: 1px solid #%1; }"
                                        "QLabel { min-height: 32; border: none; }"  /// cmds top caption
                                        "QPushButton { min-height: 24; border: none; }"
                                          ).arg(bg_cmdsborder,SSFMT);
    stylesreg["monitor_cmds_selector"] << QString(".QPushButton[T='%1'] { min-height: 24; min-width: 200; border: none; }")
                                        .arg(TT_BUTTON_SWCMDS_COMMAND);
    stylesreg["monitor_cmds_selector"] << QString(".QPushButton[T='%1'] { border: 1px dashed #707070; min-width: 24; }")
                                        .arg(TT_BUTTON_SWCMDS_GOBACK);
  }
  {               /// 
    sscolorset_t  ssloc = ss;
    ssloc.bg = mvag(ss.bg, 0x1D);
    stylesreg.construct("bottombar", ssloc, 0);
    stylesreg["bottombar"] << 
//        QString(".QFrame[T='%1'] { border-top: 8px solid; border-left: none; border-right: none; border-bottom: none; border-radius: 0px; "
//                "border-top-color:     qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #%2, stop:0.25 #%3, stop:0.75 #%3, stop:1 #%4); "
//                "}"
//                ).arg(TTF_BOTTOMBAR).arg(mvfg(ssloc.bg, 0x30),SSFMT).arg(mvfg(ssloc.bg, 0xA),SSFMT).arg(mvag(ssloc.bg, 0x12),SSFMT);
          QString(".QFrame[T='%1'] { border-top: 1px solid #%2; border-left: none; border-right: none; border-bottom: none; border-radius: 0px; "
                  "padding-top: 3px; "
                  "}"
                  ).arg(TTF_BOTTOMBAR).arg(mvfg(ssloc.bg, 0x30),SSFMT);
    stylesreg["bottombar"] << QString(
         ".QFrame[T='%1']{ background-color: #%2; border: 2px solid #%3; border-radius: 5px; margin-left: 12px; margin-right: 12px; padding-left: 0px; padding-right: 0px; }"
        ).arg(TTF_BOTTOMBAR_BTNSAREA).arg(mvfg(ssloc.bg, 0xA),SSFMT).arg(mvfg(ssloc.bg, 0xC),SSFMT);
  }
  {               /// 
    sscolorset_t  ssloc = ss;
    stylesreg.construct("otu", ssloc, 0);
    stylesreg["otu"] << QString(
         ".QFrame[T='%1'] { border-left: none; border-right: none; border-bottom: none; border-radius: 0px; "
            "min-height: 64px;"
            "border-top-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #%2, stop: 0.5 #%3, stop:1 #%4); "
                                 "}"
       ).arg(TTF_STOKEBAR).arg(mvfg(ssloc.bg, 0x5),SSFMT).arg(mvfg(ssloc.bg, 0x7),SSFMT).arg(mvfg(ssloc.bg, 0xA),SSFMT);
    stylesreg["otu"] << QString(    // WAAAY
         ".QFrame[T='%1'] { border-left: 8px solid; border-right: 8px solid; border-top: 8px solid; border-bottom: none; border-radius: 0px; margin-bottom: 0px; "
             "border-left-color:    qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #%2, stop:0.25 #%3, stop:0.75 #%3, stop:1 #%4); "
             "border-right-color:   qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #%2, stop:0.25 #%3, stop:0.75 #%3, stop:1 #%4); "
             "border-top-color:     qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #%2, stop:0.25 #%3, stop:0.75 #%3, stop:1 #%4); "
                                 "}"
       ).arg(TT_SELF).arg(mvag(ss.bg, 0x16),SSFMT).arg(mvag(ss.bg, 0x4),SSFMT).arg(mvfg(ss.bg, 0x13),SSFMT);
    
//    ssrgb_t transferredbg = mvag(ss.bg, 0x1D);
//    stylesreg["otu"] << QString(    // WAAAY
////         ".QFrame[T='%1'] { border-left: 8px solid; border-right: 8px solid; border-top: 8px solid; border-bottom: none; border-radius: 0px; margin-bottom: 0px; "
//        ".QFrame[T='%1'] { border-left: 10px solid; border-right: 10px solid; border-top: 10px solid; border-bottom: none; border-radius: 0px; margin-bottom: 0px; "
//             "border-left-color:    qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #%2, stop:0.25 #%3, stop:0.75 #%3, stop:1 #%4); "
//             "border-right-color:   qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #%2, stop:0.25 #%3, stop:0.75 #%3, stop:1 #%4); "
//             "border-top-color:     qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #%2, stop:0.25 #%3, stop:0.75 #%3, stop:1 #%4); "
//                                 "}"
////       ).arg(TT_SELF).arg(mvfg(ss.bg, 0x2A),SSFMT).arg(mvfg(ss.bg, 0x8),SSFMT).arg(mvag(ss.bg, 0x13),SSFMT);
//        ).arg(TT_SELF).arg(mvfg(transferredbg, 0x2A),SSFMT).arg(mvfg(transferredbg, 0x8),SSFMT).arg(mvag(transferredbg, 0x10),SSFMT);
  }
  
//  const char* similarbtnbars[] = { "bottombar", "otu" };
//  for (int i=0; i<sizeof(similarbtnbars)/sizeof(const char*); i++)
//  {
//    stylesreg[similarbtnbars[i]] << QString("QPushButton { background-color: #%1; } ")
//                                    .arg(mvfg(stylesreg[similarbtnbars[i]].colorset().bg, 0x2),SSFMT);
//    stylesreg[similarbtnbars[i]] << bss_button_t::pushbutton(TT_BUTTON_MAIN_WIDE, 
//                                                         QString("margin: 6px 3px 6px 3px; min-height: 28; max-height: 28; min-width: 82; max-width: 82; "),
//                                                         bss_button_t::SIP_APPLY_ALL,
//                                                         false);
//  }
  const char* similarbtnbars[] = { "bottombar", "otu" };
  for (int i=0; i<sizeof(similarbtnbars)/sizeof(const char*); i++)
  {
    stylesreg[similarbtnbars[i]] << bss_button_t::pushbutton( TT_BUTTON_MAIN_WIDE, 
                                                          QString("min-height: 28; max-height: 28; min-width: 82; max-width: 82; "),
                                                          bss_button_t::SIP_APPLY_ALL,
                                                          false);
  } //for
  {               /// SuperCaptions
    unsigned int  capClr[] = {  0x906060, 0x407040, 0x202090, 0x807030, 0x203060 };
    const char* capName[] = { "supercaps1", "supercaps2", "supercaps3", "supercaps4", "supercaps5" };
    for (int i=0; i<sizeof(capClr)/sizeof(unsigned int); i++)
    {
      sscolorset_t  ssloc = ss;
      ssloc.bg = capClr[i];
      stylesreg.construct(capName[i], ssloc, BSRF_NOBUTTONS);
      stylesreg[capName[i]] << QString(
                                      "QWidget:disabled { font-weight: bold; color: #%1; }"
                                      ".QFrame { border-radius: 5px; min-height: 40 }"
                                      ).arg(ss.fg_shadow,SSFMT);
    }
  }
  
  
                  /// main
  {
    stylesreg.construct("main", ss, 0);
    stylesreg["main"] << QString(
         ".QFrame[T='%1'] { border-right: 8px solid; border-left: none; border-top: none; border-bottom: none; border-radius: 0px; margin: 0px 0px 0px 0px;"
             "border-right-color:    qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #%3, stop:0.25 #%4, stop:0.75 #%4, stop:1 #%5); "
                                 "}"
         ".QFrame[T='%2'] { border-left: 8px solid; border-right: none; border-top: none; border-bottom: none; border-radius: 0px; margin: 0px 0px 0px 0px;"
             "border-left-color:    qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #%3, stop:0.25 #%4, stop:0.75 #%4, stop:1 #%5); "
                                 "}"
          ).arg(TTF_GLOBALBORDER_RIGHT).arg(TTF_GLOBALBORDER_LEFT).arg(mvag(ss.bg, 0x16),SSFMT).arg(mvag(ss.bg, 0x4),SSFMT).arg(mvfg(ss.bg, 0x13),SSFMT);
                         //.arg(mvfg(ss.bg, 0x24),SSFMT).arg(mvag(ss.bg, 0x8),SSFMT);
    
    {               /// FastStat main content      
      /// all other labels 
      stylesreg["main"] << QString(
       "QWidget[T='10000'] { color: #%1; border: none; min-height: 20px; max-height: 20px } "     /// faststat default
       "QWidget[T='10001'] { color: #%1; border: 1px solid #BBEEFF; border-left-style: none; border-top-style: none; border-right-style: none; max-height: 20px } "     /// faststat multitab
       "QWidget[T='10002'] { color: #%1; border: 1px solid #BBFFBB; border-left-style: none; border-top-style: none; border-right-style: none; max-height: 20px } "     /// faststat graph
       "QWidget[T='10003'] { color: #%1; border: 1px solid #BBFFBB; border-left-style: none; border-top-style: none; border-right-style: none; max-height: 20px } "     /// faststat tab
       "QWidget[T='10004'] { color: #%1; border: 1px solid #CCCCCC; border-left-style: none; border-top-style: none; border-right-style: none; max-height: 20px } "     /// faststat unknown
       "QWidget[T='10010'] { color: #FF0000; border: none; min-height: 20px; max-height: 20px } "     /// faststat default
       "QWidget[T='10011'] { color: #FF0000; border: 1px solid #BBEEFF; border-left-style: none; border-top-style: none; border-right-style: none; max-height: 20px } "     /// faststat multitab
       "QWidget[T='10012'] { color: #FF0000; border: 1px solid #BBFFBB; border-left-style: none; border-top-style: none; border-right-style: none; max-height: 20px } "     /// faststat graph
       "QWidget[T='10013'] { color: #FF0000; border: 1px solid #BBFFBB; border-left-style: none; border-top-style: none; border-right-style: none; max-height: 20px } "     /// faststat tab
       "QWidget[T='10014'] { color: #FF0000; border: 1px solid #CCCCCC; border-left-style: none; border-top-style: none; border-right-style: none; max-height: 20px } "     /// faststat unknown
      ).arg(mvag(ss.lbl_full, 0x0F),SSFMT);
    
                     /// Additional buttons
      stylesreg["main"] << QString(
         ".QPushButton[T='%1'] { padding: 0px 2px 0px 2px; margin: 0px 0px 0px 0px } "
         ".QPushButton:checked[T='%1'] { background-color: #292929 } "
        ).arg(TTB_SMALL); 
    
      stylesreg["main"] << QString("QWidget[T='%1']{ background-color: #d4d4d4 } ")
                             .arg(TT_WIDGET_ASTD);
      stylesreg["main"] << QString(".QPushButton[T='%1'] { border: 1px solid #000000; background-color: #003300; color: #%2 } QPushButton:pressed { background-color: #F6F6F6; } ")
                             .arg(TT_BUTTON_FORMULAR_ERASE).arg(mvag(ss.lbl_full, 0x70),SSFMT); //sub
      stylesreg["main"] << QString(".QPushButton[T='%1'] { background-color: #%2; border-radius: 12px; "
                                     "border: none;"
                                     "background: qradialgradient(cx:0.85, cy:0.85, radius: 1, fx:1.0, fy:1.0, stop:0 #%3, stop:1 #%2); "
                                     "} QPushButton:checked[T='%1'] { background-color: #66FF66; } ")
                             .arg(TT_BUTTON_SCSOUND_SELECTOR).arg(mvfg(ss.bg, 0xA),SSFMT).arg(mvfg(ss.bg, 0x20),SSFMT);
//        stylesreg["main"] << QString(".QPushButton[T='%1']{ background-color: #%2; min-width: 48; max-width: 48; min-height: 18; max-height: 18; } ")     /// 501212 cool red color!
//                               .arg(TT_BUTTON_SCALING).arg(ss.bg - 0x111111, SSFMT);
//        stylesreg["main"] << QString(".QPushButton[T='%1']{ border: 1px solid #%2; border-radius: 4px; min-width: 28; max-width: 28; min-height: 28; max-height: 28 } ")
//                               .arg(TT_BUTTON_PRESET).arg(mvag(ss.fg, 0x66), SSFMT);
//        stylesreg["main"] << QString(".QPushButton[T='%1']{ border: 1px solid #%2; border-radius: 2px; min-width: 22; max-width: 22; min-height: 20; max-height: 20 } ")
//                               .arg(TT_BUTTON_PRESETMINI).arg(mvag(ss.fg, 0x66), SSFMT);
      stylesreg["main"] << bss_button_t::pushbutton(TT_BUTTON_SCALING, QString("background-color: #%1; ").arg(ss.bg - 0x111111, SSFMT));
      stylesreg["main"] << bss_button_t::pushbutton(TT_BUTTON_PRESET, QString("min-width: 28; max-width: 28; min-height: 28; max-height: 28; "));
      stylesreg["main"] << bss_button_t::pushbutton(TT_BUTTON_PRESETMINI, QString("min-width: 22; max-width: 22; min-height: 20; max-height: 20; "));
      unsigned int faststat_caption_colors[] = {  0xE0FFE0, 0xB0E0F5, 0xFFD0D0, 0xD0F5F5  };
      for (int i=TT_LABEL_FASTSTAT_HEADER_BEGIN; i<TT_LABEL_FASTSTAT_HEADER_END; i++)
      {
        int cidx = i - TT_LABEL_FASTSTAT_HEADER_BEGIN;
        Q_ASSERT(cidx < sizeof(faststat_caption_colors)/sizeof(unsigned int));
        stylesreg["main"] << QString("QWidget[T='%1'] { color: #%2 }").arg(i).arg(faststat_caption_colors[cidx],SSFMT);
      }
      {
        ss3 bg_cmds = mvag(ss.bg, 0x04);
        ss3 bg_cmdsborder = mvag(bg_cmds, 0x04);
        stylesreg["main"] << QString("QWidget[T='%1']{ background-color: #%2; border: 1px solid #%3 } ")
                               .arg(TT_WIDGET_CMDS_REPEATCOLOR).arg(bg_cmds, SSFMT).arg(bg_cmdsborder,SSFMT);
      }
      
      ssrgb_t sslbg = mvag(ss.bg, 0x1A);
      stylesreg["main"] << QString(
                ".QFrame[T='%1'] { background-color: #%2; "
                "border-bottom: 4px solid; border-left: none; border-right: none; border-top: none; border-radius: 0px; "
                "border-bottom-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #%3, stop: 0.5 #%4, stop:1 #%5); "
                                    "}"
        ).arg(TTF_HEADERLINE).arg(sslbg, SSFMT).arg(mvfg(sslbg, 0x0B),SSFMT).arg(mvfg(sslbg, 0x10),SSFMT).arg(mvfg(sslbg, 0x13),SSFMT);
    }
  }
}
