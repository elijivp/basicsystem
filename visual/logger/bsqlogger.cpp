#include "BSqLogger.h"
#include <QDateTime>
#include <QTime>

#include <QDebug>

template <LGORDER qlv>
struct LoggerDataTraits {  enum {  COLUMNS = 1, CTR_POS=-1, LOG_POS=0, TIME_POS=-1, USER_POS=-1 }; };

template <> struct LoggerDataTraits<LGO_L>    {  enum {  COLUMNS = 1, CTR_POS =-1, TIME_POS =-1, LOG_POS = 0, USER_POS =-1 }; };
template <> struct LoggerDataTraits<LGO_CL>   {  enum {  COLUMNS = 2, CTR_POS = 0, TIME_POS =-1, LOG_POS = 1, USER_POS =-1 }; };
template <> struct LoggerDataTraits<LGO_TL>   {  enum {  COLUMNS = 2, CTR_POS =-1, TIME_POS = 0, LOG_POS = 1, USER_POS =-1 }; };
template <> struct LoggerDataTraits<LGO_LT>   {  enum {  COLUMNS = 2, CTR_POS =-1, TIME_POS = 1, LOG_POS = 0, USER_POS =-1 }; };
template <> struct LoggerDataTraits<LGO_CTL>  {  enum {  COLUMNS = 3, CTR_POS = 0, TIME_POS = 1, LOG_POS = 2, USER_POS =-1 }; };
template <> struct LoggerDataTraits<LGO_CLT>  {  enum {  COLUMNS = 3, CTR_POS = 0, TIME_POS = 2, LOG_POS = 1, USER_POS =-1 }; };

template <> struct LoggerDataTraits<LGO_LU>   {  enum {  COLUMNS = 2, CTR_POS =-1, TIME_POS =-1, LOG_POS = 0, USER_POS = 1 }; };
template <> struct LoggerDataTraits<LGO_UL>   {  enum {  COLUMNS = 2, CTR_POS =-1, TIME_POS =-1, LOG_POS = 1, USER_POS = 0 }; };
template <> struct LoggerDataTraits<LGO_CLU>  {  enum {  COLUMNS = 3, CTR_POS = 0, TIME_POS =-1, LOG_POS = 1, USER_POS = 2 }; };
template <> struct LoggerDataTraits<LGO_CUL>  {  enum {  COLUMNS = 3, CTR_POS = 0, TIME_POS =-1, LOG_POS = 2, USER_POS = 1 }; };

template <> struct LoggerDataTraits<LGO_TLU>  {  enum {  COLUMNS = 3, CTR_POS =-1, TIME_POS = 0, LOG_POS = 1, USER_POS = 2 }; };
template <> struct LoggerDataTraits<LGO_TUL>  {  enum {  COLUMNS = 3, CTR_POS =-1, TIME_POS = 0, LOG_POS = 2, USER_POS = 1 }; };
template <> struct LoggerDataTraits<LGO_LTU>  {  enum {  COLUMNS = 3, CTR_POS =-1, TIME_POS = 1, LOG_POS = 0, USER_POS = 2 }; };
template <> struct LoggerDataTraits<LGO_LUT>  {  enum {  COLUMNS = 3, CTR_POS =-1, TIME_POS = 2, LOG_POS = 0, USER_POS = 1 }; };
template <> struct LoggerDataTraits<LGO_UTL>  {  enum {  COLUMNS = 3, CTR_POS =-1, TIME_POS = 1, LOG_POS = 2, USER_POS = 0 }; };
template <> struct LoggerDataTraits<LGO_ULT>  {  enum {  COLUMNS = 3, CTR_POS =-1, TIME_POS = 2, LOG_POS = 1, USER_POS = 0 }; };

template <> struct LoggerDataTraits<LGO_CTLU> {  enum {  COLUMNS = 4, CTR_POS = 0, TIME_POS = 1, LOG_POS = 2, USER_POS = 3 }; };
template <> struct LoggerDataTraits<LGO_CTUL> {  enum {  COLUMNS = 4, CTR_POS = 0, TIME_POS = 1, LOG_POS = 3, USER_POS = 2 }; };
template <> struct LoggerDataTraits<LGO_CLTU> {  enum {  COLUMNS = 4, CTR_POS = 0, TIME_POS = 2, LOG_POS = 1, USER_POS = 3 }; };
template <> struct LoggerDataTraits<LGO_CLUT> {  enum {  COLUMNS = 4, CTR_POS = 0, TIME_POS = 3, LOG_POS = 1, USER_POS = 2 }; };
template <> struct LoggerDataTraits<LGO_CUTL> {  enum {  COLUMNS = 4, CTR_POS = 0, TIME_POS = 2, LOG_POS = 3, USER_POS = 1 }; };
template <> struct LoggerDataTraits<LGO_CULT> {  enum {  COLUMNS = 4, CTR_POS = 0, TIME_POS = 3, LOG_POS = 2, USER_POS = 1 }; };

