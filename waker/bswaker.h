#ifndef BSWAKER_H
#define BSWAKER_H

class BSWaker
{
public:
  virtual bool    wait(int ms, int* pcode)=0;
  virtual void    wake(int code, int count=1)=0;
};

class BSWakerEmpty: public BSWaker
{
public:
  virtual bool    wait(int, int*){ return false; }
  virtual void    wake(int, int=1){}
};

#endif // BSWAKER_H
