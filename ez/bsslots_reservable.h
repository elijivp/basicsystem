#ifndef BSSLOTS_RESERVABLE_H
#define BSSLOTS_RESERVABLE_H

template <typename Key, int N>
class BSSlotsR
{
public:
  enum    { SIZE=N };
protected:
  bool          m_ondistribution;
  unsigned int  m_holcounter_x2[SIZE*2];   // 0 - slot is empty, 1+ is occured+counter (1 is new), and for not use special KEY values (aka -1)
  Key           m_holding_x2[SIZE*2];          // comparable, copyable, default constructor,   SIZE*2 for newices
  
  int           m_newices_start;
  int           m_newices_count;
  
  bool          m_reserveds[SIZE];
  
  int           m_corr_orderslot_x2[SIZE*2];
  int           m_corr_orderslot_ctr;
public:
  BSSlotsR() { clear(); for (int s=0; s<SIZE; s++) m_reserveds[s] = false; }
  
  int     size() const { return SIZE; }
  int     count() const { return SIZE; }
  int           slot_by_key(const Key& k) const {   for (int s=0; s<SIZE; s++)  if (m_holcounter_x2[s] && m_holding_x2[s] == k) return s;   
                                                    return -1;  }
  int           slot_by_key(const Key& k, unsigned int* counter) const { for (int s=0; s<SIZE; s++) 
                                                    if (m_holcounter_x2[s] && m_holding_x2[s] == k){ *counter = m_holcounter_x2[s]; return s; }
                                                    *counter = 0; return -1;  }
  int           slot_in_use(int s) const { return m_holcounter_x2[s]; }
  int           slot_in_use_or_newice(int s) const { if (m_holcounter_x2[s]) return m_holcounter_x2[s]; return s >= m_newices_start && s < m_newices_start + m_newices_count ? 1 : 0; }
  const Key&    key_by_slot(int s) const  { return m_holding_x2[s];  }
  const Key&    key_by_slot(int s, unsigned int* counter) const  { *counter = m_holcounter_x2[s]; return m_holding_x2[s];  }
  const Key&    key_by_slot(int s, unsigned int* counter, bool* distributed) const  { *counter = m_holcounter_x2[s]; *distributed = m_corr_orderslot_x2[s] != -1; return m_holding_x2[s];  }
  Key&          key_by_slot(int s) { return m_holding_x2[s];  }
  Key&          key_by_slot(int s, unsigned int* counter) { *counter = m_holcounter_x2[s]; return m_holding_x2[s];  }
  Key&          key_by_slot(int s, unsigned int* counter, bool* distributed) { *counter = m_holcounter_x2[s]; *distributed = m_corr_orderslot_x2[s] != -1; return m_holding_x2[s];  }
  int           order_by_slot(int s) const {  if (s < 0 || s >= SIZE) return -1;  return m_corr_orderslot_x2[s];  }
  int           order_by_slot(int s, unsigned int* counter) const {  if (s < 0 || s >= SIZE){ *counter = 0; return -1; } *counter = m_holcounter_x2[s]; return m_corr_orderslot_x2[s]; }
public:
  bool    ondistribution() const { return m_ondistribution; }
  void    distribute(const Key ks[], int ksfilled)
  {
    distribute_begin();
    for (int k=0; k<ksfilled; k++)
      distribute_me(ks[k]);
    distribute_end();
  }
  void    clear(){ m_ondistribution = false; for (int s=0; s<SIZE; s++) m_holcounter_x2[s] = 0;  m_newices_start = m_newices_count = 0; m_corr_orderslot_ctr = 0; }
  void    manual_distribute(int s, const Key& k)
  {
    /// Manual Assignment #0
    m_reserveds[s] = k == m_holding_x2[s];
    m_holding_x2[s] = k;
    m_holcounter_x2[s] = 1;
    m_corr_orderslot_x2[s] = m_corr_orderslot_ctr++;
  }

