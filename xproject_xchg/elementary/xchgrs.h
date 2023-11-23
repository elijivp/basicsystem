#ifndef BSRS_H
#define BSRS_H

#include "../xchgdef.h"

#include <string.h>

#ifdef __unix__

#include <stdlib.h>
#include <netinet/in.h>
#include <termios.h>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/ioctl.h>


static const char* rs_idset[] = { "0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14", "15" };
static const char* rs_moxa_dev = "/dev/";
static const char* rs_moxa_path_prefix = "/dev/ttyUSB";
static const char* rs_moxa_tty_prefix = "ttyUSB";
static const char* rs_moxa_tty_mask = "ttyUSB*";

inline const char* moxatty(int id, char result[])
{
  if (id >= sizeof(rs_idset)/sizeof(const char*))
    return nullptr;
  strcpy(result, rs_moxa_path_prefix);
  strcat(result, rs_idset[id]);
  return result;
}


enum RS_MOXA_TYPE    // setserial argument
{  
  RMT_RS232 =   0x0,
  RMT_RS4852W = 0x1,
  RMT_RS422 =   0x2,
  RMT_RS4854W = 0x3
};

class BSMoxaSetup
{
public:
  static bool init_RS(RS_MOXA_TYPE type, bool prints)
  {
    const char* setserial_port_argument[] = { "0x0", "0x1", "0x2", "0x3" };
    char command[128];
    int  cap = 0;
    for (int i=0; i<8; i++)
    {
      strcpy(command, "setserial ");
      strcat(command, rs_moxa_path_prefix);
      strcat(command, rs_idset[cap + i]);
      strcat(command, " port ");
      strcat(command, setserial_port_argument[type]);
      if (system(command) != 0)
      {
        if (i == 0 && cap == 0)
        {
          cap = 8;
          i -= 1;
        }
        else
          return false;
      }
    }
    
    if (prints)
    {
      for (int i=0; i<8; i++)
      {
        strcpy(command, "setserial -g ");
        strcat(command, rs_moxa_path_prefix);
        strcat(command, rs_idset[cap + i]);
        system(command);
      }
    }
    return true;
  }
  static bool init_RS(const char* moxatty, RS_MOXA_TYPE type)
  {
    const char* setserial_port_argument[] = { "0x0", "0x1", "0x2", "0x3" };
    char command[128];
    strcpy(command, "setserial ");
    strcat(command, moxatty);
    strcat(command, " port ");
    strcat(command, setserial_port_argument[type]);
    if (system(command) != 0)
      return false;
    return true;
  }
public:
  static bool init_RS485_2w(bool prints){    return init_RS(RMT_RS4852W, prints);  }
  static bool init_RS485_4w(bool prints){    return init_RS(RMT_RS4854W, prints);  }
  static bool init_RS232(bool prints){    return init_RS(RMT_RS232, prints);  }
  static bool init_RS422(bool prints){    return init_RS(RMT_RS422, prints);  }
};

enum  SPEEDBAUD 
{
  SB_600=B600,
  SB_1200=B1200, 
  SB_1800=B1800, 
  SB_2400=B2400, 
  SB_4800=B4800, 
  SB_9600=B9600, 
  SB_19200=B19200, 
  SB_38400=B38400,
  SB_57600=B57600, 
  SB_115200=B115200, 
  SB_230400=B230400, 
  SB_460800=B460800, 
  SB_500000=B500000
};

static SPEEDBAUD    rs_speedbaud_values[] = 
{     SB_600, SB_1200, SB_1800, SB_2400, SB_4800, SB_9600, SB_19200, SB_38400, SB_57600, SB_115200, SB_230400, SB_460800, SB_500000   };

static const char*  rs_speedbaud_names[] = 
{     "600", "1200", "1800", "2400", "4800", "9600", "19200", "38400", "57600", "115200", "230400", "460800", "500000"      };



class BSConnectRS
{
private:	
  int     fd;
  fd_set  fdset_original;
  timeval tv;
public:
  BSConnectRS(): fd(-1)
  {
    tv.tv_sec = 0;
    tv.tv_usec = 100000;
  }
  ~BSConnectRS(){	close(); }
public:  
  /// moxatty is like /dev/ttyUSB*
  XCHG_RESULT	initPortMOXA(const char* moxatty, SPEEDBAUD speed, bool stopbit=true)
  {
    fd = open(moxatty, O_RDWR | O_NOCTTY | O_NDELAY | O_EXCL);
    if (fd == -1)
      return XCR_SOCKERR_BADINIT;

    struct termios opt;
    memset(&opt, 0, sizeof(termios));
    fcntl(fd, F_SETFL, 0);
    tcgetattr(fd, &opt);
    
    if ((cfsetispeed(&opt, speed) < 0) ||
        (cfsetospeed(&opt, speed) < 0))
    {
      ::close(fd);
      return XCR_SOCKERR_BADINIT;
    }
    opt.c_cflag |= CLOCAL | CREAD | CS8;
    opt.c_cflag &= (unsigned int)~PARENB;
    opt.c_cflag &= (unsigned int)~PARODD;
    if (stopbit)
      opt.c_cflag |= CSTOPB;
    opt.c_oflag &= (unsigned int)~OPOST;
    opt.c_lflag &= (unsigned int)~(ICANON | ECHO | ECHOE | ISIG | IEXTEN);
    opt.c_iflag &= (unsigned int)~(INLCR | ICRNL | ISTRIP | INPCK | IXON | BRKINT | IGNPAR);
    opt.c_cc[VMIN] = 0; //1;
    opt.c_cc[VTIME] = 0;
    tcsetattr(fd, TCSANOW, &opt);

    FD_ZERO(&fdset_original);
    FD_SET(fd, &fdset_original);
    return XCR_NORMAL;
  }
  
