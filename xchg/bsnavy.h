#ifndef BSNAVY_H
#define BSNAVY_H

typedef unsigned int navychg_t;

struct	BSNavy
{
  float		fSoundVelocity;
  int     	tsUTCsec;
  int     	tsUTCnsec;
  float		fCourseGrad;
  float		fCourseRad;
  float		fAngleRazvL;
  float		fAngleRazvR;
  float		fVelocity;
  float		fLatitude;
  float		fLongitude;
  float		fCareen;
  float		fDifferent;	
  
  short		nQualityCCD;
  short		nQualityLL;
  unsigned char	cSputniks;
  unsigned char	cForce;
  short		nReserv;
  //	int			dtvCCD;
  //	int			dtvLL;
  //	enum		DTV{DTV_UNKNOWN = -1, DTV_NOW=0, DTV_1SEC=1000, DTV_2SEC=2000, DTV_3SEC=3000, DTV_LATE=0xFFFFFFFF};
};

#define NAVY_NONE			(navychg_t)0x00000000
#define NAVY_ALL			(navychg_t)0x00000EFF

#define	NAVY_SOUNDVELOCITY	(navychg_t)0x00000001
#define	NAVY_UTC			(navychg_t)0x00000002
#define	NAVY_COURCE			(navychg_t)0x00000004
#define	NAVY_ANGLERAZVL		(navychg_t)0x00000008
#define	NAVY_ANGLERAZVR		(navychg_t)0x0000000F
#define	NAVY_VELOCITY		(navychg_t)0x00000010
#define	NAVY_LATITUDE		(navychg_t)0x00000020
#define	NAVY_LONGITUDE		(navychg_t)0x00000040
#define	NAVY_CAREEN			(navychg_t)0x00000080
#define	NAVY_DIFFERENT		(navychg_t)0x000000F0
#define	NAVY_QUALITYCCD		(navychg_t)0x00000100
#define	NAVY_QUALITYLL		(navychg_t)0x00000200
#define NAVY_SPUTNIKS		(navychg_t)0x00000400
#define NAVY_FORCE			(navychg_t)0x00000800


#endif // BSNAVY_H
