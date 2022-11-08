#include <QTextEdit>
#include <QTableView>

//////////////////////////////////  bitmask for log
///   Ordered fields:
///   L - log, C - counter, T - time, U - user
enum LGORDER {  LGO_L, LGO_CL, LGO_TL, LGO_LT, LGO_CTL, LGO_CLT,
                LGO_LU, LGO_UL, LGO_CLU, LGO_CUL, 
                LGO_TLU, LGO_TUL, LGO_LTU, LGO_LUT, LGO_UTL, LGO_ULT,
                LGO_CTLU, LGO_CTUL, LGO_CLTU, LGO_CLUT, LGO_CUTL, LGO_CULT };
///   align for log message
enum LGALIGN {  LGA_CENTER=0x00000, LGA_LEFT=0x10000, LGA_RIGHT=0x20000 };
///   time format
enum LGTIME  {  LGT_HMS=0x000000, LGT_HMSMS=0x100000, 
                LGT_PLUSBEGIN=0x200000, LGT_PLUSEND=0x300000, LGT_PLUSDOTBEGIN=0x400000, LGT_PLUSDOTEND=0x500000 };


class QLoggerEdit: public QTextEdit
{
  Q_OBJECT
  Q_PROPERTY(QString appendLog WRITE appendLog)
  class QLoggerEditPrivate* D_ptr;
public:
  explicit QLoggerEdit(int logopts, unsigned int logsize=200, QWidget *parent = nullptr);
  ~QLoggerEdit();
public slots:
  void appendLog(const QString& text);
  void appendLog(const QString& text, const QString& user);
  void clear();
  void setUser(const QString& user);
};

class QLoggerTable: public QTableView
{
  Q_OBJECT
  Q_PROPERTY(QString appendLog WRITE appendLog)
public:
  explicit QLoggerTable(int logopts, unsigned int logsize=200, bool showHeader=false, QWidget *parent = nullptr);
public slots:
  void appendLog(const QString& text);
  void appendLog(const QString& text, const QString& user);
  void clear();
  void setUser(const QString& user);
  void setUserOptions(Qt::AlignmentFlag align, unsigned int weight);  // weight is relative 'count of parts' to log weigth, which fixed value is 10
protected:
  void          resizeEvent(QResizeEvent *re);
};
