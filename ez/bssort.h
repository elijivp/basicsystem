#ifndef BSSORT_H
#define BSSORT_H


template<class T>
void BSQuickD(T* a, int index_of_last) 
{
  long i = 0, j = index_of_last;
  T* p = &a[ index_of_last>>1 ];
  
  do
  {
    while ( a[i] > *p ) i++;
    while ( a[j] < *p ) j--;
    
    if (i <= j)
    {
      T temp = a[i]; a[i] = a[j]; a[j] = temp;
      i++; j--;
    }
  }
  while ( i<=j );
  
  if ( j > 0 ) BSQuickD(a, j);
  if ( index_of_last > i ) BSQuickD(a+i, index_of_last-i);
}

template<class T>
void BSQuickD(T& a)
{
  ::BSQuickD(a.begin(), a.size()-1);
}

template<class T>
int BSFindOnD(const T& elem, const T* a, int count)
{
  const T* p = &a[ count>>1 ];
  int ival = count>>1, ibeg = 0;
  while (!(*p == elem))
  {
    if (*p > elem)
      ibeg = ibeg + ival;
    if (ival == 0)
      return -1;
    ival = ival >> 1;
    p = &a[ibeg + ival];
  }
  return ibeg + ival;
}

//template<class T>
//int BSPosOnD(const T& elem, const T* a, int N)
//{
//    const T* p = &a[ N>>1 ];
//    int ival = N>>1, ibeg = N>>1;
//    while (true)
//    {
//        ival = ival >> 1;
//        if (!(*p > elem))
//            ibeg = ibeg - ival;
//        p = &a[ibeg + ival];
//        if (ival == 0)
//            break;
//    }
//    return ibeg + ival;
//}


template<class T>
void BSQuickA(T* a, int index_of_last) 
{
  long i = 0, j = index_of_last;
  T* p = &a[ index_of_last>>1 ];
  
  do
  {
    while ( a[i] < *p ) i++;
    while ( a[j] > *p ) j--;
    
    if (i <= j)
    {
      T temp = a[i]; a[i] = a[j]; a[j] = temp;
      i++; j--;
    }
  }
  while ( i<=j );
  
  if ( j > 0 ) BSQuickA(a, j);
  if ( index_of_last > i ) BSQuickA(a+i, index_of_last-i);
}

template<class T>
void BSQuickA(T& a)
{
  ::BSQuickA(a.begin(), a.size()-1);
}

#endif // BSSORT_H
