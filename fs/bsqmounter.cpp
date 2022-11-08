#include "bsqmounter.h"

#include <QProcess>
#include <QMutex>

#include "../ez/bslockholder.h"

#include <stdio.h>

#include <QDebug>
typedef BSLockHolder<unsigned int, QMutex, 3> slockholder_t;
typedef slockholder_t::reference_type slock_t;


static  slockholder_t g_globalLocker;

class BSMounter_impl
{
public:
  char  mountPath[PATH_MAX];
  int local_mounted;
  int clients;
private:
  char  tempBuffer[PATH_MAX];
public:
  char* local_catMountPathTo(const char* base);
  
  slock_t *sp;
};

char*  BSMounter_impl::local_catMountPathTo(const char* base)
{
  strcpy(tempBuffer, base);
  strcat(tempBuffer, mountPath);
  return tempBuffer;
}

BSMounter::BSMounter(const char *mount_to_dir/*, QObject *parent*/)// : QObject(parent)
{
  pImpl = new BSMounter_impl;
  strcpy(pImpl->mountPath, mount_to_dir);
  pImpl->sp = g_globalLocker.aquire(mount_to_dir);
  
  pImpl->local_mounted = 0;
}

BSMounter::~BSMounter()
{
}

bool  BSMounter::isMounted() const
{ 
  return pImpl->local_mounted == 1;
}

void          BSMounter::getFSInfo(unsigned long* total, unsigned long* used)
{
  *total = 0;
  *used = 0;
  
  if (pImpl->local_mounted == 1)
  {
    QProcess  getStat;
    getStat.start(pImpl->local_catMountPathTo("df --block-size=1024 "));
    getStat.waitForFinished(3000);
    
    QString output = getStat.readAllStandardOutput();
    QStringList split = output.split('\n');
    if (split.count() != 3) return;
qDebug()<<"ALLO: "<<split[1];
    split = split[1].split(' ');
    unsigned long* nums[] = { total, used, NULL };
    unsigned int   numidx=0;
    for (unsigned int i=1; i<split.count(); i++)
      if (split[i].length() > 2)
      {
        *nums[numidx] = split[i].toLong();
        numidx++;
        if (nums[numidx] == NULL)
          break;
      }
qDebug()<<"ALLO: "<<*total<<*used;
  }
}

unsigned long BSMounter::getFileSize(const char *filename)
{
  if (pImpl->local_mounted == 1)
  {
    QProcess  getStat;
    char* _tmp = pImpl->local_catMountPathTo("du -b ");
    strcat(_tmp, "/");
    strcat(_tmp, filename);
    getStat.start(_tmp);
    if (getStat.waitForFinished(2000) == false)
      return 0;
    
    QString output = getStat.readAllStandardOutput();
    for (int i=0; i<output.length(); i++)
      if (!output[i].isDigit())
      {
        output = output.left(i);
        break;
      }
    return output.toLong() / 1024;
  }
  return 0;
}

const char *BSMounter::getMountPath() const
{
  return pImpl->mountPath;
}

//#include <QDebug>

BSMounterDisk::BSMounterDisk(const char* mount_to_dir): BSMounter (mount_to_dir)
{
}

int BSMounterDisk::mount()
{
  if (pImpl->local_mounted) return 0;
  
  int result = FSERR_NONE;
  pImpl->sp->mtx.lock();
  if (pImpl->sp->value > 0 && pImpl->local_mounted == 0)
  {
    pImpl->sp->value++;
    pImpl->local_mounted = 1;
  }
  else if (pImpl->sp->value == 0)
  {
//    QString mntcmd = QString("findmnt -n %1 >/dev/null ; if [ $? == 1 ] ; then mount %1 ; fi").arg(pImpl->mountPath);
//    QString mntcmd = QString("findmnt -n %1 ; if [ $? == 1 ] ; then mount %1 ; else exit 0 ; fi").arg(pImpl->mountPath);
//    QString mntcmd = QString("findmnt -n %1").arg(pImpl->mountPath);
//    QString mntcmd = QString("/bin/bash -c 'findmnt -n %1 ; if [ $? == 1 ] ; then mount %1 ; else exit 0 ; fi'").arg(pImpl->mountPath);
//    QString mntcmd = QString("findmnt -n %1 ; if [ $? == 1 ] ; then mount %1 ; else exit 0 ; fi").arg(pImpl->mountPath);
//    int execresult = QProcess::execute(mntcmd);
//    qDebug()<<mntcmd<<" ||| "<<execresult;
//    execresult = 1;
//    int execresult = QProcess::execute(pImpl->local_catMountPathTo("mount "));
//     qDebug()<<"Executrix MOUNT"<<pImpl->mountPath<<"; code = "<<execresult;
    
    int execresult = QProcess::execute(pImpl->local_catMountPathTo("findmnt -n "));
    if (execresult == 1)
    {
      execresult = QProcess::execute(pImpl->local_catMountPathTo("mount "));
    }
    
    if (execresult == 1)
      result = FSERR_MOUNT_NODEVNOROOT;
    else if (execresult != 0) // && execresult != 32)
      result = FSERR_MOUNT_OTHER;
    else
    {
      pImpl->sp->value++;
      pImpl->local_mounted = 1;
    }
  }
  pImpl->sp->mtx.unlock();
  //  qDebug()<<"Memount";
  return result;
}

