#ifndef SOMEMATHS_H
#define SOMEMATHS_H

#include <QObject>

class SomeMaths : public QObject
{
  Q_OBJECT
public:
  explicit SomeMaths(QObject *parent = nullptr);
signals:
  void     st_calculated();
public slots:
  void     dataReady();
};

#endif // SOMEMATHS_H
