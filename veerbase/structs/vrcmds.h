#ifndef VRCMDS_H
#define VRCMDS_H

#include "xchg/bscmd.h"
#include "loki/nulltype.h"
#include "loki/typelist.h"

/***************************************************************************************************/
/**************************			List of commands				********************************/

struct VRCtrlSrvMain
{
  enum    { code = 0xC0000000 };
  short   nEmitState;
  short   nEmitCount;
  short   nScale;
  short   nSignalPower;
  short   nSignalType;
  short   nSignalLength;
  short   nSignalWidth;
  short   nSignalAngle;
  short   nFilter;
  short   nASCAuto;
  short   nReserv2;
  short   nReserv3;
  enum	{	ES_NOCHANGE=0, ES_ON, ES_OFF };
  enum	{	EC_NOCHANGE=0, EC_ONCE, EC_MULTIPLY };
  enum	{	S_NOCHANGE=0, S_100, S_200, S_400, S_600, S_800 };
  enum	{	SP_NOCHANGE=0, SP_SMALL, SP_MEDIUM, SP_FULL };
  enum	{	ST_NOCHANGE=0, ST_TON, ST_MOD };
  enum	{	SL_NOCHANGE=0, SL_1, SL_2 };
  enum	{	SW_NOCHANGE=0, SW_1, SW_10 };
  enum	{	SA_NOCHANGE=0, SA_0 };
  enum	{	F_NOCHANGE=0,  F_OFF, F_RNC, F_NAKOP, F_RNCNAKOP };
  enum    {   AA_NOCHANGE=0, AA_ON, AA_OFF};
};

struct VRCtrlSrvASC
{
  enum    { code = 0xC0100000 };
  short   nTraktNum;          // 0 - 17 trakt nums
  short   nCommand;           // 0 - ?, 1 - start/change ASC, 2 - stop ASC
  short   nScale;             // 1-5
  short   nAngleVP;
  float   fSmpl;
  float   fPK;
  short   nReserv1;
  short   nReserv2;
};

struct VRCtrlSrvPing
{
  enum    { code = 0xC0E00000 };
  unsigned int nPing;    
};


// replys:
struct VRReplySrvPing
{
  enum    { code = 0xA0E00000 };
  unsigned int nPing;
};

struct VRExtraError
{
  enum    { code = 0xE0000000 };
  unsigned int    nDevice;
  unsigned int    nStage;
  int             nError;
  char            szSymbol[4];
};

typedef LOKI_TYPELIST_3(VRCtrlSrvMain, VRCtrlSrvASC, VRCtrlSrvPing) tplistTech;
typedef LOKI_TYPELIST_2(VRReplySrvPing, VRExtraError) tplistSord;

#endif // VRCMDS_H
