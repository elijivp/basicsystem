#ifndef VRDEFASC_H
#define VRDEFASC_H

struct VRTarget
{
  short   bUpdated;
  short   hReserv;
  short   bActive;
  short   hAuthor;
  short   bDetectedNow;
  short   hCountSkip;
  unsigned int    nCountFind;
  unsigned int    nCountFind100ms;
  float   fCoordSmpl;
  float   fCoordDistance;         // reserved now, dont use!
  float   fCoordPK;
  float   fCoordAngle;            // reserved now, dont use!
  float   fSNR;
  float   fCoordSpeedRad;
  float   fCoordSpeedTan;
  float   fAgressy;
  float   fVolCenter;             // reserved
  float   fVolLeft;               // reserved
  float   fVolRight;              // reserved
  short   hCrossTarget;           // reserved
  short   hCrossCoeff;
  float   fCoordSmplEx1;
  float   fCoordPKEx1;
  float   fReserv;
};

#endif // VRDEFASC_H