class LoggerTimeCalcs
{
private:
  LGTIME         m_lgtime;
  QTime          m_saved;
public:
  LoggerTimeCalcs(LGTIME time): m_lgtime(time)
  {
    m_saved = QTime::currentTime();
  }
  QString  calcTime()
  {
    switch (m_lgtime)
    {
    case LGT_HMS: return QTime::currentTime().toString("hh:mm:ss");
    case LGT_HMSMS: return QTime::currentTime().toString("hh:mm:ss:zzz");
    case LGT_PLUSBEGIN: return QString().sprintf("+%d", m_saved.elapsed());
    case LGT_PLUSDOTBEGIN: return QString().sprintf("+%6.3f", m_saved.elapsed()/1000.0);
    case LGT_PLUSEND:
    {
      QTime tmp(m_saved);
      m_saved = QTime::currentTime();
      return QString().sprintf("+%d", tmp.elapsed());
    }
    case LGT_PLUSDOTEND:
    {
      QTime tmp(m_saved);
      m_saved = QTime::currentTime();
      return QString().sprintf("+%6.3f", tmp.elapsed()/1000.0);
    }
    }
    return QString();
  }
};

///////////////////////////////////////     EDIT   IMPLEMENTATION
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////

class QLoggerEditPrivate: public LoggerTimeCalcs
{
protected:
  unsigned int  m_counter;
public:
  QString       m_currentUser;
  unsigned int  m_logsize;
  unsigned int  m_loglimit;
  QString       m_plainText;
public:
  QLoggerEditPrivate(unsigned int logsize, LGTIME time): LoggerTimeCalcs(time), m_counter(0), m_logsize(0), m_loglimit(logsize)
  {
    m_plainText.reserve(int(200*m_loglimit));
  }
  virtual QString  prepareLog(const QString& log)=0;
  virtual   ~QLoggerEditPrivate(){}
};

template <LGORDER qlv>
class QLoggerEditTemplate: public QLoggerEditPrivate
{
public:
  QLoggerEditTemplate(unsigned int logsize, LGTIME time): QLoggerEditPrivate(logsize, time){}
  QString   prepareLog(const QString&){  Q_ASSERT(false); return QString("--logging failure--"); }
};

template <> QString QLoggerEditTemplate<LGO_L>::prepareLog(const QString& log){  return log; }
template <> QString QLoggerEditTemplate<LGO_CL>::prepareLog(const QString& log){  return QString::number(++m_counter) + "\t\t" + log; }
template <> QString QLoggerEditTemplate<LGO_TL>::prepareLog(const QString& log){  return calcTime() + "\t\t" + log; }
template <> QString QLoggerEditTemplate<LGO_LT>::prepareLog(const QString& log){  return log + "\t\t" + calcTime(); }
template <> QString QLoggerEditTemplate<LGO_CTL>::prepareLog(const QString& log){  return QString::number(++m_counter) + "\t\t" + calcTime() + "\t\t" + log; }
template <> QString QLoggerEditTemplate<LGO_CLT>::prepareLog(const QString& log){  return QString::number(++m_counter) + "\t\t" + log + "\t\t" + calcTime(); }

template <> QString QLoggerEditTemplate<LGO_LU>::prepareLog(const QString& log){  return log + "\t\t" + m_currentUser; }
template <> QString QLoggerEditTemplate<LGO_UL>::prepareLog(const QString& log){  return m_currentUser + "\t\t" + log; }
template <> QString QLoggerEditTemplate<LGO_CLU>::prepareLog(const QString& log){ return QString::number(++m_counter) + "\t\t" + log + "\t\t" + m_currentUser; }
template <> QString QLoggerEditTemplate<LGO_CUL>::prepareLog(const QString& log){ return QString::number(++m_counter) + "\t\t" + m_currentUser + "\t\t" + log; }