  void    distribute_begin()
  {
    m_ondistribution = true;
    m_newices_start = 0;
    for (int s=0; s<SIZE; s++)
    { 
      m_corr_orderslot_x2[s] = -1;
      m_corr_orderslot_x2[SIZE + s] = -1;
      if (m_holcounter_x2[s] != 0 || m_reserveds[s])
        m_newices_start = s+1;
    }
    m_newices_count = 0;
    m_corr_orderslot_ctr = 0;
  }
  void    distribute_me(const Key& k, bool* newice=nullptr, int* slot_or_tempnewiceslot=nullptr)
  {
    int foundedslot = -1;
    for (int s=0; s<SIZE*2; s++)
    {
      if (m_holcounter_x2[s])
      {
        if (m_holding_x2[s] == k)
        {
          /// Assignment to slot #1
          m_holding_x2[s] = k; // explicit put
          if (m_corr_orderslot_x2[s] == -1)
          {
            m_holcounter_x2[s] += 1;
            m_corr_orderslot_x2[s] = m_corr_orderslot_ctr++;
          }
          foundedslot = s;
          break;
        }
      }
      else if (s < SIZE && m_reserveds[s] && m_holding_x2[s] == k)
      {
        /// Assignment to slot #2
        m_holding_x2[s] = k; // explicit put
        m_holcounter_x2[s] = 1;
        m_corr_orderslot_x2[s] = m_corr_orderslot_ctr++;
        foundedslot = s;
        break;
      }
    } //for
    
    if (foundedslot != -1)
    {
      if (newice)                   *newice = false;
      if (slot_or_tempnewiceslot)   *slot_or_tempnewiceslot = foundedslot;
    }
    else
    {
      int sn = m_newices_start + m_newices_count;
      if (newice)                   *newice = true;
      if (slot_or_tempnewiceslot)   *slot_or_tempnewiceslot = sn;
      
      m_holding_x2[sn] = k;
      m_holcounter_x2[sn] = 1;
      m_corr_orderslot_x2[sn] = m_corr_orderslot_ctr++;
      m_newices_count += 1;
    }
  }
  void    distribute_end()
  {
    int n=0;
//    int r_s=SIZE;
    for (int s=0; s<SIZE; s++)
      if (m_corr_orderslot_x2[s] == -1)
      {
        m_holcounter_x2[s] = 0;
        if (m_reserveds[s] == false)
          if (n < m_newices_count)
          {
            /// Assignment to slot #3
            if (s != m_newices_start + n)
            {
              m_holding_x2[s] = m_holding_x2[m_newices_start + n];
              m_holcounter_x2[s] = m_holcounter_x2[m_newices_start + n];
              m_corr_orderslot_x2[s] = m_corr_orderslot_x2[m_newices_start + n];
              m_holcounter_x2[m_newices_start + n] = 0;
            }
            n += 1;
          }
      }
    m_newices_count = 0;
    m_ondistribution = false;
  }
  void    distribute_collapse_end()
  {
    const int CSIZE = m_newices_start + m_newices_count;
    int s=0;
    for (; s<CSIZE; s++)
      if (m_corr_orderslot_x2[s] == -1)
      {
        m_holcounter_x2[s] = 0;
        if (s < SIZE && m_reserveds[s])
          continue;
        /// peretaskivanie
        int ss=s+1;
        for (; ss<CSIZE; ss++)
          if (m_corr_orderslot_x2[ss] != -1)
            break;
        if (ss < CSIZE)
        {
          /// Assignment to slot #3
          m_holding_x2[s] = m_holding_x2[ss];
          m_holcounter_x2[s] = m_holcounter_x2[ss];
          m_corr_orderslot_x2[s] = m_corr_orderslot_x2[ss];
          m_holcounter_x2[ss] = 0;
          m_corr_orderslot_x2[ss] = -1;
        }
        else
          break;
      }
    for (; s<SIZE; s++)
      if (m_corr_orderslot_x2[s] == -1)
        m_holcounter_x2[s] = 0;
    
    m_newices_count = 0;
    m_ondistribution = false;
    
//    const int CSIZE = m_newices_start;
//    int n=0;
//    int s=0;
//    for (; s<CSIZE; s++)
//      if (m_corr_orderslot_x2[s] == -1)
//      {
//        m_holcounter_x2[s] = 0;
//        if (m_reserveds[s])
//          continue;
//        /// peretaskivanie
//        int ss=s+1;
//        for (; ss<CSIZE; ss++)
//          if (m_corr_orderslot_x2[ss] != -1)
//            break;
//        if (ss < CSIZE)
//        {
//          /// Assignment to slot #3
//          m_holding_x2[s] = m_holding_x2[ss];
//          m_holcounter_x2[s] = m_holcounter_x2[ss];
//          m_holcounter_x2[ss] = 0;
//          m_corr_orderslot_x2[s] = m_corr_orderslot_x2[ss];
//          m_corr_orderslot_x2[ss] = -1;
//        }
//        else
//          break;
//      }
          
//    for (; s<SIZE && n < m_newices_count; s++)
//      if (m_corr_orderslot_x2[s] == -1)
//      {
//        /// Assignment to slot #4
//        if (s != m_newices_start + n)
//          m_holding_x2[s] = m_holding_x2[m_newices_start + n];
//        m_holcounter_x2[s] = 1;
//        m_corr_orderslot_x2[s] = m_corr_ordernewices[n];
////        m_reserveds[s] = false;
//        n += 1;
//      }
    
//    for (; s<SIZE; s++)
//      if (m_corr_orderslot_x2[s] == -1)
//        m_holcounter_x2[s] = 0;
    
//    m_newices_count = 0;
//    m_ondistribution = false;
  }
  
  int count_newices() const { return m_newices_count; }
public:
  bool    tryReserve(const Key& k)
  {
    bool rsvd = false;
    for (int s=0; s<SIZE; s++)
      if (m_holcounter_x2[s] != 0 && m_holding_x2[s] == k)    // !=0 is on priority
      {
        m_reserveds[s] = true;
        rsvd = true;
        break;
      }
    if (!rsvd)
    {
      for (int s=0; s<SIZE; s++)
        if (m_holcounter_x2[s] == 0 && m_holding_x2[s] == k)
        {
          m_reserveds[s] = true;
          rsvd = true;
          break;
        }
    }
    return rsvd;
  }
  bool    tryReserve(const Key& k, int slot)
  {
    if (slot < 0 || slot >= SIZE)
      return false;
    
    if (m_holcounter_x2[slot])
    {
      if (m_holding_x2[slot] == k)
      {
        m_reserveds[slot] = true;
        return true;
      }
      return false;
    }
    for (int s=0; s<SIZE; s++)
      if (m_holcounter_x2[s] && m_holding_x2[s] == k)
        return false;
      
    m_holding_x2[slot] = k;
    m_reserveds[slot] = true;
    return true;
  }
  bool    reserved(const Key& k) const { for (int s=0; s<SIZE; s++) if (m_holding_x2[s] == k) return m_reserveds[s]; return false; }
};

#endif // BSSLOTS_RESERVABLE_H
