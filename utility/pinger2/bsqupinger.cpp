#include "bsqupinger.h"

#include <QDebug>
#include <QTimer>

#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <netinet/ip_icmp.h>
#include <time.h>
#include <fcntl.h>
#include <signal.h>
#include <time.h>


BSPingEmitter::BSPingEmitter(): QObject(nullptr)
{
}

 
// Define the Packet Constants
// ping packet size
#define PING_PKT_S 64 
#define PORT_NO 0 // Automatic port number

// ping packet structure
//#pragma pack(push, 1)
struct ping_pkt
{
  struct icmphdr hdr;
  char msg[PING_PKT_S-sizeof(struct icmphdr)];
};
//#pragma pack(pop)
 
// Calculating the Check Sum
unsigned short checksum(void *b, int len)
{    
  unsigned short* buf = (unsigned short*)b;
  unsigned int sum=0;
  unsigned short result;

  for ( sum = 0; len > 1; len -= 2 )
      sum += *buf++;
  if ( len == 1 )
      sum += *(unsigned char*)buf;
  sum = (sum >> 16) + (sum & 0xFFFF);
  sum += (sum >> 16);
  result = ~sum;
  return result;
}

bool  pinger_enabled()
{
  int fd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
  bool result = fd != -1;
  close(fd);
  return result;
}



typedef unsigned short pid16;
typedef int intaddr32;

struct ping_context_t
{
  int   sockfd;
  int   id;
};

struct ping_addrstruct_t
{
  char                ipaddr[64];
  int                 msg_count;
  intaddr32           intaddr;
  bool                addrsend_inited;
  struct sockaddr_in  addrsend;
  struct ping_pkt     packsend_base;
};



static void ping_addrs_update(ping_addrstruct_t* ctx, const char* ip_addr)
{
  if (ip_addr == nullptr)
    ctx->addrsend_inited = false;
  else if (strlen(ip_addr) < 3)
    ctx->addrsend_inited = false;
  else
  {
    strcpy(ctx->ipaddr, ip_addr);
    ctx->msg_count = 0;
    
    ctx->addrsend.sin_family = AF_INET;
//    ctx->addrsend.sin_port = htons(/*PORT_NO*/54333);
    ctx->addrsend.sin_port = htons(PORT_NO);
    //ctx->addrsend.sin_addr.s_addr = inet_addr(ip_addr);
    ctx->addrsend_inited = inet_pton(AF_INET, ip_addr, &ctx->addrsend.sin_addr.s_addr) == 1;
    
    ctx->intaddr = ctx->addrsend.sin_addr.s_addr;
  }
}

static void ping_addrs_init(ping_addrstruct_t** pctx, ping_context_t* ctx, const char* ip_addr)
{
  ping_addrstruct_t* actx = new ping_addrstruct_t;
  bzero(&actx->packsend_base, sizeof(actx->packsend_base));
  actx->packsend_base.hdr.type = ICMP_ECHO;
  actx->packsend_base.hdr.un.echo.id = ctx->id;
  int i=0;
  for (; i<sizeof(actx->packsend_base.msg)-1; i++)
      actx->packsend_base.msg[i] = '0' + i%10;
  actx->packsend_base.msg[i] = 0;
  
  ping_addrs_update(actx, ip_addr);
  
  *pctx = actx;
}

static bool ping_addrs_inited(ping_addrstruct_t* ctx)
{
  return ctx->addrsend_inited;
}

static void ping_addrs_destroy(ping_addrstruct_t* ctx)
{
  delete ctx;
}




