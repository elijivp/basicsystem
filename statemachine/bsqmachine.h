#ifndef BSQMACHINE_H
#define BSQMACHINE_H

#include "BSStandardMachines.h"
#include <QStateMachine>
#include <QState>
#include <QFinalState>

template <typename T>
class BSMachineTraits
{
public:
  enum {  STATES_COUNT=0 };
};

template <typename T, int SC>
class BSMachineBase
{
public:
  enum  { STATES_COUNT = SC };
protected:
  QStateMachine   m_sm;
  QState*         m_states[STATES_COUNT-1];
  QFinalState*    m_finished;
public:
  BSMachineBase()
  {
    for (int i=0; i<STATES_COUNT-1; i++)
    {
      m_states[i] = new QState;
      m_sm.addState(m_states[i]);
    }
    m_finished = new QFinalState;
    m_sm.setInitialState(m_states[0]);
  }
  ~BSMachineBase()
  {
    for (int i=0; i<STATES_COUNT-1; i++)
      delete m_states[i];
    delete m_finished;
  }
  QFinalState*  st_FINISHED(){    return m_finished;  }
  const QFinalState*  st_FINISHED() const {    return m_finished;  }
  void  start(){    m_sm.start();  }
  void  stop(){    m_sm.stop();  }
};


#define BS_ST_GENERATOR(Type, State)  QState*         st_##State(){ return m_states[Type##_##State]; } \
                                      const QState*   st_##State() const { return m_states[Type##_##State]; }


////////////////////////  Merged machines

class BSMachineMERGED_SIMPLE: public BSMachineBase<BSMachineMERGED_SIMPLE, _M_SIM_COUNT>
{
public:
  BS_ST_GENERATOR(M_SIM, WORK_IDLE)  BS_ST_GENERATOR(M_SIM, WORK_EXEC)  BS_ST_GENERATOR(M_SIM, WORK_RELEASE)  BS_ST_GENERATOR(M_SIM, DISABLED)
};

class BSMachineMERGED_CLIENT: public BSMachineBase<BSMachineMERGED_CLIENT, _M_CLI_COUNT>
{
public:
  BS_ST_GENERATOR(M_CLI, EMPTY)  BS_ST_GENERATOR(M_CLI, CONNECT)  BS_ST_GENERATOR(M_CLI, WORK_IDLE) BS_ST_GENERATOR(M_CLI, WORK_EXEC)  BS_ST_GENERATOR(M_CLI, WORK_RELEASE)  BS_ST_GENERATOR(M_CLI, DISABLED)
};

class BSMachineMERGED_SERVER: public BSMachineBase<BSMachineMERGED_SERVER, _M_SRV_COUNT>
{
public:
  BS_ST_GENERATOR(M_SRV, EMPTY)  BS_ST_GENERATOR(M_SRV, WAIT)  BS_ST_GENERATOR(M_SRV, WORK_IDLE) BS_ST_GENERATOR(M_SRV, WORK_EXEC)  BS_ST_GENERATOR(M_SRV, WORK_RELEASE)  BS_ST_GENERATOR(M_SRV, DISABLED)
};

////////////////////////  MVC machines

class BSMachineMVC_SIMPLE: public BSMachineBase<BSMachineMVC_SIMPLE, _MVC_SIM_COUNT>
{
public:
  BS_ST_GENERATOR(MVC_SIM, EMPTY) BS_ST_GENERATOR(MVC_SIM, UPDATING)  BS_ST_GENERATOR(MVC_SIM, UPDATED)  BS_ST_GENERATOR(MVC_SIM, RELEASE)  BS_ST_GENERATOR(MVC_SIM, DISABLED)
};

class BSMachineMVC_EXTERN: public BSMachineBase<BSMachineMVC_EXTERN, _MVC_EXT_COUNT>
{
public:
  BS_ST_GENERATOR(MVC_EXT, EMPTY) BS_ST_GENERATOR(MVC_EXT, CONNECT) BS_ST_GENERATOR(MVC_EXT, UPDATING)  BS_ST_GENERATOR(MVC_EXT, UPDATED)  BS_ST_GENERATOR(MVC_EXT, RELEASE)  BS_ST_GENERATOR(MVC_EXT, RELEASECONNECT)  BS_ST_GENERATOR(MVC_EXT, DISABLED)
};

#endif // BSQMACHINE_H
