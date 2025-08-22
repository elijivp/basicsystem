#ifndef BSVST_CORTAGE_H
#define BSVST_CORTAGE_H

#include <QString>
#include <QVector>

class BSCortages
{
public:
  enum  { CORTAGE_MVMAX=32, FIELDLEN=(sizeof(float) > sizeof(int) ? sizeof(float) : sizeof(int)) };
#pragma pack(push, 1)
  struct            cortcore_t {  char    data[4];   };
  struct            cortage_t
  {
    cortcore_t      rowdata[CORTAGE_MVMAX];
    char            rowtext[CORTAGE_MVMAX][2048];
  };
#pragma pack(pop)
protected:
  const int         m_columnscount;
  const int         m_mode;
  QVector<cortage_t>    m_cortages;
public:
  BSCortages(int columns, int mode);
  BSCortages(const BSCortages& cpy);
  BSCortages& operator=(const BSCortages& cpy);
  
  void      reserve(int s);
  
  int       columns() const { return m_columnscount;  }
  int       rows() const { return m_cortages.count();  }
  int       count() const { return m_cortages.count();  }
  int       size() const { return m_cortages.size();  }
  
  bool      is_int(int column) const;
  bool      is_float(int column) const;
  
  int       int_at(int r, int column) const;
  float     float_at(int r, int column) const;
//  void      at(int r, int column, int* ivalue, float* fvalue) const;
  void      set(int r, int column, int value);
  void      set(int r, int column, float value);
  
  int       addRow();
  void      remove(int r, int count=1);
  void      sortByFirst(bool descending);
public:
  QString             collectString() const;
  void                extractString(const QString& s);
  void                setCortagesRaw(unsigned int count, const void* rawpackeddata);
  void                getCortagesRaw(unsigned int limit, void* rawpackeddata) const;
};

#endif // BSVST_CORTAGE_H
