#ifndef BSCMD_H
#define BSCMD_H

#if !defined MAXCMDLEN
#error("MAXCMDLEN (for cmd exchange) is not defined")
#endif

#include <memory.h>

struct cmd_t
{
  char buffer[MAXCMDLEN];
  cmd_t(){}
  ~cmd_t(){}
  cmd_t(const cmd_t& c){ memcpy(buffer, c.buffer, MAXCMDLEN); }
  cmd_t& operator=(const cmd_t& c){ memcpy(buffer, c.buffer, MAXCMDLEN); return *this; }
};

#define MERGE_CMD(buffer, cmdstrct, exstrct)  { \
                                                memcpy(buffer, &cmdstrct, sizeof(cmdstrct)); \
                                                memcpy(buffer+sizeof(cmdstrct), &exstrct, sizeof(exstrct)); \
                                              }

#define	FILL_RQSTBASE(buff, Code)             *(int*)(buff) = (int)Code;


inline char*  cmd_prepare(cmd_t& cmd, int code)
{
  *(int*)cmd.buffer = code;
  return cmd.buffer + sizeof(int);
}

inline char*  cmd_prepare(cmd_t& cmd, int code, int num2snd)
{
  *(int*)cmd.buffer = code;
  *(int*)(cmd.buffer + sizeof(int)) = num2snd;
  return cmd.buffer + sizeof(int)*2;
}

#ifndef _BS_NOTEMPLATES
template <class T>
void  cmd_fill(cmd_t& cmd, int code, const T& value)
{
  *(int*)cmd.buffer = code;
  memcpy(cmd.buffer + sizeof(int), &value, sizeof(T));
}
template <class T>
void  cmd_fill(cmd_t& cmd, int code, int numstub, const T& value)
{
  *(int*)cmd.buffer = code;
  *(int*)(cmd.buffer + sizeof(int)) = numstub;
  memcpy(cmd.buffer + sizeof(int)*2, &value, sizeof(T));
}
#endif

#endif // BSCMDS_H
