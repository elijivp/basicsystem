#ifndef BSTIMERS_H
#define BSTIMERS_H

#include <QTimer>

class BSTimer: public QObject
{
  Q_OBJECT
  class QTimer*   intimer;
  int     ctr_starts;
public:
  BSTimer(int interval, QObject* parent);
public slots:
  void    start();
  void    stop();
signals:
  void    timeout(bool final);
private slots:
  void    _timed_out();
};


#endif // BSTIMERS_H
