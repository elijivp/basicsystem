#include <QString>
#include "visual/style/bsqstyle.h"
#include "example_tags.h"

void  style_pandora(BSStyle* result)
{
  sscolorset_t ss;
  ss.ag = 0x0;
  ss.bg = SSRGB(36, 55, 61);
//  ss.bg = SSRGB(25, 39, 48);
//  ss.bg = SSRGB(7, 17, 26);
//  ss.bg = SSRGB(14, 24, 36);
//  ss.bg = SSRGB(21, 35, 44);
  ss.fg = SSVVV(0xFF);
  ss.fg_shadow = SSVVV(0x66);
  const move_fn mvag = move_minus;
  const move_fn mvfg = move_plus;
  
  ss.lbl_full = SSRGB(247,251,254);
  ss.lbl_title = ss.lbl_capture = ss.lbl_subtitle = ss.lbl_medtitle = ss.lbl_hidden = ss.lbl_full;
  
  ss.btn_contrast_less = SSVVV(0xFF);
  ss.btn_contrast = SSVVV(0xFF);
  ss.btn_contrast_great = SSVVV(0xFF);
  
  ss.el_input_background = SSVVV(int((50/64.0f)*256));
  ss.el_border = SSVVV(0x55);
  
  BSStyleConstructor  stylesreg(result, 
                                sizemods_t( 
                                            sizemods_t::horz(22, 22), 
                                            sizemods_t::horz(38, 38), //sizemods_t::horz(35, 35), 
                                            sizemods_t::horz(52, 52), 
                                            sizemods_t::horz(78, 78), 
                                            sizemods_t::horz(160, 160),
                                            sizemods_t::horz(160, 160)
                                          ), 
                                sizemods_t( sizemods_t::horzvert(92, 92, 32, 32), 
                                            sizemods_t::horzvert(86, 86, 44, 44, 16), 
                                            sizemods_t::horzvert(140, 140, 48, 48)
                                          ), 
                                sizemods_t());
  
  QString font1("font-weight: 500; ");
  {
//      const int button_uc_top = SSRGB(60, 156, 198);
//      const int button_uc_bot = SSRGB(41, 111, 145);
    const int button_uc_top = SSRGB(60, 156, 198);
    const int button_uc_bot = SSRGB(31, 101, 135);
    
    stylesreg << SIP_ANY_PUSHBUTTON 
              << BSS_SNIPPET(font1 + 
                               QString(  "background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #%1, stop:0.25 #%1, stop:0.75 #%2, stop:1 #%2); ")
                                    .arg(button_uc_top, SSFMT).arg(button_uc_bot, SSFMT) + 
                              QString(  "border-radius: 5px; border-left: none; border-top: 1px solid #%1; border-right: none; border-bottom: 1px solid #%2; ")
                  ,[](const sscolorset_t& cs) { return ::mvfg(cs, button_uc_top, 0x24); }
                  ,[](const sscolorset_t& cs) { return ::mvag(cs, /*cs.bg*/button_uc_bot, 0x24); }
                );
    const int button_c_text = SSRGB(54, 92, 115);
    const int button_c_top = SSRGB(250, 251, 253);
    const int button_c_bot = SSRGB(163, 208, 227);
    stylesreg << SIP_ANY_PUSHBUTTON_CHECKED
              << BSS_SNIPPET(font1 + 
                              QString(  "color: #%1; background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #%2, stop:0.25 #%2, stop:0.75 #%3, stop:1 #%3); ")
                               .arg(button_c_text, SSFMT).arg(button_c_top, SSFMT).arg(button_c_bot, SSFMT) + 
                              QString(  "border-top-color:    #%1; "
                                        "border-bottom-color: #%2; " )
                              ,[](const sscolorset_t& cs) { return ::mvfg(cs, button_c_top, 0x24); }
                              ,[](const sscolorset_t& cs) { return ::mvag(cs, /*cs.bg*/button_c_bot, 0x4); }
              );
    
    
    QString basicfont = QString("color: #444444; ");
          
    QString basicbackground = QString("background-color: #%1; ").arg(ss.lbl_full, SSFMT);
    QString basicborder = QString("border-left: 2px solid #%1; border-top: 2px solid #%2; border-right: 2px solid #%1; border-bottom: 2px solid #%3; border-radius: 3px; "
                                  ).arg(ss.bg, SSFMT).arg(mvag(ss.bg, 0x12), SSFMT).arg(mvfg(ss.bg, 0x12), SSFMT);
    stylesreg << SIP_ANY_SPINBOX << SIP_ANY_COMBOBOX << basicfont + basicborder + basicbackground;
    
    QString lebackground = QString("background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #%1, stop:0.25 #%1, stop:0.75 #%2, stop:1 #%2); ")
                           .arg(SSRGB(253,251,252), SSFMT).arg(SSRGB(213,213,213), SSFMT);
    QString leborder = QString("border-left: 2px solid #%1; border-top: 2px solid #%1; border-right: 2px solid #%1; border-bottom: 2px solid #%1; border-radius: 12px; ").arg(mvag(ss.bg, 0x10), SSFMT);
    stylesreg << SIP_ANY_LINEEDIT << SIP_ANY_TEXTEDIT << basicfont + leborder + lebackground;
    
    stylesreg << SIP_ANY_TABLEHEADER << QString("background-color:  #%1; border: 1px solid #%2; ").arg(ss.bg, SSFMT).arg(mvag(ss.bg, 0x1A), SSFMT);
    
    stylesreg << SIP_ANY_SLIDERGROOVE_HORZ << basicborder + QString("height: 2px; margin: 24px 0px; ");
    stylesreg << SIP_ANY_SLIDERGROOVE_VERT << basicborder + QString("width: 2px; margin: 0px 24px; ");
    
    // super!!!
    QString handlerform = QString(   "background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #%1, stop:0.25 #%1, stop:0.75 #%2, stop:1 #%2); " )
                          .arg(button_uc_top, SSFMT).arg(button_uc_bot, SSFMT);
    QString handlerborder = QString(   "border: none; border-radius: 4px; " );
    stylesreg << SIP_ANY_SLIDERHANDLE_HORZ << handlerform + QString(  "width: 16px; height: 10px; margin: -6px 0px; ") + handlerborder;
    stylesreg << SIP_ANY_SLIDERHANDLE_VERT << handlerform + QString(  "width: 16px; height: 10px; margin: 0 -10px; ") + handlerborder;
//      stylesreg << SIP_ANY_SCROLLGROOVE_HORZ << basicborder + QString("background-color: #%1; ").arg(ss.bg,SSFMT);
//      stylesreg << SIP_ANY_SCROLLGROOVE_VERT << basicborder + QString("background-color: #%1; ").arg(ss.bg,SSFMT);  //margin: 0px 4px 0px 4px; 
    stylesreg << SIP_ANY_SCROLLGROOVE_HORZ << SIP_ANY_SCROLLGROOVE_VERT << BSS_SNIPPET(basicborder + QString("background-color: #%1; ")
                                                                                            ,[](const sscolorset_t& cs) { return ::mvag(cs, cs.bg, 0x8); }
                                                                                            );
    stylesreg << SIP_ANY_SCROLLHANDLE_HORZ << handlerform + QString("min-width: 60; margin: -2px 0px -2px 0px; ") + handlerborder;
    stylesreg << SIP_ANY_SCROLLHANDLE_VERT << handlerform + QString("min-height: 60; margin: 0px -2px 0px -2px; ") + handlerborder;
    
    QString superback = QString("background-color: #%1; ").arg(SSRGB(9, 16, 22), SSFMT);
    QString superborder = QString("border-radius: 10px; "
                                  "border-left: 2px solid qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #%1, stop:1 #%1); "
                                  "border-top: 2px solid qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #%2, stop:1 #%1); "
                                  "border-right: 2px solid qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #%1, stop:1 #%1); "
                                  "border-bottom: 2px solid qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #%1, stop:1 #%2); ");
    stylesreg << SIP_LABEL_BORDERED << SIP_LABEL_BORDERED_INVISIBLE << BSS_SNIPPET(superback + superborder
                                    ,[](const sscolorset_t& cs) { return ::mvag(cs, cs.bg, 0x12); }
                                    ,[](const sscolorset_t& cs) { return ::mvfg(cs, cs.bg, 0x12); }
                                    );
  }
  {
    stylesreg << bss_frame_t(1, 2) << bss_frame_t(2, 2) << 
                BSS_SNIPPET( QString(
                      "border-left-color:   qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #%1, stop:0.4 #%2, stop:0.6 #%2, stop:1 #%1); "
                      "border-top-color:    qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #%1, stop:0.49 #%1, stop:0.51 #%2, stop:1 #%2); "
                      "border-right-color:  qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #%1, stop:0.4 #%2, stop:0.6 #%2, stop:1 #%1); "
                      "border-bottom-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #%1, stop:0.49 #%1, stop:0.51 #%2, stop:1 #%2); "
                              )
                               ,[](const sscolorset_t& cs) { return ::mvfg(cs, cs.bg, 0x13); }
                               ,[](const sscolorset_t& cs) { return ::mvag(cs, cs.bg, 0x16); }
                  );
    
    stylesreg << bss_frame_t(3, 2) << bss_frame_t(4, 2) << bss_frame_t(5, 2)
               << BSS_SNIPPET( QString(
                      "border-left-color:   #%1; "
                      "border-top-color:    #%2; "
                      "border-right-color:  #%1; "
                      "border-bottom-color: #%3; "
                                  )
                                ,[](const sscolorset_t& cs) { return ::mvag(cs, cs.bg, 0x4); }
                                ,[](const sscolorset_t& cs) { return ::mvfg(cs, cs.bg, 0x15); }
                                ,[](const sscolorset_t& cs) { return ::mvag(cs, cs.bg, 0x15); }
    );
    
    QString groupboxborder2 = QString(
                "border-left-color:   #%1; "
                "border-top-color:    #%2; "
                "border-right-color:  #%1; "
                     ).arg(mvag(ss.bg, 0x4), SSFMT).arg(mvfg(ss.bg, 0x15), SSFMT);
    stylesreg << bss_groupbox_t(ss.lbl_capture,  QString("subcontrol-origin: margin;  subcontrol-position: top left; "
                                                                "margin: 0px 8px 0px 16px; padding: 0px 12px 0px 12px; "
                                                                "border: 2px solid; border-bottom: none; ") + groupboxborder2,  2)
              << BSS_SNIPPET( QString("margin-top: 19px; "
                       "border-left-color:   qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #%1, stop:0.4 #%2, stop:0.6 #%2, stop:1 #%1); "
                       "border-top-color:    qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #%1, stop:0.49 #%1, stop:0.51 #%2, stop:1 #%2); "
                       "border-right-color:  qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #%1, stop:0.4 #%2, stop:0.6 #%2, stop:1 #%1); "
                       "border-bottom-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #%1, stop:0.49 #%1, stop:0.51 #%2, stop:1 #%2); "
                               )
                                ,[](const sscolorset_t& cs) { return ::mvfg(cs, cs.bg, 0x13); }
                                ,[](const sscolorset_t& cs) { return ::mvag(cs, cs.bg, 0x16); }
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
          "border-right: 3px solid;  border-right-color:  qlineargradient(x1:1, y1:1, x2:0, y2:1, stop:0 #%1, stop: 0.5 #%2, stop:1 #%3); "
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
    stylesreg.construct("monitor_cmds_selector", ssloc, BSRF_EMPTY | BSRF_NOSNIPS);
    stylesreg["monitor_cmds_selector"] << QString("QPushButton { min-height: 24; border: none; }");
    stylesreg["monitor_cmds_selector"] << bss_button_t::pushbutton(TT_BUTTON_SWCMDS_COMMAND,"min-height: 24; min-width: 200; border: none;");
    stylesreg["monitor_cmds_selector"] << bss_button_t::pushbutton(TT_BUTTON_SWCMDS_GOBACK,"border: 1px dashed #707070; min-width: 24;");
  }
  {               /// 
    sscolorset_t  ssloc = ss;
    ssloc.bg = SSRGB(7, 17, 26);
    stylesreg.construct("bottombar", ssloc, 0);
//      stylesreg["bottombar"] << bss_frame_t(1, 1, ssloc.bg, 1) << bss_frame_t(2, 2, ssloc.bg, 2); // << bss_frame_t(3, 3, ssloc.bg, 3);
    stylesreg["bottombar"] << QString(
         ".QFrame[T='%1']{ border-top: 4px solid; border-left: none; border-right: none; border-bottom: none; border-radius: 0px; "
              "border-top-color:     qlineargradient(x1:0, y1:1, x2:0, y2:0, stop:0 #%2, stop:0.4 #%3, stop:1 #%4); "
                                 "}"
           ).arg(TTF_BOTTOMBAR).arg(mvfg(ss.bg, 0x1E), SSFMT).arg(mvfg(ssloc.bg, 0x10), SSFMT).arg(mvfg(ssloc.bg, 0x4), SSFMT);
    stylesreg["bottombar"] << QString( 
         ".QFrame[T='%1']{ margin: 0px 6px 0px 6px; "
          "border-radius: 0px; "
          "background-color: #%2; "
          "border-left: none; "
          "border-right:  none; "
          "border-top: 2px solid #%3; "
          "border-bottom: 2px solid #%4; "
         "}"
        ).arg(TTF_BOTTOMBAR_BTNSAREA).arg(mvfg(ssloc.bg, 0x10), SSFMT).arg(mvfg(ssloc.bg, 0x20), SSFMT).arg(mvag(ssloc.bg, 0x24), SSFMT);
//        qDebug().noquote()<<g_styles["bottombar"].stylesheet;
//        return 0;
  }
  {               /// 
    sscolorset_t  ssloc = ss;
//      ssloc.bg = SSRGB(25, 39, 48);
    ssloc.bg = SSRGB(32, 48, 56);
    stylesreg.construct("otu", ssloc, 0);
//      stylesreg["otu"] << bss_frame_t(1, 1, ssloc.bg, 1) << bss_frame_t(2, 2, ssloc.bg, 2); // << bss_frame_t(3, 3, ssloc.bg, 3);
    stylesreg["otu"] << QString(
         ".QFrame[T='%1'] { min-height: 64px; border-radius: 0px; border-top: 3px solid; border-left: none; border-right: none; border-bottom: none; "
            "border-top-color:      qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #%2, stop:1 #%3); "
                          "}"
                            ).arg(TTF_STOKEBAR).arg(mvag(ssloc.bg, 0x20), SSFMT).arg(mvfg(ssloc.bg, 0x17), SSFMT) ;
    
    stylesreg["otu"] << QString(
         ".QFrame[T='%1'] { border-left: 1px solid; border-right: 1px solid; border-bottom: none; border-radius: 0px; border-top: 3px solid; "
                          "margin-left: 4px; margin-right: 4px; margin-top: 0px; margin-bottom: 0px; "
             "border-left-color:  #%2; "
             "border-right-color: #%2; "
             "border-top-color:   qlineargradient(x1:0, y1:1, x2:0, y2:0, stop:0 #%2, stop:0.25 #%3, stop:1 #%4); "
                                 "}"
        ).arg(TT_SELF).arg(rgb_dyndiap_to_highest(mvfg(ssloc.bg, 0x15), 0.05f), SSFMT).arg(rgb_dyndiap_to_highest(mvfg(ssloc.bg, 0x25), 0.5f), SSFMT).arg(rgb_dyndiap_to_highest(mvfg(ssloc.bg, 0x10), 0.05f), SSFMT);
  }
  
//  const char* similarbtnbars[] = { "bottombar", "otu" };
//  for (int i=0; i<sizeof(similarbtnbars)/sizeof(const char*); i++)
//  {
//    stylesreg[similarbtnbars[i]] << QString("QPushButton { background-color: #%1; } ")
//                                    .arg(mvfg(stylesreg[similarbtnbars[i]].colorset().bg, 0x2),SSFMT);
//    stylesreg[similarbtnbars[i]] << bss_button_t::pushbutton( TT_BUTTON_MAIN_WIDE, 
//                                                              QString("background-color: #%1; margin: 6px 3px 6px 3px; "
//                                                                      "min-height: 28; max-height: 28; min-width: 82; max-width: 82; ")
//                                                                      .arg(SSVVV(int((18/64.0f)*256)), SSFMT), 
//                                                              QString("background-color: #%1; ").arg(SSVVV(int((36/64.0f)*256)), SSFMT),
//                                                              bss_button_t::SIP_APPLY_ALL);
//  } //for
  const char* similarbtnbars[] = { "bottombar", "otu" };
  for (int i=0; i<sizeof(similarbtnbars)/sizeof(const char*); i++)
  {
    stylesreg[similarbtnbars[i]] << bss_button_t::pushbutton( TT_BUTTON_MAIN_WIDE, 
                                                          QString("min-height: 28; max-height: 28; min-width: 82; max-width: 82; "),
                                                          bss_button_t::SIP_APPLY_ALL,
                                                          false);
  } //for
  
  {               /// SuperCaptions
    ssrgb_t     capClr[] = {  0x906060, 0x407040, 0x202090, 0x807030, 0x203060 };
    const char* capName[] = { "supercaps1", "supercaps2", "supercaps3", "supercaps4", "supercaps5" };
    for (int i=0; i<sizeof(capClr)/sizeof(ssrgb_t); i++)
    {
      sscolorset_t  ssloc = ss;
      ssloc.bg = capClr[i];
      stylesreg.construct(capName[i], ssloc, BSRF_NOBUTTONS);
      stylesreg[capName[i]] << QString(
                                      "QWidget:disabled { font-weight: bold; color: #%1; }"
                                      ".QFrame { border-radius: 3px; min-height: 40 }"
                                      ).arg(ss.fg_shadow,SSFMT);
    }
  }
  
  
                  /// main
  {
    stylesreg.construct("main", ss, 0);
    stylesreg["main"] << QString(
         ".QFrame[T='%1'] { border-right: 8px solid; border-left: none; border-top: none; border-bottom: none; border-radius: 0px; margin: 0px 0px 0px 0px;"
             "border-right-color:   qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #%3, stop:0.15 #%4, stop:0.55 #%4, stop:1 #%6); "
                                 "}"
         ".QFrame[T='%2'] { border-left: 8px solid; border-right: none; border-top: none; border-bottom: none; border-radius: 0px; margin: 0px 0px 0px 0px;"
             "border-left-color:   qlineargradient(x1:1, y1:0, x2:0, y2:0, stop:0 #%5, stop:0.15 #%4, stop:0.55 #%4, stop:1 #%6); "
                                 "}"
         ).arg(TTF_GLOBALBORDER_RIGHT).arg(TTF_GLOBALBORDER_LEFT).arg(mvfg(ss.bg, 0x10), SSFMT).arg(mvfg(ss.bg, 0x3), SSFMT).arg(mvag(ss.bg, 0x10), SSFMT).arg(0x111111, SSFMT);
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
      
//        stylesreg["main"] << QString(".QWidget { opacity: 255; }");
//        stylesreg["main"] << QString(
//                  ".QWidget[T='%1'] { background-color: qradialgradient(cx:0.5, cy:0.5, radius: 1.5, fx:0.5, fy:0.5, stop:0 #%2, stop:1 #%3); "
//                                      "}"
//          ).arg(TTF_AREA_TKO).arg(SSRGB(33, 48, 55), SSFMT).arg(SSRGB(10, 23, 32),SSFMT);
    }
  } // style main
}
