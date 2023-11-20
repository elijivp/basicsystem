#ifndef BSSORT_H
#define BSSORT_H

template <class T>
int _BSQuickD_partition(T* a, int start, int end)
{
  T temp;
  const T& pivot = a[end];    // Выбираем крайний правый элемент в качестве опорного элемента массива
  int pIndex = start;   // элементы, меньшие точки поворота, будут перемещены влево от `pIndex`
                        // элементы больше, чем точка поворота, будут сдвинуты вправо от `pIndex` 
                        // равные элементы могут идти в любом направлении
  for (int i=start; i<end; i++)
    if (a[i] < pivot == false)    // каждый раз, когда мы находим элемент, меньший или равный опорному, `pIndex`
    {                             // увеличивается, и этот элемент будет помещен перед опорной точкой.
      temp = a[i]; a[i] = a[pIndex]; a[pIndex] = temp;
      pIndex++;
    }
  temp = a[end]; a[end] = a[pIndex]; a[pIndex] = temp;  // поменять местами `pIndex` с пивотом
  return pIndex;    // вернуть `pIndex` (индекс опорного элемента)
}
 
template <class T>
void BSQuickD(T* a, int start, int end)
{
  if (start >= end)
    return;
  int pivot = _BSQuickD_partition(a, start, end);
  BSQuickD(a, start, pivot - 1);
  BSQuickD(a, pivot + 1, end);
}

/***************/
template <class T>
void BSQuickD(T* a, int index_of_last)
{
  BSQuickD(a, 0, index_of_last);
}
/***************/

template<class T>
void BSQuickD(T& a)
{
  ::BSQuickD(a.begin(), a.size()-1);
}

//template<class T>
//int BSFindOnD(const T& elem, const T* a, int count)
//{
//  const T* p = &a[ count>>1 ];
//  int ival = count>>1, ibeg = 0;
//  while (!(*p == elem))
//  {
//    if (*p > elem)
//      ibeg = ibeg + ival;
//    if (ival == 0)
//      return -1;
//    ival = ival >> 1;
//    p = &a[ibeg + ival];
//  }
//  return ibeg + ival;
//}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

template <class T>
int _BSQuickA_partition(T* a, int start, int end)
{
  T temp;
  const T& pivot = a[end];    // Выбираем крайний правый элемент в качестве опорного элемента массива
  int pIndex = start;   // элементы, меньшие точки поворота, будут перемещены влево от `pIndex`
                        // элементы больше, чем точка поворота, будут сдвинуты вправо от `pIndex` 
                        // равные элементы могут идти в любом направлении
  for (int i=start; i<end; i++)
    if (a[i] > pivot == false)    // каждый раз, когда мы находим элемент, меньший или равный опорному, `pIndex`
    {                             // увеличивается, и этот элемент будет помещен перед опорной точкой.
      temp = a[i]; a[i] = a[pIndex]; a[pIndex] = temp;
      pIndex++;
    }
  temp = a[end]; a[end] = a[pIndex]; a[pIndex] = temp;  // поменять местами `pIndex` с пивотом
  return pIndex;    // вернуть `pIndex` (индекс опорного элемента)
}
 
template <class T>
void BSQuickA(T* a, int start, int end)
{
  if (start >= end)
    return;
  int pivot = _BSQuickA_partition(a, start, end);
  BSQuickA(a, start, pivot - 1);
  BSQuickA(a, pivot + 1, end);
}

/***************/
template <class T>
void BSQuickA(T* a, int index_of_last)
{
  BSQuickA(a, 0, index_of_last);
}
/***************/

template<class T>
void BSQuickA(T& a)
{
  ::BSQuickA(a.begin(), a.size()-1);
}


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



#endif // BSSORT_H
