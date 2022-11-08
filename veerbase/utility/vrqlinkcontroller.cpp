#include "VRqLinkController.h"

#include <QTimer>

VRTLinkController::VRTLinkController(QObject *parent) :
  QThread(parent), stateping(0), statecmdh(0)
{
}

void VRTLinkController::run()
{
  QTimer* timer = new QTimer();
  timer->moveToThread(this);
  connect(timer, SIGNAL(timeout()), this, SLOT(timeout()), Qt::QueuedConnection);
  timer->start(2000);
  exec();
}

void VRTLinkController::pingIncluded()
{
}

void VRTLinkController::pingExcluded()
{
  stateping = 0;
}

void VRTLinkController::pingReceived(double val)
{
  if (val >= 0)
    stateping = 1;
  else
    stateping = 2;
}

void VRTLinkController::cmdhIncluded()
{
}

void VRTLinkController::cmdhExcluded()
{
  statecmdh = 2;
}

void VRTLinkController::cmdhReceived(VRReplySrvPing)
{
  statecmdh = 1;
}

void VRTLinkController::timeout()
{
  emit    drawstate( (statecmdh<<4) | stateping);
  if (statecmdh)
    statecmdh=2;
}