static void ping_init(ping_context_t** context)
{
  ping_context_t* ctx = new ping_context_t;
  ctx->id = getpid();
  bool valid = true;
  if (valid)
  {
    ctx->sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    valid = ctx->sockfd != -1;
  }
  if (valid)
  {
    int ttl_val=32;
    // set socket options at ip to TTL and value to 64,
    // change to what you want by setting ttl_val
    int rs = setsockopt(ctx->sockfd, SOL_IP, IP_TTL, &ttl_val, sizeof(ttl_val));
    if (rs != 0)
    {
      valid = false;
      qDebug()<<"\nSetting socket options to TTL failed!\n";
    }
  }
  if (valid)
  {
    struct timeval tv_out;
    tv_out.tv_sec = 0;
    tv_out.tv_usec = 50000;
    // setting timeout of recv setting
    setsockopt(ctx->sockfd, SOL_SOCKET, SO_RCVTIMEO, (const char*)&tv_out, sizeof tv_out);
  }

  if (valid)
  {
    *context = ctx;
  }
  else
  {
    delete ctx;
    *context = nullptr;
  }
}

enum {  PSS_NOTINITED=-1, PSS_SENDED=0, PSS_SENDFAIL };
static int ping_send(ping_context_t* ctx, ping_addrstruct_t* actx)
{
  if (ctx->sockfd == -1 || actx->addrsend_inited == false)
    return PSS_NOTINITED;
  
  //filling packet
  ping_pkt  packsend = actx->packsend_base;
  packsend.hdr.un.echo.sequence = actx->msg_count++;
  packsend.hdr.checksum = checksum(&packsend, sizeof(packsend));

  //send packet
  if (sendto(ctx->sockfd, &packsend, sizeof(packsend), 0, (struct sockaddr*) &actx->addrsend, sizeof(actx->addrsend)) <= 0)
  {
    //qDebug()<<"sendto" <<ctx->ipaddr<<"<=0";
    return PSS_SENDFAIL;
  }
  return PSS_SENDED;
}

enum {  PSR_NOTINITED=-1, PSR_TIMEOUT, PSR_NOTMYTYPE, PSR_NOTMYCODE, PSR_NOTMYPID, PSR_GOOD };

static int ping_recv(ping_context_t* ctx, pid16* pid, intaddr32* addr)
{
  if (ctx->sockfd == -1)
    return PSR_NOTINITED;
  struct sockaddr_in  addrrecv;
  struct ping_pkt     packrecv;
  socklen_t addr_len = sizeof(addrrecv);
  int recved = recvfrom(ctx->sockfd, &packrecv, sizeof(packrecv), 0, (struct sockaddr*)&addrrecv, &addr_len);
  if (recved <= 0)     // && ctx->msg_count > 1
    return  PSR_TIMEOUT;
  if (packrecv.hdr.type != 69)
    return PSR_NOTMYTYPE;
  if (packrecv.hdr.code != 0)
    return PSR_NOTMYCODE;
    
  *pid = *(pid16*)(&packrecv.msg[16]);
  *addr = *(intaddr32*)(&packrecv.msg[4]);
  
//  {
//    unsigned char* s = (unsigned char*)&packrecv.msg[4];
//    qDebug()<<s[0]<<s[1]<<s[2]<<s[3];
//  }
  if (*pid != ctx->id)
  {
    //qDebug()<<"notforme3main "<<ctx->id<<pid;
    return PSR_NOTMYPID;
  }
  return PSR_GOOD;
}


static void ping_destroy(ping_context_t* ctx)
{
  if (ctx != nullptr)
  {
    close(ctx->sockfd);
    delete ctx;
  }
}


/******************************************************************************************************************************************/
/******************************************************************************************************************************************/
/******************************************************************************************************************************************/


enum  INIT_STATUS { IS_EMPTY, IS_ONASSIGN, IS_NOTINITED, IS_WORK_REINIT, IS_WORK };

