#ifndef BSSLOTS_H
#define BSSLOTS_H

template <typename Key, int N>
class BSSlots
{
public:
  enum    { SIZE=N };
protected:
  bool          m_ondistribution;
  unsigned int  m_holdingcounter[SIZE];   // 0 - slot is empty, 1+ is occured+counter (1 is new), and for not use special KEY values (aka -1)
  Key           m_holding[SIZE];          // comparable, copyable, default constructor
  
  Key           m_newices[SIZE];
  int           m_newices_count;
  
  int           m_corr_orderslot[SIZE];
  int           m_corr_orderslot_ctr;
public:
  BSSlots() { clear(); }
  
  int     size() const { return SIZE; }
  int     count() const { return SIZE; }
  int     slot_by_key(const Key& k) const { for (int s=0; s<SIZE; s++)  if (m_holdingcounter[s] && m_holding[s] == k) return s; return -1;  }
  int     slot_by_key(const Key& k, unsigned int* counter) const {  for (int s=0; s<SIZE; s++)
                                                                    if (m_holdingcounter[s] && m_holding[s] == k){ *counter = m_holdingcounter[s]; return s; }
                                                                    *counter = 0; return -1;  }
  int     slot_in_use(int s) const {   return m_holdingcounter[s]; }
  const Key&    key_by_slot(int s) const  {   return m_holding[s];  }
  const Key&    key_by_slot(int s, unsigned int* counter) const  { *counter = m_holdingcounter[s]; return m_holding[s];  }
  const Key&    key_by_slot(int s, unsigned int* counter, bool* distributed) const  { *counter = m_holdingcounter[s]; *distributed = m_corr_orderslot[s] != -1; return m_holding[s];  }
  Key&          key_by_slot(int s) {   return m_holding[s];  }
  Key&          key_by_slot(int s, unsigned int* counter) { *counter = m_holdingcounter[s]; return m_holding[s];  }
  Key&          key_by_slot(int s, unsigned int* counter, bool* distributed) { *counter = m_holdingcounter[s]; *distributed = m_corr_orderslot[s] != -1; return m_holding[s];  }
  int           order_by_slot(int s) const { if (s < 0 || s >= SIZE) return -1; return m_corr_orderslot[s]; }
  int           order_by_slot(int s, unsigned int* counter) const { if (s < 0 || s >= SIZE){ *counter = 0; return -1; }
                                                                    *counter = m_holdingcounter[s]; return m_corr_orderslot[s]; }
public:
  bool    ondistribution() const { return m_ondistribution; }
  void    distribute(const Key ks[], int ksfilled)
  {
    distribute_begin();
    for (int k=0; k<ksfilled; k++)
      distribute_me(ks[k]);
    distribute_end();
  }
  void    clear(){ m_ondistribution = false; for (int s=0; s<SIZE; s++) m_holdingcounter[s] = 0;  m_newices_count = 0; m_corr_orderslot_ctr = 0; }
  void    manual_distribute(int s, const Key& k)
  {
    /// Manual assignment #0
    m_holding[s] = k;
    m_holdingcounter[s] = 1;
    m_corr_orderslot[s] = m_corr_orderslot_ctr++;
  }

  void    distribute_begin(){  m_ondistribution = true; for (int s=0; s<SIZE; s++)  m_corr_orderslot[s] = -1; m_newices_count = 0; m_corr_orderslot_ctr = 0; }
  void    distribute_me(const Key& k)
  {
    bool founded = false;
    int  slot_fast_empty = -1;
    for (int s=0; s<SIZE; s++)
    {
      if (m_holdingcounter[s])
      {
        if (m_holding[s] == k)
        {
          /// Assignment to slot #1
          m_holding[s] = k; // explicit put
          if (m_corr_orderslot[s] == -1)
            m_holdingcounter[s] += 1;
          m_corr_orderslot[s] = m_corr_orderslot_ctr++;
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
        m_holding[slot_fast_empty] = k;
        m_holdingcounter[slot_fast_empty] = 1;
        m_corr_orderslot[slot_fast_empty] = m_corr_orderslot_ctr++;
      }
      else if (m_newices_count < SIZE)
        m_newices[m_newices_count++] = k;
    }
  }
  void    distribute_end()
  {
    int n=0;
    for (int s=0; s<SIZE; s++)
      if (m_corr_orderslot[s] == -1)
      {
        if (n >= m_newices_count)
          m_holdingcounter[s] = 0;
        else
        {
          /// Assignment to slot #3
          m_holding[s] = m_newices[n];
          m_holdingcounter[s] = 1;
          m_corr_orderslot[s] = m_corr_orderslot_ctr++;
          n += 1;
        }
      }
    m_newices_count = 0;
    m_ondistribution = false;
  }
  
  //  int count_newices() const { return m_newices_count; }   !!  Useless cause of newices applying immediate  !!
  
  bool    ondist_notfilled(int s){  return m_corr_orderslot[s] == -1; }
  bool    ondist_usedbutnotfilled(int s){  return m_holdingcounter[s] != 0 && m_corr_orderslot[s] == -1; }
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