int BSMounterDisk::umount(bool forced)
{
  if (pImpl->local_mounted || forced)
  {
    pImpl->sp->mtx.lock();
    if (forced || (pImpl->sp->value == 1 && pImpl->local_mounted))
    {
      //  qDebug()<<"Executrix umount "<<pImpl->mountPath;
      /*int execresult = */QProcess::execute(pImpl->local_catMountPathTo("umount "));
      pImpl->sp->value--;
    }
    else if (pImpl->sp->value > 1)
      pImpl->sp->value--;
    pImpl->local_mounted = 0;
    
    pImpl->sp->mtx.unlock();
    //  qDebug()<<"---umount";
  }
  return 0;
}



/**************************************
 * 
 * 
*/


BSMounterEmpty::BSMounterEmpty(const char* mount_to_dir): BSMounter (mount_to_dir)
{
  pImpl->local_mounted = 1;
}

int BSMounterEmpty::mount()
{
  return 0;
}

int BSMounterEmpty::umount(bool)
{
  return 0;
}


/******************************************************************************************************/
/******************************************************************************************************/
/******************************************************************************************************/
/******************************************************************************************************/
/******************************************************************************************************/


class BSFSWorker_impl
{
public:
  char  activeFileName[PATH_MAX];
  char* activeFileNameOffset;
  char  activeFileMode[10];
  FILE* activeFile;
  BSMounter*  pMounter;
public:
  int local_onmounted_fileOpen();
  void  local_onmounted_fileClose();
};

BSFSWorker::BSFSWorker(BSMounter *pMounter)
{ 
  pImpl = new BSFSWorker_impl;
  pImpl->activeFileName[0] = '\0';
  pImpl->activeFileNameOffset = 0;
  pImpl->activeFile = NULL;
  pImpl->pMounter = pMounter;
  strcpy(pImpl->activeFileMode, "r+");
}

int BSFSWorker::fileNext(const char *fname, const char *fmode, bool domount)
{
  if (pImpl->pMounter->isMounted())
    pImpl->local_onmounted_fileClose();
  else
  {
    pImpl->activeFile = NULL;
    if (domount)
    {
      int result = pImpl->pMounter->mount();
//      if (result != FSERR_NONE) return result;
    }
    else
      return FSERR_FILE_NOTMOUNTED;
  }
  
  {
    strcpy(pImpl->activeFileName, pImpl->pMounter->getMountPath());
    int offset = strlen(pImpl->activeFileName);
    pImpl->activeFileName[offset++] = '/';
    pImpl->activeFileNameOffset = &pImpl->activeFileName[offset];
    strcpy(pImpl->activeFileNameOffset, fname);
  }
  
  strcpy(pImpl->activeFileMode, fmode);
  
  return pImpl->local_onmounted_fileOpen();
}
bool  BSFSWorker::fileAvailable() const { return pImpl->activeFile != NULL;  }
bool  BSFSWorker::fileWrite(const void* data, unsigned long datasize){  size_t s = fwrite(data, 1, datasize, pImpl->activeFile);  return s == datasize; }
bool  BSFSWorker::fileRead(void *data, unsigned long datasize){  size_t s = fread(data, 1, datasize, pImpl->activeFile); return s == datasize; }

void  BSFSWorker::fileFlush(){ fflush(pImpl->activeFile); }
void  BSFSWorker::fileClose(){ if (pImpl->pMounter->isMounted()) pImpl->local_onmounted_fileClose(); }

unsigned long BSFSWorker::fileGetSize(){ if (pImpl->pMounter->isMounted() && pImpl->activeFileNameOffset)  return pImpl->pMounter->getFileSize(pImpl->activeFileNameOffset); return 0; }


int BSFSWorker_impl::local_onmounted_fileOpen()
{
  if (activeFileName[0] != '\0')
  {
    activeFile = fopen(activeFileName, activeFileMode);
    if (activeFile == NULL)
      return FSERR_FILE_NOTOPEN;
  }
  return FSERR_NONE;
}
void  BSFSWorker_impl::local_onmounted_fileClose()
{
  if (activeFile)
  {
    fclose(activeFile);
    activeFile = 0;
    activeFileName[0] = '\0';
    activeFileNameOffset = 0;
  }
}