  XCHG_RESULT	initPortMOXA(const char* moxatty, RS_MOXA_TYPE type, SPEEDBAUD speed, bool stopbit=true)
  {
    BSMoxaSetup::init_RS(moxatty, type);
    return initPortMOXA(moxatty, speed, stopbit);
  }
  
  bool isInited() const 
  {
    return fd != -1;
  }
  
  
  int getDescriptor()
  {
    return fd;
  }

  XCHG_RESULT	readData(char* buffer, unsigned int count, int msecsbeforedata=30000, int msecsindata=100)
  {
    if (fd == -1)
    {
      return XCR_SOCKERR_NEEDREINIT;
    }
    tv.tv_sec = msecsbeforedata / 1000;
    tv.tv_usec = (msecsbeforedata % 1000) * 1000;
    
    unsigned int received = 0;
    int readyread = -1;
    fd_set  fdset;
#if 0
    while (true)
    {
      fdset = fdset_original;
      int rv = select(FD_SETSIZE, &fdset, NULL, NULL, &tv);
      if (rv == 0)
        return received == 0? PDR_DATAERR_SNAKETOSNAKETIMEOUT : PDR_DATAERR_INSNAKETIMEOUT;
      
      ioctl(fd, FIONREAD, &readyread);
        //readed = recv(fdTcp, buffer + received, count - received, 0);
      if (readyread < 0)
        return PDR_SOCKERR_NEEDREINIT;
      if (readyread == 0)
        continue;
      qDebug() << "ioctl: " << readyread;
      
      if ((unsigned int)readyread < count - received)
      {
        read(fd, buffer + received, (unsigned int)readyread);
        received += (unsigned int)readyread;
        tv.tv_sec = msecsindata / 1000;
        tv.tv_usec = (msecsindata % 1000) * 1000;
        continue;
      }
      read(fd, buffer + received, count - received);
      break;
    }
#else
    while (true)
    {
      ioctl(fd, FIONREAD, &readyread);
//      qDebug() << "ioctl: " << readyread;
      if (readyread < 0)
        return XCR_SOCKERR_NEEDREINIT;
      if (readyread == 0)
      {
        fdset = fdset_original;
        int rv = select(FD_SETSIZE, &fdset, NULL, NULL, &tv);
        if (rv == 0)
          return received == 0? XCR_DATAERR_SNAKETOSNAKETIMEOUT : XCR_DATAERR_INSNAKETIMEOUT;
        continue;
      }
      
      if ((unsigned int)readyread < count - received)
      {
        read(fd, buffer + received, (unsigned int)readyread);
        received += (unsigned int)readyread;
        tv.tv_sec = msecsindata / 1000;
        tv.tv_usec = (msecsindata % 1000) * 1000;
        continue;
      }
      read(fd, buffer + received, count - received);
      break;
    }
#endif
    return XCR_NORMAL;
  }

  long int availableDataSize()
  {
    if (fd == -1)
    {
      return (long int)-1;
    }
    int readyread;
    int rr = ioctl(fd, FIONREAD, &readyread);
    if (rr == -1)
    {
//      qDebug()<<"Error in ioctrl for fd "<<fd<<"errno = "<<errno<<" EBADF = "<<EBADF;
      return -1;
    }
//    qDebug()<<"availableDataSize for fd <"<<fd<<"> :"<<rr<<readyread;
    return readyread;
  }

  XCHG_RESULT	writeData(const char* buffer, unsigned int count)
  {
    if (fd == -1)
    {
      return XCR_SOCKERR_NEEDREINIT;
    }
    unsigned int offset = 0/*, overctr=7*/;
    ssize_t wrc = -1;
    while (offset < count/* && overctr--*/)
    {
      wrc = write(fd, buffer + offset, count - offset);
      if (wrc < 0)
        return XCR_SOCKERR_NEEDREINIT;
      offset += wrc;
    }
    return XCR_NORMAL;
  }

