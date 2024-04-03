#include "bstimers.h"

BSTimer::BSTimer(int interval, QObject* parent): QObject(parent), ctr_starts(0)
{
  intimer = new QTimer(parent);
  intimer->setSingleShot(true);
  intimer->setInterval(interval);
  
  QObject::connect(intimer, &QTimer::timeout, this, &BSTimer::_timed_out);
}

void BSTimer::start()
{
  if (intimer->isActive())
    ctr_starts = 2;
  else
  {
    ctr_starts = 1;
    intimer->start();
  }
}

void BSTimer::stop()
{
  intimer->stop();
  ctr_starts = 0;
}

void BSTimer::_timed_out()
{
  if (ctr_starts == 0)
    return;
  
  ctr_starts -= 1;
  if (ctr_starts > 0)
    intimer->start();
  emit this->timeout(ctr_starts == 0);
}