template <> QString QLoggerEditTemplate<LGO_TLU>::prepareLog(const QString& log){ return calcTime() + "\t\t" + log + "\t\t" + m_currentUser; }
template <> QString QLoggerEditTemplate<LGO_TUL>::prepareLog(const QString& log){ return calcTime() + "\t\t" + m_currentUser + "\t\t" + log; }
template <> QString QLoggerEditTemplate<LGO_LTU>::prepareLog(const QString& log){ return log + "\t\t" + calcTime() + "\t\t" + m_currentUser; }
template <> QString QLoggerEditTemplate<LGO_LUT>::prepareLog(const QString& log){ return log + "\t\t" + m_currentUser + "\t\t" + calcTime(); }
template <> QString QLoggerEditTemplate<LGO_UTL>::prepareLog(const QString& log){ return m_currentUser + "\t\t" + calcTime() + "\t\t" + log; }
template <> QString QLoggerEditTemplate<LGO_ULT>::prepareLog(const QString& log){ return m_currentUser + "\t\t" + log + "\t\t" + calcTime(); }

template <> QString QLoggerEditTemplate<LGO_CTLU>::prepareLog(const QString& log){ return QString::number(++m_counter) + "\t\t" + calcTime() + "\t\t" + log + "\t\t" + m_currentUser; }
template <> QString QLoggerEditTemplate<LGO_CTUL>::prepareLog(const QString& log){ return QString::number(++m_counter) + "\t\t" + calcTime() + "\t\t" + m_currentUser + "\t\t" + log; }
template <> QString QLoggerEditTemplate<LGO_CLTU>::prepareLog(const QString& log){ return QString::number(++m_counter) + "\t\t" + log + "\t\t" + calcTime() + "\t\t" + m_currentUser; }
template <> QString QLoggerEditTemplate<LGO_CLUT>::prepareLog(const QString& log){ return QString::number(++m_counter) + "\t\t" + log + "\t\t" + m_currentUser + "\t\t" + calcTime(); }
template <> QString QLoggerEditTemplate<LGO_CUTL>::prepareLog(const QString& log){ return QString::number(++m_counter) + "\t\t" + m_currentUser + "\t\t" + calcTime() + "\t\t" + log; }
template <> QString QLoggerEditTemplate<LGO_CULT>::prepareLog(const QString& log){ return QString::number(++m_counter) + "\t\t" + m_currentUser + "\t\t" + log + "\t\t" + calcTime(); }

QLoggerEdit::QLoggerEdit(int logopts, unsigned int logsize, QWidget* parent): QTextEdit (parent)
{
  setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
  setReadOnly(true);
  
  LGORDER order = LGORDER(logopts & 0x0000FFFF);
//  LGALIGN align = LGALIGN(logopts & 0x000F0000);
  LGTIME  time = LGTIME(logopts & 0x00F00000);
  
  D_ptr = NULL;
#define LET_CREATE(MODE) else if (order == MODE) D_ptr = new QLoggerEditTemplate<MODE>(logsize, time); 
  
  if (false);
  LET_CREATE(LGO_L) LET_CREATE(LGO_CL) LET_CREATE(LGO_TL) LET_CREATE(LGO_LT) LET_CREATE(LGO_CTL) LET_CREATE(LGO_CLT)
  LET_CREATE(LGO_LU) LET_CREATE(LGO_UL) LET_CREATE(LGO_CLU) LET_CREATE(LGO_CUL)
  LET_CREATE(LGO_TLU) LET_CREATE(LGO_TUL) LET_CREATE(LGO_LTU) LET_CREATE(LGO_LUT) LET_CREATE(LGO_UTL) LET_CREATE(LGO_ULT)
  LET_CREATE(LGO_CTLU) LET_CREATE(LGO_CTUL) LET_CREATE(LGO_CLTU) LET_CREATE(LGO_CLUT) LET_CREATE(LGO_CUTL) LET_CREATE(LGO_CULT)
      
  Q_ASSERT(D_ptr != NULL);
}

QLoggerEdit::~QLoggerEdit()
{
  delete D_ptr;
}

void QLoggerEdit::appendLog(const QString& text)
{
  QString log = D_ptr->prepareLog(text);
  D_ptr->m_plainText = log + "\n" + D_ptr->m_plainText;
  if (D_ptr->m_logsize + 1 > D_ptr->m_loglimit)
    D_ptr->m_plainText.resize(D_ptr->m_plainText.size() - log.size());
  else
    D_ptr->m_logsize++;
  
  this->setPlainText(D_ptr->m_plainText);
}

void QLoggerEdit::appendLog(const QString& text, const QString& user)
{
  D_ptr->m_currentUser = user;
  appendLog(text);
}

void QLoggerEdit::clear()
{
  D_ptr->m_plainText = "";
  D_ptr->m_logsize = 0;
  this->setPlainText(D_ptr->m_plainText);
}

void QLoggerEdit::setUser(const QString& user)
{
  D_ptr->m_currentUser = user;
}


///////////////////////////////////////     TABLE   IMPLEMENTATION
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////
#include <QAbstractTableModel>
#include <QHeaderView>
#include <QResizeEvent>
#include <QQueue>


