#include "bsqupinger.h"

#include <QDebug>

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
 
// Define the Packet Constants
// ping packet size
#define PING_PKT_S 64 
#define PORT_NO 0 // Automatic port number
#define RECV_TIMEOUT 1

// ping packet structure
struct ping_pkt
{
  struct icmphdr hdr;
  char msg[PING_PKT_S-sizeof(struct icmphdr)];
};
 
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
  
struct ping_context_t
{
  int   sockfd;
  char  ipaddr[64];
  int   msg_count;
  
  struct sockaddr_in addr;
};

static void ping_init(ping_context_t** context, const char* ip_addr)
{
  ping_context_t* ctx = new ping_context_t;
  strcpy(ctx->ipaddr, ip_addr);
  //char net_buf[NI_MAXHOST];
  ctx->sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
  
  ctx->msg_count = 0;
  
  
  struct timeval tv_out;
  tv_out.tv_sec = RECV_TIMEOUT;
  tv_out.tv_usec = 0;
  
  int ttl_val=64;
  
  // set socket options at ip to TTL and value to 64,
  // change to what you want by setting ttl_val
  if (setsockopt(ctx->sockfd, SOL_IP, IP_TTL, &ttl_val, sizeof(ttl_val)) != 0)
  {
    printf("\nSetting socket options to TTL failed!\n");
    return;
  }
  printf("\nSocket set to TTL..\n");
  
  // setting timeout of recv setting
  setsockopt(ctx->sockfd, SOL_SOCKET, SO_RCVTIMEO, (const char*)&tv_out, sizeof tv_out);
  
  
  socklen_t len;
  char buf[NI_MAXHOST], *ret_buf;
  ctx->addr.sin_family = AF_INET;
  ctx->addr.sin_port = htons(PORT_NO);
  ctx->addr.sin_addr.s_addr = inet_addr(ip_addr);
  len = sizeof(struct sockaddr_in);
  
  *context = ctx;
}

static bool ping_send(ping_context_t* ctx/*, struct sockaddr_in* ping_addr, char *ping_dom, char *ping_ip, char *rev_host*/)
{
  socklen_t addr_len;
  
  int result = 4;
  struct sockaddr_in r_addr;
  {
    struct ping_pkt pckt;
    //filling packet
    bzero(&pckt, sizeof(pckt));
     
    pckt.hdr.type = ICMP_ECHO;
    pckt.hdr.un.echo.id = getpid();
     
    int i=0;
    for (; i<sizeof(pckt.msg)-1; i++)
        pckt.msg[i] = i + '0';
    pckt.msg[i] = 0;
    pckt.hdr.un.echo.sequence = ctx->msg_count++;
    pckt.hdr.checksum = checksum(&pckt, sizeof(pckt));

    //send packet
    if (sendto(ctx->sockfd, &pckt, sizeof(pckt), 0, (struct sockaddr*) &ctx->addr, sizeof(ctx->addr)) <= 0)
    {
      printf("\nPacket Sending Failed!\n");
      result = 1;
    }
    else
    {
      //receive packet
      addr_len=sizeof(r_addr);
      if (recvfrom(ctx->sockfd, &pckt, sizeof(pckt), 0, (struct sockaddr*)&r_addr, &addr_len) <= 0 && ctx->msg_count > 1)
      {
        printf("\nPacket receive failed!\n");
        result = 2;
      }
      else
      {
        if(!(pckt.hdr.type == 69 && pckt.hdr.code==0))
        {
          printf("Error..Packet received with ICMP type %d code %d\n", pckt.hdr.type, pckt.hdr.code);
          result = 3;
        }
        else
        {
          printf("%d bytes from %s\n", PING_PKT_S, ctx->ipaddr);
          result = 0;
        }
      } 
    }
  }
  return result;
}

static void ping_destroy(ping_context_t* ctx)
{
  delete ctx;
}

BSTPinger::BSTPinger(const char* address, unsigned int msTemp, unsigned int msLostAccelerator, int msRecreate, QObject *parent) :
  QThread(parent), m_nT(msTemp), m_nLostT(msLostAccelerator), m_nRecreateT(msRecreate), m_state(ST_VOID), m_bIntervent(false)
{
  strcpy(m_szAddress, address);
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
  if (strlen(m_szAddress) < 3)
  {
    return;
  }
  
  ping_context_t*  pctx = nullptr;
  int lostcount=0, receivedcount=0;
  
  bool    bIncludeSignal = false, bExcludeSignal = false;
  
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
      ping_init(&pctx, "192.168.56.150");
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
          state = ST_CREATED;
        }
      }
//      else
//      {
//        if (ping_host_add(po, m_szAddress) == 0)
//        {
//          qDebug()<<"ping_host_add: Host %s added", m_szAddress;
//          state = ST_CREATED;
//        }
//        else
//        {
//          if (m_nRecreateT < 0)
//          {
//            L2G_1(93, "ping_host_add error: %s. pinger end", ping_get_error(po));
//            state = ST_DESTROYING;
//          }
//          else
//          {
//            L2G_1(93, "ping_host_add error: %s. retrying..", ping_get_error(po));
//            msstepsleep = m_nRecreateT;
//            state = ST_RESTROYING;
//          }
//        }
//      }
      receivedcount = lostcount = 0;
      bIncludeSignal = false;
      bExcludeSignal = false;
      break;
    }
    case (ST_CREATED):
    {
      int result = ping_send(pctx);
      if (result == 0)
      {
        bExcludeSignal = false;
        if (!bIncludeSignal)
        {
          emit pingIncluded();
          bIncludeSignal = true;
        }
        
        emit ping(0);
        
//        if (result > 0)
//        {
//          qDebug().noquote()<<QString("received from %s, count: %d", m_szAddress, result);
//          receivedcount += result;
//          lostcount = 0;
//          emit    pingReceived(receivedcount);
//          msstepsleep = m_nT;
//        }
//        else
//        {
//          L3G_1(93, "from %s destination host unreachable", m_szAddress);
//          lostcount++;
//          receivedcount = 0;
//          emit    pingLost(lostcount);
//          if (m_nLostT != 0)
//            msstepsleep = m_nLostT;
//          else
//            msstepsleep = m_nT;
//        }
        
//        {
//          pingobj_iter_t  *iter;
//          size_t bufsize = sizeof(double);
//          double latency;
//          for (iter = ping_iterator_get(po); iter != NULL; iter = ping_iterator_next(iter))
//          {
//            ping_iterator_get_info(iter, PING_INFO_LATENCY, &latency, &bufsize);
//          }
//          emit    ping(latency);
//        }
      }
//      else
//      {
//        if (m_nRecreateT < 0)
//        {
//          L2G_1(93, "ping_send error: %s. pinger end", ping_get_error(po));
//          state = ST_DESTROYING;
//        }
//        else
//        {
//          L2G_1(93, "ping_send error: %s. retrying..", ping_get_error(po));
//          msstepsleep = m_nRecreateT;
//          state = ST_RESTROYING;
//        }
//      }
      break;
    }
    case (ST_RESTROYING):
    {
      if (pctx != nullptr)
        ping_destroy(pctx);
      
      if (!bExcludeSignal)
      {
        emit pingExcluded();
        bExcludeSignal = true;
      }
      state = ST_VOID;
      break;
    }
    case (ST_DESTROYING):
    {
      if (pctx != nullptr)
        ping_destroy(pctx);
      
      if (!bExcludeSignal)
      {
        emit pingExcluded();
        bExcludeSignal = true;
      }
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
