#include "bsqfeedback.h"

//class BSFeedbackOnOff: public BSFeedback
//{
//  Q_OBJECT
//public:
//  BSFeedbackOnOff(QObject* parent=nullptr);
//  void    turn(bool v){ this->blockSignals(v); }
//  bool    enabled() const { return !this->signalsBlocked(); }
//  bool    disabled() const { return this->signalsBlocked(); }
//public slots:
//  void    setEnabled(bool);
//  void    setDisabled(bool);
//};


BSFeedback::BSFeedback(QObject* parent): QObject(parent)
{
}

BSFeedback::~BSFeedback()
{
}

BSFeedbackCarried::BSFeedbackCarried(BSFeedback* u, QObject* parent): BSFeedback(parent), m_u(u), m_dontloadcarried(false)
{
}
BSFeedbackCarried::BSFeedbackCarried(BSFeedback* u, bool dontLoadCarriedExplicit, QObject* parent): BSFeedback(parent), m_u(u), m_dontloadcarried(dontLoadCarriedExplicit)
{
}

BSFeedbackSet::BSFeedbackSet(BSFeedback* u1, BSFeedback* u2, QObject* parent):
                      BSFeedback(parent), m_self_blockeable(false), m_dontloadcarried(false)
{
  m_u[0] = u1;
  m_u[1] = u2;
}

BSFeedbackSet::BSFeedbackSet(BSFeedback* u1, BSFeedback* u2, bool dontLoadCarriedExplicit, QObject* parent): 
                      BSFeedback(parent), m_self_blockeable(false), m_dontloadcarried(dontLoadCarriedExplicit)
{
  m_u[0] = u1;
  m_u[1] = u2;
}
//BSFeedbackOnOff::BSFeedbackOnOff(QObject* parent): BSFeedback(parent)
//{
//}

//void BSFeedbackOnOff::setEnabled(bool v){  turn(v);  }
//void BSFeedbackOnOff::setDisabled(bool v){ turn(!v); }