BSPingerSS::BSPingerSS(unsigned int msTemp, int msRecreate, unsigned int msLostAccelerator, QObject *parent) :
  QThread(parent), m_nT(msTemp), m_nRecreateT(msRecreate), m_nLostT(msLostAccelerator), m_bIntervent(false), m_timertempo(1)
{
  moveToThread(this);
  
  for (int s=0; s<SLOTS; s++)
  {
    pps[s].initstatus = IS_EMPTY;
    pps[s].actx = nullptr;
    memset(pps[s].address, 0, sizeof(pps[s].address));
    pps[s].last_pingerstate = PS_PING_OFF;
  }
  m_timer = nullptr;
  
  QObject::connect(this, &BSPingerSS::self_preinit, this, &BSPingerSS::thsf_preinit, Qt::QueuedConnection);
  QObject::connect(this, &BSPingerSS::self_changetempo, this, &BSPingerSS::thsf_changetempo, Qt::QueuedConnection);
}

void BSPingerSS::run()
{
  emit self_preinit();
  exec();
}

void BSPingerSS::changeTempo(PINGER_TEMPO pt)
{
  if (m_timer)
  {
    emit this->self_changetempo(pt == PIT_PAUSE ? 0 : pt == PIT_1SEC ? 1 : 15);
  }
}

void BSPingerSS::thsf_preinit()
{
  if (m_timer == nullptr)
  {
    m_timer = new QTimer(/*this->thread()*/);
    m_timer->setSingleShot(true);
    QObject::connect(m_timer, &QTimer::timeout, this, &BSPingerSS::thsf_iteration);
  }
  
  ping_init(&ctx);
  
  QObject::connect(this, &BSPingerSS::self_registered, this, &BSPingerSS::thsf_registered, Qt::QueuedConnection);
  emit self_registered();
}

void BSPingerSS::thsf_registered()
{
  m_timer->stop();
  for (int s=0; s<SLOTS; s++)
  {
    if (pps[s].initstatus == IS_ONASSIGN)
    {
      strcpy(pps[s].address, pps[s].assigner.toStdString().c_str());
      
      if (pps[s].assigner.isEmpty())
      {
        pps[s].last_pingerstate = PS_PING_OFF;
        pps[s].initstatus = IS_EMPTY;
      }
      else
      {
        if (pps[s].actx == nullptr)
          ping_addrs_init(&pps[s].actx, ctx, pps[s].address);
        else
          ping_addrs_update(pps[s].actx, pps[s].address);
        pps[s].last_pingerstate = PS_PING_OFF;
        pps[s].initstatus = ping_addrs_inited(pps[s].actx) ? IS_WORK_REINIT : IS_NOTINITED;
        //qDebug()<<pps[s].address<<ping_addrs_inited(pps[s].actx);
      }
    }
  }
  m_timer->start(m_nRecreateT);
}

void BSPingerSS::thsf_changetempo(int tempomultiplier)
{
  m_timertempo = tempomultiplier;
  if (m_timertempo != 0)
    m_timer->start(m_nT*m_timertempo);
}

BSPingerSS::~BSPingerSS()
{
  for (int s=0; s<SLOTS; s++)
    ping_addrs_destroy(pps[s].actx);
  ping_destroy(ctx);
}

int BSPingerSS::add_ping(QString address)
{
  int idx = 0;
  for (; idx < SLOTS; idx++)
    if (pps[idx].initstatus == IS_EMPTY)
      break;
  if (idx == SLOTS)
    return -1;
  pps[idx].initstatus = IS_ONASSIGN;
  pps[idx].assigner = address;
  emit self_registered();
  return idx;
}

bool BSPingerSS::change_ping(int idx, QString address)
{
  if (idx < 0 || idx >= SLOTS)
    return false;
  pps[idx].initstatus = IS_ONASSIGN;
  pps[idx].assigner = address;
  emit self_registered();
  return true;
}

bool BSPingerSS::rm_ping(int idx)
{
  if (idx < 0 || idx >= SLOTS)
    return false;
  if (pps[idx].initstatus == IS_EMPTY)
    return true;
  pps[idx].initstatus = IS_ONASSIGN;
  pps[idx].assigner.clear();
  emit self_registered();
  return true;
}

