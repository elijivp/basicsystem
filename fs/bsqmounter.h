#ifndef BSQMOUNTER_H
#define BSQMOUNTER_H

//#include <QObject>
#include "bsmounterbase.h"

class BSMounter_impl;
class BSMounter
{
protected:
  BSMounter_impl*  pImpl;
public:
  explicit      BSMounter(const char* mount_to_dir);
  virtual ~BSMounter();
  bool          isMounted()const;
public:
  virtual int   mount()=0;
  virtual int   umount(bool forced)=0;
public:
  void  getFSInfo(unsigned long* total, unsigned long* used);
  unsigned long getFileSize(const char* filename);
  const char*   getMountPath() const;
};


class BSMounterDisk: public BSMounter
{
public:
  explicit      BSMounterDisk(const char* mount_to_dir);
public:
  virtual int   mount();
  virtual int   umount(bool forced);
};

class BSMounterEmpty: public BSMounter
{
public:
  explicit      BSMounterEmpty(const char* mount_to_dir);
public:
  virtual int   mount();
  virtual int   umount(bool forced);
};

/********************************************************************/

#define FSERR_FILE_NOTMOUNTED  22
#define FSERR_FILE_NOTOPEN 23
#define FSERR_FILE_INTERNAL  24

class BSFSWorker_impl;
class BSFSWorker
{
  BSFSWorker_impl*  pImpl;
public:
  BSFSWorker(BSMounter* pMounter);
public:
  int   fileNext(const char* fname, const char* fmode, bool domount=false);
  bool  fileAvailable() const;
  bool  fileWrite(const void* data, unsigned long datasize);
  bool  fileRead(void* data, unsigned long datasize);

  void  fileFlush();
  void  fileClose();
public:
  unsigned long fileGetSize();
};

#endif // BSQMOUNTER_H
