#ifndef VRDEFOK_H
#define VRDEFOK_H

#include "VRdefUnify.h"

struct VROutputMetaDataOK: public HSSync
{
  unsigned int    nState;
  short           nLinkG1;
  short           nLinkR1;
  short           nLinkG2;
  short           nLinkR2;
  short           nLinkG3;
  short           nLinkR3;
  unsigned int    bitStateG1[2];
  unsigned int    bitStateR1[2];
  unsigned int    bitStateG2[2];
  unsigned int    bitStateR2[2];
  unsigned int    bitStateG3[2];
  unsigned int    bitStateR3[2];
  
  enum { ST_BLOCKEDBYEMIT=0, ST_METAONLY, ST_FULL };
};

struct VROutputDataOK
{
  float           fNoise[DIMM_PKS];
};

struct VROutputOK: public VROutputMetaDataOK, public VROutputDataOK
{
};

#endif // VRDEFOK_H