BSPingEmitter* BSPingerSS::emitter(int idx)
{
  if (idx < 0 || idx >= SLOTS) return nullptr;
  return &pps[idx].emitter;
}

void BSPingerSS::thsf_iteration()
{
  for (int s=0; s<SLOTS; s++)
    pps[s].ebingo = 0;
    
  pid16 pid;
  intaddr32 addr;
  
  while (true)
  {
    int psrcode = ping_recv(ctx, &pid, &addr);
    if (psrcode == PSR_NOTINITED)
    {
      qDebug()<<"notinited";
      return;
    }
//    if (psrcode == PSR_NOTMYTYPE){  qDebug()<<"notmytype";  continue; }
//    if (psrcode == PSR_NOTMYCODE){  qDebug()<<"notmycode";  continue; }
//    if (psrcode == PSR_NOTMYPID) {  qDebug()<<"notmypid";   continue; }
    if (psrcode == PSR_NOTMYTYPE || psrcode == PSR_NOTMYCODE || psrcode == PSR_NOTMYPID)
      continue;
    
    if (psrcode == PSR_TIMEOUT)
    {
      qDebug()<<"blup!";
      break;
    }
    
    for (int s=0; s<SLOTS; s++)
    {
      if (pps[s].initstatus != IS_WORK)
        continue;
      if (addr == pps[s].actx->intaddr)
        pps[s].ebingo += 1;
    }
  }
  
  for (int s=0; s<SLOTS; s++)
    if (pps[s].initstatus == IS_WORK)
    {
      PINGERSTATE pingerstate = pps[s].ebingo == 0 ? PS_PING_ON_PONG_OFF : PS_PING_ON_PONG_ON;
      emit pps[s].emitter.ping_each(pingerstate);
      if (pingerstate != pps[s].last_pingerstate)
      {
        pps[s].last_pingerstate = pingerstate;
        emit pps[s].emitter.ping_change(pingerstate);
      }
    }
  
  for (int s=0; s<SLOTS; s++)
    if (pps[s].initstatus == IS_WORK_REINIT || pps[s].initstatus == IS_WORK)
    {
      qDebug()<<"sending "<<pps[s].address;
      ping_send(ctx, pps[s].actx);
      if (pps[s].initstatus == IS_WORK_REINIT)
        pps[s].initstatus = IS_WORK;
    }
  
  if (m_timertempo != 0)
    m_timer->start(m_nT*m_timertempo);
}



/******************************************************/





#if 0
// Performs a DNS lookup
char *dns_lookup(char *addr_host, struct sockaddr_in *addr_con)
{
  printf("\nResolving DNS..\n");
  struct hostent *host_entity;
  char *ip=(char*)malloc(NI_MAXHOST*sizeof(char));
  int i;

  if ((host_entity = gethostbyname(addr_host)) == NULL)
  {
      // No ip found for hostname
      return NULL;
  }
   
  //filling up address structure
  strcpy(ip, inet_ntoa(*(struct in_addr *)
                        host_entity->h_addr));

  (*addr_con).sin_family = host_entity->h_addrtype;
  (*addr_con).sin_port = htons (PORT_NO);
  (*addr_con).sin_addr.s_addr  = *(long*)host_entity->h_addr;

  return ip;
}
 
// Resolves the reverse lookup of the hostname
char* reverse_dns_lookup(char *ip_addr)
{
  struct sockaddr_in temp_addr;   
  socklen_t len;
  char buf[NI_MAXHOST], *ret_buf;

  temp_addr.sin_family = AF_INET;
  temp_addr.sin_addr.s_addr = inet_addr(ip_addr);
  len = sizeof(struct sockaddr_in);

  if (getnameinfo((struct sockaddr *) &temp_addr, len, buf,
                  sizeof(buf), NULL, 0, NI_NAMEREQD))
  {
      printf("Could not resolve reverse lookup of hostname\n");
      return NULL;
  }
  ret_buf = (char*)malloc((strlen(buf) +1)*sizeof(char) );
  strcpy(ret_buf, buf);
  return ret_buf;
}
#endif


