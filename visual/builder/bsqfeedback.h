#ifndef BSQFEEDBACK_H
#define BSQFEEDBACK_H

#include "bsqbuilder.h"

class BSFeedback: public QObject, public IBSFeedback
{
  Q_OBJECT
public:
  BSFeedback(QObject* parent=nullptr);
public:
  virtual         ~BSFeedback();
  virtual void    block(bool b){ this->blockSignals(b); }
  virtual bool    blocked() const { return this->signalsBlocked(); }
  virtual void    onValueLoad(){ emit valueUpdated(false); }
  virtual void    onValueUpdate(const bhbkey_t&){ emit valueUpdated(true); }
signals:
  void      valueUpdated(bool regular);
};

class BSFeedbackCarried: public BSFeedback
{
  BSFeedback*   m_u;
  bool          m_dontloadcarried;    // false by default
public:
  BSFeedbackCarried(BSFeedback* u, QObject* parent=nullptr);
  BSFeedbackCarried(BSFeedback* u, bool dontLoadCarriedExplicit, QObject* parent=nullptr);
  BSFeedback*        carried(){ return m_u; }
  const BSFeedback*  carried() const { return m_u; }
public:
  virtual void    block(bool b){ BSFeedback::block(b); m_u->block(b); }
  virtual bool    blocked() const { return BSFeedback::blocked() && m_u->blocked(); }
  virtual void    onValueLoad(){  BSFeedback::onValueLoad();  if (m_dontloadcarried == false) m_u->onValueLoad();   }
  virtual void    onValueUpdate(const bhbkey_t& key){ BSFeedback::onValueUpdate(key); m_u->onValueUpdate(key); }
};

class BSFeedbackSet: public BSFeedback
{
  BSFeedback*  m_u[2];
  bool        m_self_blockeable;    // false by default
  bool        m_dontloadcarried;    // false by default
public:
  BSFeedbackSet(BSFeedback* u1, BSFeedback* u2, QObject* parent=nullptr);
  BSFeedbackSet(BSFeedback* u1, BSFeedback* u2, bool dontLoadCarriedExplicit, QObject* parent=nullptr);
  BSFeedback*         item(int idx){ return m_u[idx]; }
  const BSFeedback*   item(int idx) const { return m_u[idx]; }
  void                setSelfBlockeable(bool s){ m_self_blockeable = s; }
  bool                selfBlockeable() const { return m_self_blockeable; }
public:
  virtual void    block(bool b){ if (m_self_blockeable) BSFeedback::block(b); for (int i=0; i<2; i++) m_u[i]->block(b); }
  virtual bool    blocked() const { bool b = BSFeedback::blocked();  for (int i=0; i<2; i++) b &= m_u[i]->blocked(); return b; }
  virtual void    onValueLoad(){  BSFeedback::onValueLoad();  if (m_dontloadcarried == false) for (int i=0; i<2; i++)  m_u[i]->onValueLoad();   }
  virtual void    onValueUpdate(const bhbkey_t& key){ BSFeedback::onValueUpdate(key); for (int i=0; i<2; i++)  m_u[i]->onValueUpdate(key); }
};


class BSFeedbackTimed: public BSFeedback
{
  Q_OBJECT
  class QTimer* tm;
public:
  BSFeedbackTimed(int interval, QObject* parent=nullptr);
public:
  virtual void    onValueUpdate(const bhbkey_t&);
private slots:
  void      slt_timeout();
};


#endif // BSQFEEDBACK_H