template <typename LDT>
const char*  headerText(int column)
{
  return  column == LDT::LOG_POS? "log message" : 
          column == LDT::TIME_POS? "time" : 
          column == LDT::USER_POS? "system" : 
          column == LDT::CTR_POS? "#" : "";
}

class QLoggerTableModel: public QAbstractTableModel
{
public:
  QString       m_currentUser;
public:
  QLoggerTableModel(QObject* parent): QAbstractTableModel(parent){}
  virtual void  appendLog(const QString& log)=0;
  virtual void  appendLog(const QString& log, const QString& user)=0;
  virtual void  clear()=0;
  virtual void  sizePolicies(int sizes[], int* scount) const =0;
  virtual void  setUserOptions(Qt::AlignmentFlag align, unsigned int weight)=0;
};

template <LGORDER qlv>
class QLoggerTableModelTemplate: public QLoggerTableModel, public LoggerTimeCalcs
{
private:
  typedef   LoggerDataTraits<qlv> typetraits;
  
  struct LoggerDataRow
  {
    QString   stored[typetraits::COLUMNS];
  };
  
  QQueue<LoggerDataRow>   m_dataline;
  int                     m_logsize;
  unsigned int            m_counter;
  Qt::AlignmentFlag       m_logalign;
  Qt::AlignmentFlag       m_useralign;
  int                     m_userweight;
  
  LoggerDataRow  dataRow(const QString& log)
  {
    LoggerDataRow result;
    result.stored[typetraits::LOG_POS] = log;
    if (typetraits::TIME_POS != -1)
      result.stored[typetraits::TIME_POS] = calcTime();
    if (typetraits::CTR_POS != -1)
      result.stored[typetraits::CTR_POS] = QString::number(++m_counter);
    if (typetraits::USER_POS != -1)
      result.stored[typetraits::USER_POS] = m_currentUser;
    return result;
  }
  LoggerDataRow  dataRow(const QString& log, const QString& user)
  {
    LoggerDataRow result;
    result.stored[typetraits::LOG_POS] = log;
    if (typetraits::TIME_POS != -1)
      result.stored[typetraits::TIME_POS] = calcTime();
    if (typetraits::CTR_POS != -1)
      result.stored[typetraits::CTR_POS] = QString::number(++m_counter);
    if (typetraits::USER_POS != -1)
      result.stored[typetraits::USER_POS] = user;
    return result;
  }
  Qt::AlignmentFlag alignment(int column) const
  {
    return  column == typetraits::LOG_POS? m_logalign : 
            column == typetraits::TIME_POS? Qt::AlignCenter : 
            column == typetraits::USER_POS? m_useralign : 
            column == typetraits::CTR_POS? Qt::AlignRight : Qt::AlignLeft;
  }
public:
  QLoggerTableModelTemplate(unsigned int logsize, LGALIGN align, LGTIME time, QObject* parent): 
    QLoggerTableModel(parent), LoggerTimeCalcs(time), m_logsize(int(logsize)), m_counter(0), m_userweight(3)
  {
    m_logalign = align == LGA_LEFT? Qt::AlignLeft : align == LGA_RIGHT ? Qt::AlignRight : Qt::AlignCenter;
    m_useralign = m_logalign;
    m_dataline.reserve(m_logsize);
  }
  ~QLoggerTableModelTemplate()
  {
  }
  virtual int rowCount(const QModelIndex&) const {  return m_dataline.size(); }
  virtual int columnCount(const QModelIndex&) const {  return typetraits::COLUMNS; }
  virtual QVariant data(const QModelIndex &index, int role) const 
  {
    if (role == Qt::TextAlignmentRole)
    {
      return QVariant(alignment(index.column()) | Qt::AlignVCenter);
    }
    else if (role == Qt::DisplayRole)
      return QVariant(m_dataline[index.row()].stored[index.column()]);
    else
      return QVariant();
  }
  virtual QVariant headerData(int section, Qt::Orientation orientation, int role) const
  {
    if (role == Qt::DisplayRole)
      return QVariant(::headerText<typetraits>(section));
    else 
      return QAbstractTableModel::headerData(section, orientation, role);
  }
  void    appendLog(const QString& log)
  {
    beginResetModel();
    if (m_dataline.size() == m_logsize)
      m_dataline.pop_back();
    m_dataline.push_front(dataRow(log));
    endResetModel();
  }
  void    appendLog(const QString& log, const QString& user)
  {
    beginResetModel();
    if (m_dataline.size() == m_logsize)
      m_dataline.pop_back();
    m_dataline.push_front(dataRow(log, user));
    endResetModel();
  }
  void    clear()
  {
    beginResetModel();
    m_dataline.clear();
    endResetModel();
  }
  virtual void  sizePolicies(int sizes[], int* scount) const
  {
    int count = 0;
    if (typetraits::CTR_POS != -1)
    {
      sizes[typetraits::CTR_POS] = 45;
      count++;
    }
    if (typetraits::LOG_POS != -1)
    {
      sizes[typetraits::LOG_POS] = -10;
      count++;
    }
    if (typetraits::TIME_POS != -1)
    {
      sizes[typetraits::TIME_POS] = 110;
      count++;
    }
    if (typetraits::USER_POS != -1)
    {
      sizes[typetraits::USER_POS] = -m_userweight;
      count++;
    }
    *scount = count;
  }
  virtual void  setUserOptions(Qt::AlignmentFlag align, unsigned int weight)
  {
    m_useralign = align;
    m_userweight = int(weight);
  }
};