#if 0

BSTPinger::BSTPinger(const char* address, unsigned int msTemp, int msRecreate, unsigned int msLostAccelerator, QObject *parent) :
  QThread(parent), m_nT(msTemp), m_nRecreateT(msRecreate), m_nLostT(msLostAccelerator), m_state(ST_VOID), m_bIntervent(false)
{
  strcpy(m_address, address);
}
BSTPinger::BSTPinger(QString address, unsigned int msTemp, int msRecreate, unsigned int msLostAccelerator, QObject *parent) :
  QThread(parent), m_nT(msTemp), m_nRecreateT(msRecreate), m_nLostT(msLostAccelerator), m_state(ST_VOID), m_bIntervent(false)
{
  strcpy(m_address, address.toStdString().c_str());
}

BSTPinger::~BSTPinger()
{
}

void BSTPinger::stop()
{
  if (m_state != ST_FINISH)
  {
    m_state = ST_DESTROYING;
    m_bIntervent = true;
  }
}

void BSTPinger::run()
{  
  if (strlen(m_address) < 3)
  {
    return;
  }
  
  ping_context_t*  pctx = nullptr;
  int lostcount=0, receivedcount=0;
  
  PINGERSTATE  last_pingerstate = PS_PING_OFF;
  
  while (true)
  {
    int state = m_state;
    
    if (state == ST_FINISH)
      break;
    
    unsigned int msstepsleep = 0;        
    switch (state)
    {
    case (ST_VOID):
    {
      ping_init(&pctx, m_address);
      if (pctx == nullptr)
      {
        if (m_nRecreateT < 0)
        {
          qDebug()<<"pingobj constructing failed. pinger end";
          state = ST_DESTROYING;
        }
        else
        {
          qDebug()<<"pingobj constructing failed. retrying..";
          msstepsleep = m_nRecreateT;
          state = ST_RESTROYING;
        }
      }
      else
      {
        state = ST_CREATED;
      }
      receivedcount = lostcount = 0;
      break;
    }
    case (ST_CREATED):
    {
      int result = ping_send(pctx);
      
      if (result == -1)
      {
        qDebug()<<"pingobj constructing failed. pinger end";
        state = ST_DESTROYING;
      }
      else
      {
        PINGERSTATE pingerstate = result == PSI_SENDFAIL || result == PSI_RECVPROTOFAIL ? PS_PING_OFF :
                                  result == PSI_RECVFAIL ? PS_PING_ON_PONG_OFF : PS_PING_ON_PONG_ON;
        emit ping_each(pingerstate);
        if (pingerstate != last_pingerstate)
        {
          last_pingerstate = pingerstate;
          emit ping_change(pingerstate);
        }
        
        msstepsleep = pingerstate == PS_PING_ON_PONG_ON ? m_nT : pingerstate == PS_PING_ON_PONG_OFF ? (m_nLostT == 0? m_nT : m_nLostT) : 
                                        m_nRecreateT;
        
        if (pingerstate == PS_PING_OFF)
        {
          qDebug()<<"ping_send error: "<<result<<"; retrying...";
          state = ST_RESTROYING;
        }
      }
      break;
    }
    case (ST_RESTROYING):
    {
      if (pctx != nullptr)
        ping_destroy(pctx);
      state = ST_VOID;
      break;
    }
    case (ST_DESTROYING):
    {
      if (pctx != nullptr)
        ping_destroy(pctx);
      state = ST_FINISH;
      break;
    }
    default:
    {
      qDebug()<<"unknown state..";
      state = ST_RESTROYING;
      break;
    }
    }
    
    if (!m_bIntervent || (m_bIntervent && state < m_state))
      m_state = state;
    
    if (msstepsleep != 0)
    {
      msleep(msstepsleep);
    }
  }
}
#endif
