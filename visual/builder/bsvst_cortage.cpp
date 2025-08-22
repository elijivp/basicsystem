#include "bsvst_cortage.h"

#include <QStringList>
#include <QDebug>

Q_DECLARE_TYPEINFO(BSCortages::cortage_t, Q_MOVABLE_TYPE);


#define IS_FIELD_INT(column)    ((m_mode & (1<<column)) == 0)
#define IS_FIELD_FLOAT(column)  ((m_mode & (1<<column)) != 0)


int bprintf(char* to, int value)
{
  char* t=to;
  if (value < 0)
  {
    *t++ = '-';
    value = -value;
  }
  int tmpcount = 0;
  int tmpnums[16];
  while (true)
  {
    tmpnums[tmpcount++] = value % 10;
    value /= 10;
    if (value == 0)
      break;
  }
  static const char chset[] = {'0','1','2','3','4','5','6','7','8','9'};
  for (int i=tmpcount-1; i>=0; i--)
    *t++ = chset[tmpnums[i]];
  *t = '\0';
  return int(t - to);
}

int bprintf(char* to, float value)
{
  char* t=to;
  int numscount=0;
  int nums[3];
  {
    if (value < 0)
    {
      *t++ = '-';
      value = -value;
    }
    
    nums[0] = int(value);
    int arrsizes[] = {  1000000, 100000, 10000, 1000, 100, 10, 1, 0  };
    int arridx = 0;
    nums[1] = int((nums[0] < 0? -1 : 1)*(value - nums[0])*arrsizes[arridx] + 0.499);
    if (nums[1] == 0)
      nums[2] = 0;
    else
      for (nums[2]=0; nums[2]<int(sizeof(arrsizes)/sizeof(int))-arridx; nums[2]++)
        if (arrsizes[arridx+nums[2]+1] <= nums[1])
          break;
    numscount = 2;
  }
  
  for (int n=0; n<numscount; n++)
  {
    if (n == 1)
    {
      *t++ = '.';
      for (int z=0; z<nums[2]; z++)
        *t++ = '0';
    }
    int tmpcount = 0;
    int tmpnums[16];
    while (true)
    {
      tmpnums[tmpcount++] = nums[n] % 10;
      nums[n] /= 10;
      if (nums[n] == 0)
        break;
    }
    
    static char chset[] = {'0','1','2','3','4','5','6','7','8','9'};
    for (int i=tmpcount-1; i>=0; i--)
      *t++ = chset[tmpnums[i]];
  }
  *t = '\0';
  return int(t - to);
}



BSCortages::BSCortages(int columns, int mode): m_columnscount(columns), m_mode(mode)
{
}

BSCortages::BSCortages(const BSCortages& cpy): m_columnscount(cpy.m_columnscount), m_mode(cpy.m_mode), m_cortages(cpy.m_cortages)
{
}

BSCortages& BSCortages::operator=(const BSCortages& cpy)
{
  Q_ASSERT(m_columnscount == cpy.m_columnscount);
  Q_ASSERT(m_mode == cpy.m_mode);
  m_cortages = cpy.m_cortages;
  return *this;
}

void BSCortages::reserve(int s){  m_cortages.reserve(s);  }

bool    BSCortages::is_int(int column) const { return IS_FIELD_INT(column); }
bool    BSCortages::is_float(int column) const { return IS_FIELD_FLOAT(column); }
int     BSCortages::int_at(int r, int column) const { return (int&)m_cortages[r].rowdata[column]; }
float   BSCortages::float_at(int r, int column) const { return (float&)m_cortages[r].rowdata[column]; }
void    BSCortages::set(int r, int column, int value) 
{
  (int&)m_cortages[r].rowdata[column] = value;
//  sprintf(m_cortages[r].rowtext[column], "%d", value);
  bprintf(m_cortages[r].rowtext[column], value);
}
void    BSCortages::set(int r, int column, float value) 
{ 
  (float&)m_cortages[r].rowdata[column] = value;
//  sprintf(m_cortages[r].rowtext[column], "%.f", value);
  bprintf(m_cortages[r].rowtext[column], value);
}

int BSCortages::addRow()
{
  cortage_t crt;
  for (int c=0; c<m_columnscount; c++)
  {
    if (IS_FIELD_INT(c))
      (int&)crt.rowdata[c] = 0;
    else
      (float&)crt.rowdata[c] = 0.0f;
    strcpy(crt.rowtext[c], "0");
  }
  m_cortages.push_back(crt);
  return m_cortages.count()-1;
}

void BSCortages::remove(int r, int count)
{
  m_cortages.remove(r, count);
}

