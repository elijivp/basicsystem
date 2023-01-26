#ifndef BSSLOTS_H
#define BSSLOTS_H

template <typename Key, int N>
class BSSlots
{
public:
  enum    { SIZE=N };
protected:
  unsigned int  holdingcounter[SIZE];   // 0 - slot is empty, 1+ is occured+counter (1 is new), and for not use special KEY values (aka -1)
  Key           holding[SIZE];          // comparable, copyable, default constructor
  bool          iterfounded[SIZE];
  
  Key           newices[SIZE];
  int           newices_count;
  
  int           corr_order2slot[SIZE];
  int           corr_order2slot_size;
public:
  BSSlots() { clear(); }
  
  int     size() const { return SIZE; }
  int     count() const { return SIZE; }
  int     slot_by_key(const Key& k) const 
  { 
    for (int s=0; s<SIZE; s++)
      if (holdingcounter[s] && holding[s] == k) return s; 
    return -1;
  }
  int     slot_by_key(const Key& k, unsigned int* counter) const 
  { 
    for (int s=0; s<SIZE; s++)
      if (holdingcounter[s] && holding[s] == k)
      {
        *counter = holdingcounter[s];
        return s;
      }
    *counter = 0;
    return -1;
  }
  int     slot_by_order(int o) const 
  {
    if (o < 0 || o >= corr_order2slot_size) return -1;
    return corr_order2slot[o];
  }
  int     slot_by_order(int o, unsigned int* counter) const 
  { 
    if (o < 0 || o >= corr_order2slot_size){ *counter = 0; return -1; }
    *counter = holdingcounter[corr_order2slot[o]];
    return corr_order2slot[o];
  }
public:
  void    distribute(const Key ks[], int ksfilled)
  {
    distribute_begin();
    for (int k=0; k<ksfilled; k++)
      distribute_me(ks[k]);
    distribute_end();
  }
  void    clear(){ for (int s=0; s<SIZE; s++) holdingcounter[s] = 0;  newices_count = 0; corr_order2slot_size = 0; }

  void    distribute_begin(){  for (int s=0; s<SIZE; s++)  iterfounded[s] = false; newices_count = 0; corr_order2slot_size = 0; }
  void    distribute_me(const Key& k)
  {
    bool founded = false;
    int  slot_fast_empty = -1;
    for (int s=0; s<SIZE; s++)
    {
      if (holdingcounter[s])
      {
        if (holding[s] == k)
        {
          /// Assignment to slot #1
          if (iterfounded[s] == false)
            holdingcounter[s] += 1;
          iterfounded[s] = true;
          if (corr_order2slot_size < SIZE)  corr_order2slot[corr_order2slot_size++] = s;
          founded = true;
          break;
        }
      }
      else
      {
        if (slot_fast_empty == -1)
          slot_fast_empty = s;
      }
    } //for
    
    if (founded == false)
    {
      if (slot_fast_empty != -1)
      {
        /// Assignment to slot #2
        holding[slot_fast_empty] = k;
        holdingcounter[slot_fast_empty] = 1;
        iterfounded[slot_fast_empty] = true;
        if (corr_order2slot_size < SIZE)  corr_order2slot[corr_order2slot_size++] = slot_fast_empty;
      }
      else if (newices_count < SIZE)
        newices[newices_count++] = k;
    }
  }
  void    distribute_end()
  {
    int n=0;
    for (int s=0; s<SIZE; s++)
      if (iterfounded[s] == false)
      {
        if (n >= newices_count)
          holdingcounter[s] = 0;
        else
        {
          /// Assignment to slot #3
          holding[s] = newices[n];
          holdingcounter[s] = 1;
          iterfounded[s] = true;
          if (corr_order2slot_size < SIZE)  corr_order2slot[corr_order2slot_size++] = s;
          n += 1;
        }
      }
    newices_count = 0;
  }
};


#if 0
template <typename Key, int N>
class BSSlots
{
public:
  enum    { SIZE=N };
private:
  unsigned int  holdingcounter[SIZE];   // 0 - slot is empty, 1+ is occured+counter (1 is new), and for not use special KEY values (aka -1)
  Key           holding[SIZE];          // comparable, copyable, default constructor
  bool          iterfounded[SIZE];
  
  Key           newices[SIZE];
  int           newices_count;
public:
  BSSlots() { clear(); }
  
  int     size() const { return SIZE; }
  int     count() const { return SIZE; }
  int     slot(const Key& k) const 
  { 
    for (int s=0; s<SIZE; s++)
      if (holdingcounter[s] && holding[s] == k) return s; 
    return -1;
  }
  int     slot(const Key& k, unsigned int* counter) const 
  { 
    for (int s=0; s<SIZE; s++)
      if (holdingcounter[s] && holding[s] == k)
      {
        *counter = holdingcounter[s];
        return s;
      }
    *counter = 0;
    return -1;
  }
public:
  void    distribute(const Key ks[], int ksfilled)
  {
    distribute_begin();
    for (int k=0; k<ksfilled; k++)
      distribute_me(ks[k]);
    distribute_end();
  }
  void    clear(){ for (int s=0; s<SIZE; s++) holdingcounter[s] = 0;  newices_count = 0; }

  void    distribute_begin(){  for (int s=0; s<SIZE; s++)  iterfounded[s] = false; newices_count = 0; }
  void    distribute_me(const Key& k)
  {
    bool founded = false;
    int  slot_fast_empty = -1;
    for (int i=0; i<SIZE; i++)
    {
      if (holdingcounter[i])
      {
        if (holding[i] == k)
        {
          holdingcounter[i] += 1;
          iterfounded[i] = true;
          founded = true;
          break;
        }
      }
      else
      {
        if (slot_fast_empty == -1)
          slot_fast_empty = i;
      }
    } //for
    
    if (founded == false)
    {
      if (slot_fast_empty != -1)
      {
        holdingcounter[slot_fast_empty] = 1;
        holding[slot_fast_empty] = k;
        iterfounded[slot_fast_empty] = true;
      }
      else if (newices_count < SIZE)
        newices[newices_count++] = k;
    }
  }
  void    distribute_end()
  {
    int n=0;
    for (int s=0; s<SIZE; s++)
      if (iterfounded[s] == false)
      {
        if (n < newices_count)
        {
          holdingcounter[s] = 1;
          holding[s] = newices[n];
          n += 1;
        }
        else
          holdingcounter[s] = 0;
      }
    newices_count = 0;
  }
};


/*
  void    distribute_end()
  {
    int n=0;
    int reserved_s=-1;
    for (int s=0; s<SIZE; s++)
      if (iterfounded[s] == false)
      {
        holdingcounter[s] = 0;
        if (n < newices_count)
        {
          if (reserved[s] == false)
          {
            iterfounded[s] = true;
            holdingcounter[s] = 1;
            holding[s] = newices[n];
            n += 1;
          }
          else
            reserved_s = s;
        }
      }
    
    if (n < newices_count && reserved_s != -1)
    {
      for (int s=reserved_s; s<SIZE; s++)
        if (iterfounded[s] == false)
        {
          iterfounded[s] = true;
          holdingcounter[s] = 1;
          holding[s] = newices[n];
          n += 1;
          if (n >= newices_count)
            break;
        }
    }
    newices_count = 0;
  }
*/
#endif

#endif // BSSLOTS_H
