#ifndef VRQLINKCONTROLLER_H
#define VRQLINKCONTROLLER_H

#include <QThread>
#include "veerbase/structs/VRcmds.h"

// Description: P - ping, C - cmdhdl, D - data
// States: U - unknown, N - not working, Y - working
//enum { LS_PUCU=0x00, LS_PUCN=0x01, LS_PUCY=0x02, LS_PYCU=0x10, LS_PYCN=0x11, LS_PYCY=0x12, LS_PNCU=0x20, LS_PNCN=0x21, LS_PNCY=0x22  };
enum { LS_PUCU=0x00, LS_PYCU=0x01, LS_PNCU=0x02, 
       LS_PUCY=0x10, LS_PYCY=0x11, LS_PNCY=0x12, 
       LS_PUCN=0x20, LS_PYCN=0x21, LS_PNCN=0x22  };

// case LS_PUCY: case LS_PYCY: green    break;
// case LS_PYCU: case LS_PYCN: yellow   break;
// case LS_PUCU: dark red               break;
// case LS_PUCN: case LS_PNCU: red      break;
// case LS_PNCY: blue                   break;
// case LS_PNCN: dark blue              break;

class VRTLinkController : public QThread
{
  Q_OBJECT
private:
  int     stateping;
  int     statecmdh;
public:
  explicit VRTLinkController(QObject *parent = 0);
protected:
  void    run();
signals:
  void    drawstate(int);
public slots:
  void    pingIncluded();
  void    pingExcluded();
  void    pingReceived(double);
  
  void    cmdhIncluded();
  void    cmdhExcluded();
  void    cmdhReceived(VRReplySrvPing);
  
  //    void    dataIncluded();
  //    void    dataExcluded();
  //    void    dataReceived();
private slots:    
  void    timeout();
  
};

#endif // VRQLINKCONTROLLER_H