QLoggerTable::QLoggerTable(int logopts, unsigned int logsize, bool showHeader, QWidget* parent): QTableView(parent)
{
  setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
  
  setSelectionMode(SingleSelection);
  setSelectionBehavior(SelectRows);
  setDragEnabled(false);
  setDragDropOverwriteMode(false);
  setDragDropMode(NoDragDrop);
  
  setEditTriggers(NoEditTriggers);
  setDefaultDropAction(Qt::IgnoreAction);
  setDropIndicatorShown(false);
  
  verticalHeader()->setVisible(false);
  if (!showHeader)
    horizontalHeader()->setVisible(false);
  
  setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);
  
  
  LGORDER order = LGORDER(logopts & 0x0000FFFF);
  LGALIGN align = LGALIGN(logopts & 0x000F0000);
  LGTIME  time = LGTIME(logopts & 0x00F00000);
  
  QLoggerTableModel* ltm = NULL;
#define LTMT_CREATE(MODE) else if (order == MODE) ltm = new QLoggerTableModelTemplate<MODE>(logsize, align, time, this); 
  
  if (false);
  LTMT_CREATE(LGO_L) LTMT_CREATE(LGO_CL) LTMT_CREATE(LGO_TL) LTMT_CREATE(LGO_LT) LTMT_CREATE(LGO_CTL) LTMT_CREATE(LGO_CLT)
  LTMT_CREATE(LGO_LU) LTMT_CREATE(LGO_UL) LTMT_CREATE(LGO_CLU) LTMT_CREATE(LGO_CUL)
  LTMT_CREATE(LGO_TLU) LTMT_CREATE(LGO_TUL) LTMT_CREATE(LGO_LTU) LTMT_CREATE(LGO_LUT) LTMT_CREATE(LGO_UTL) LTMT_CREATE(LGO_ULT)
  LTMT_CREATE(LGO_CTLU) LTMT_CREATE(LGO_CTUL) LTMT_CREATE(LGO_CLTU) LTMT_CREATE(LGO_CLUT) LTMT_CREATE(LGO_CUTL) LTMT_CREATE(LGO_CULT)
      
  Q_ASSERT(ltm != NULL);
  setModel(ltm);
}

void QLoggerTable::appendLog(const QString& text)
{
  ((QLoggerTableModel*)model())->appendLog(text);
}

void QLoggerTable::appendLog(const QString& text, const QString& user)
{
  ((QLoggerTableModel*)model())->appendLog(text, user);
}

void QLoggerTable::clear()
{
  ((QLoggerTableModel*)model())->clear();
}

void QLoggerTable::setUser(const QString& user)
{
  ((QLoggerTableModel*)model())->m_currentUser = user;
}

void QLoggerTable::setUserOptions(Qt::AlignmentFlag align, unsigned int weight)
{
  ((QLoggerTableModel*)model())->setUserOptions(align, weight);
}

void QLoggerTable::resizeEvent(QResizeEvent* re)
{
  int sizes[10], scount;
  ((QLoggerTableModel*)model())->sizePolicies(sizes, &scount);
  int total = 0, locked = 0;
  for (int i=0; i<scount; i++)
    if (sizes[i] <= 0)
      total -= sizes[i];
    else
      locked += sizes[i];

  if (total)
  {
    int enabledWidth = re->size().width() - locked;
    int e1 = enabledWidth / -total, e2 = enabledWidth % -total;
    for (int i=0; i<scount; i++)
      if (sizes[i] >= 0)
        setColumnWidth(i, sizes[i]);
      else
        setColumnWidth(i, sizes[i]*e1 + (sizes[i] == 2? e2 : 0));
  }
  QWidget::resizeEvent(re);
}
