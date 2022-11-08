#ifndef VRDEF_H
#define VRDEF_H

#include "VRdefUnify.h"
#include "VRdefASC.h"
#include "VRcmds.h"

typedef VRCtrlSrvMain   VRMainParams;

struct VROutputMetaData: public HSSync
{
  unsigned int    nARset;
  unsigned int    bTechn;
  VRMainParams    vmpProcParams;
  float           fCourse;
  float           fCoeffU;
  float           fCoeffA;
  unsigned int    nSmplsBlock;
  unsigned int    nSmplsOffset;  
  short           bAutoSearch;
  short           hReserv;
};

struct VROutputDataASC
{
  VRTarget        target[18];
};

struct VROutputDataMVO
{
  float   fData[DIMM_PKS][DIMM_SMPLS];
};

struct VROutputData: public VROutputDataASC, public VROutputDataMVO
{
};

struct VROutput: public VROutputMetaData, public VROutputData
{
};

#endif // VRDEF_H