  void	close()
  {
    if (fd != -1)
    {
      ::close(fd);
      fd = -1;
    }
  }

  void	abort()
  {
    close();
  }
};


#else

#include <stdlib.h>
#include <stdio.h>

static const char* rs_idset[] = { "0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14", "15" };
static const char* rs_moxa_dev = "/dev/";
static const char* rs_moxa_path_prefix = "/dev/ttyUSB";
static const char* rs_moxa_tty_prefix = "ttyUSB";
static const char* rs_moxa_tty_mask = "ttyUSB*";

inline const char* moxatty(int id, char result[])
{
  if (id >= sizeof(rs_idset)/sizeof(const char*))
    return nullptr;
  strcpy(result, rs_moxa_path_prefix);
  strcat(result, rs_idset[id]);
  return result;
}

enum RS_MOXA_TYPE    // setserial argument
{  
  RMT_RS232 =   0x0,
  RMT_RS4852W = 0x1,
  RMT_RS422 =   0x2,
  RMT_RS4854W = 0x3
};

class BSMoxaSetup
{
public:
  static bool init_RS(RS_MOXA_TYPE type, bool prints)
  {
    const char* setserial_port_argument[] = { "0x0", "0x1", "0x2", "0x3" };
    char command[128];
    int  cap = 0;
    for (int i=0; i<8; i++)
    {
      strcpy(command, "setserial ");
      strcat(command, rs_moxa_path_prefix);
      strcat(command, rs_idset[cap + i]);
      strcat(command, " port ");
      strcat(command, setserial_port_argument[type]);
      if (system(command) != 0)
      {
        if (i == 0 && cap == 0)
        {
          cap = 8;
          i -= 1;
        }
        else
          return false;
      }
    }
    
    if (prints)
    {
      for (int i=0; i<8; i++)
      {
        strcpy(command, "setserial -g ");
        strcat(command, rs_moxa_path_prefix);
        strcat(command, rs_idset[cap + i]);
        system(command);
      }
    }
    return true;
  }
  static bool init_RS(const char* moxatty, RS_MOXA_TYPE type)
  {
    const char* setserial_port_argument[] = { "0x0", "0x1", "0x2", "0x3" };
    char command[128];
    strcpy(command, "setserial ");
    strcat(command, moxatty);
    strcat(command, " port ");
    strcat(command, setserial_port_argument[type]);
    if (system(command) != 0)
      return false;
    return true;
  }
public:
  static bool init_RS485_2w(bool prints){    return init_RS(RMT_RS4852W, prints);  }
  static bool init_RS485_4w(bool prints){    return init_RS(RMT_RS4854W, prints);  }
  static bool init_RS232(bool prints){    return init_RS(RMT_RS232, prints);  }
  static bool init_RS422(bool prints){    return init_RS(RMT_RS422, prints);  }
};

enum  SPEEDBAUD 
{     SB_600, SB_1200, SB_1800, SB_2400, SB_4800, SB_9600, SB_19200, SB_38400,SB_57600, SB_115200, SB_230400, SB_460800, SB_500000  };

static SPEEDBAUD    rs_speedbaud_values[] = 
{     SB_600, SB_1200, SB_1800, SB_2400, SB_4800, SB_9600, SB_19200, SB_38400, SB_57600, SB_115200, SB_230400, SB_460800, SB_500000   };

static const char*  rs_speedbaud_names[] = 
{     "600", "1200", "1800", "2400", "4800", "9600", "19200", "38400", "57600", "115200", "230400", "460800", "500000"      };



class BSConnectRS
{
private:	
  int     fd;
public:
  BSConnectRS(): fd(-1)
  {
  }
  ~BSConnectRS(){	close(); }
public:  
  /// moxatty is like /dev/ttyUSB*
  XCHG_RESULT	initPortMOXA(const char*, SPEEDBAUD , bool =true)
  {
    return XCR_SOCKERR_BADINIT;
  }
  
  XCHG_RESULT	initPortMOXA(const char* moxatty, RS_MOXA_TYPE type, SPEEDBAUD speed, bool stopbit=true)
  {
    BSMoxaSetup::init_RS(moxatty, type);
    return initPortMOXA(moxatty, speed, stopbit);
  }
  
  bool isInited() const 
  {
    return fd != -1;
  }
  
  
  int getDescriptor()
  {
    return fd;
  }

  XCHG_RESULT	readData(char* , unsigned int , int =30000, int =100)
  {
    return XCR_SOCKERR_NEEDREINIT;
  }

  long int availableDataSize()
  {
    return (long int)-1;
  }

  XCHG_RESULT	writeData(const char* buffer, unsigned int count)
  {
    return XCR_SOCKERR_NEEDREINIT;
  }

  void	close()
  {
  }

  void	abort()
  {
  }
};

#endif

#endif // BSRS_H