inline bool compare_descending_int(const BSCortages::cortage_t& c1, const BSCortages::cortage_t& c2){ return (int&)c1.rowdata[0] < (int&)c2.rowdata[0]; }
inline bool compare_ascending_int(const BSCortages::cortage_t& c1, const BSCortages::cortage_t& c2){ return (int&)c1.rowdata[0] > (int&)c2.rowdata[0]; }
inline bool compare_descending_float(const BSCortages::cortage_t& c1, const BSCortages::cortage_t& c2){ return (float&)c1.rowdata[0] < (float&)c2.rowdata[0]; }
inline bool compare_ascending_float(const BSCortages::cortage_t& c1, const BSCortages::cortage_t& c2){ return (float&)c1.rowdata[0] > (float&)c2.rowdata[0]; }


void BSCortages::sortByFirst(bool descending)
{
  std::sort(m_cortages.begin(), m_cortages.end(), descending ? 
                        IS_FIELD_INT(0) ? compare_descending_int : compare_descending_float :
                        IS_FIELD_INT(0) ? compare_ascending_int : compare_ascending_float
                          );
}
//void    BSCortages::at(int r, int column, int* ivalue, float* fvalue) const { if (IS_FIELD_INT())}


QString BSCortages::collectString() const
{
  QString result = "";
  for (int r=0; r<m_cortages.size(); r++)
  {
    for (int c=0; c<m_columnscount; c++)
    {
      result += m_cortages[r].rowtext[c];
      if (c != m_columnscount - 1)
         result += ", ";
    }
    if (r != m_cortages.size() - 1)
      result += " ; ";
  }
  return result;
}

#define   ASSIGN_NEW_VALUE(COL, AS_INT, AS_FLOAT) \
              { \
                if (IS_FIELD_INT(COL)) \
                { \
                  int v = AS_INT; \
                  (int&)m_cortages[r].rowdata[COL] = v; \
                  bprintf(m_cortages[r].rowtext[COL], v); \
                } \
                else \
                { \
                  float v = AS_FLOAT; \
                  (float&)m_cortages[r].rowdata[COL] = v; \
                  bprintf(m_cortages[r].rowtext[COL], v); \
                } \
              }

#include "bsvst.h"

inline int    qmb_to_int(const QString& s)
{
  int result;
  qmb_read(s, &result);
  return result;
}
inline float  qmb_to_float(const QString& s)
{
  float result;
  qmb_read(s, &result);
  return result;
}

void BSCortages::extractString(const QString& s)
{
  QString s1 = s.trimmed();
  if (s1.isEmpty())
  {
    m_cortages.clear();
    return;
  }
  QStringList qsl = s1.split(";");
  m_cortages.resize(qsl.count());
  if (m_columnscount == 1)
  {
    for (int r=0; r<qsl.count(); r++)
      ASSIGN_NEW_VALUE(0, qmb_to_int(qsl[r]), qmb_to_float(qsl[r]));
  }
  else
  {
    for (int r=0; r<qsl.count(); r++)
    {
      QStringList qsub = qsl[r].split(",");
      int msize = qMin(m_columnscount, qsub.size());
      for (int c=0; c<msize; c++)
        ASSIGN_NEW_VALUE(c, qmb_to_int(qsub[c]), qmb_to_float(qsub[c]));
      for (int c=msize; c<m_columnscount; c++)
        ASSIGN_NEW_VALUE(c, 0, 0.0f/*m_diap[c].as_int[R_DEF], m_diap[c].as_float[R_DEF]*/);
    }
  }
}

void BSCortages::setCortagesRaw(unsigned int count, const void* rawpackeddata)
{
  m_cortages.resize(count);
  if (m_columnscount == 1)
  {
    for (unsigned int r=0; r<count; r++)
      ASSIGN_NEW_VALUE(0, ((const int*)rawpackeddata)[r], ((const float*)rawpackeddata)[r]);
  }
  else
  {
    cortcore_t* mover = (cortcore_t*)rawpackeddata;
    for (unsigned int r=0; r<count; r++)
    {
      for (int c=0; c<m_columnscount; c++)
      {
        ASSIGN_NEW_VALUE(c, *(int*)mover, *(float*)mover);
        mover++;
      }
    }
  }
}


#define   FILL_VALUE_FOR(COL, data)   if (IS_FIELD_INT(COL))  *(int*)data = (int&)m_cortages[r].rowdata[COL]; \
                                      else                  *(float*)data = (float&)m_cortages[r].rowdata[COL];

void BSCortages::getCortagesRaw(unsigned int limit, void* rawpackeddata) const
{
  unsigned int count = limit < m_cortages.size()? limit : m_cortages.size();
  cortcore_t* mover = (cortcore_t*)rawpackeddata;
  if (m_columnscount == 1)
  {
    for (unsigned int r=0; r<count; r++)
    {
      FILL_VALUE_FOR(0, mover)
      mover++;
    }
  }
  else
  {
    for (unsigned int r=0; r<count; r++)
    {
      for (int c=0; c<m_columnscount; c++)
      {
        FILL_VALUE_FOR(c, mover)
        mover++;
      }
    }
  }
}

