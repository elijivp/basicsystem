#include <QApplication>

#include "bsqwidget.h"
#include "somemaths.h"

#include "xchg/BSMemory.h"
#include "waker/BSqWakers.h"

#include "slowtcp/BSPrec.h"
#include "slowtcp/BSqHalfDataHandler.h"
#include "slowtcp/BSqDplxTCP.h"
#include "cmdhdl/BSqHalfCmdHandler.h"

#include "statemachine/BSqMachine.h"
/*
class S {
  int x = 0;
  void f() {
    int i = 0;
    auto l1 = [=]{ use(i, x); }; // captures a copy of i and a copy of the this pointer
    i = 1; x = 1; l1(); // calls use(0,1), as if i by copy and x by reference
    auto l2 = [i, this]{ use(i, x); }; // same as above, made explicit
    i = 2; x = 2; l2(); // calls use(1,2), as if i by copy and x by reference
    auto l3 = [&]{ use(i, x); }; // captures i by reference and a copy of the this pointer
    i = 3; x = 2; l3(); // calls use(3,2), as if i and x are both by reference
    auto l4 = [i, *this]{ use(i, x); }; // makes a copy of *this, including a copy of x
    i = 4; x = 4; l4(); // calls use(3,2), as if i and x are both by copy
  }
};
*/

int main(int argc, char *argv[])
{
  QApplication a(argc, argv);

  BSTHalfCmdHandler line_cmd(BSTHalfCmdHandler::HCH_SENDER, 45988, 500);
  line_cmd.bslog.log_name = "CMD";
  BSWakerOnOff wake_lineup_cmd;
  line_cmd.setWakerOnConnect(&wake_lineup_cmd);
  line_cmd.bslog.setlev3();
  ////////////////////////////////
  PRec* pPrec = PRec::createPRec_const(1000*sizeof(float), NULL);
  static char             d2s_buffer_main[4096];
  BSMemory1BufNoSync      d2s_pmem_main(d2s_buffer_main);
  
  pPrec->pmem = &d2s_pmem_main;
  BSWakerShort                d2s_waker_main;
  d2s_waker_main.setUserData(1, new BSUOD_MEM(&d2s_pmem_main));
  BSTHalfDataHandler          line_main(new BSDplxTCP,
                                          BSTHalfDataHandler::HCH_RECEIVER, 22040, 500,
                                          pPrec, &d2s_waker_main);
  line_main.setSocketOptions(4096, 2000, 300);
  BSWakerOnOff wake_lineup_data;
  line_main.setWakerOnConnect(&wake_lineup_data);
  line_main.bslog.setlev1();
  
  ////////////////////////////////
  
  SomeMaths sm;
  QThread   thr_for_sm;
  sm.moveToThread(&thr_for_sm);
  thr_for_sm.start();
  
  ////////////////////////////////
  
  MainWindow w;
  w.show();
  QObject::connect(&wake_lineup_data, SIGNAL(sigon()), &w, SIGNAL(st_connected()), Qt::QueuedConnection);
  QObject::connect(&wake_lineup_data, SIGNAL(sigoff()), &w, SIGNAL(st_disconnected()), Qt::QueuedConnection);
  
//  QObject::connect(&d2s_waker_main, SIGNAL(sigwake()), &w, SLOT(slt_updated()), Qt::QueuedConnection);
  QObject::connect(&d2s_waker_main, SIGNAL(sigwake()), &sm, SLOT(dataReady()), Qt::QueuedConnection);
  QObject::connect(&sm, SIGNAL(st_calculated()), &w, SLOT(slt_updated()), Qt::QueuedConnection);
  
  QObject::connect(&a, SIGNAL(lastWindowClosed()), &thr_for_sm, SLOT(quit()));
  
  line_main.start();
  line_cmd.start();
  int result = a.exec();
  
  std::array<BSTHandler*, 2> waitArr{ &line_main, &line_cmd };
  for (auto& wa: waitArr)
      wa->terminate();
  for (auto& wa: waitArr)
      wa->wait(500 + 50);

  return result;
}
