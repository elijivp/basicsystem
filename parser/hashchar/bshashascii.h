#ifndef BSHASHASCII_H
#define BSHASHASCII_H

#include "BSHashChar.h"

class BSHashAsciiS: public BSHashChar
{
    unsigned int    m_diap;
//    float           m_weights[26 + 10];
public:
    BSHashAsciiS(unsigned int diapsize)
    {
        m_diap = diapsize;
        if (m_diap == 0)    m_diap = 1;
    }
public:
    virtual unsigned int        diap() const 
    {
        return m_diap;
    }
    virtual int                 hash(char c) const
    {
        int result = -1;
        if (c >= 'A' && c <= 'Z')
        {
            c = c - 'A' + 'a';
        }
        if (c >= 'a' && c <= 'z')
        {
            result = ((int)(c - 'a')) % m_diap;
        }
        else if (c >= '0' && c <= '9')
        {
            result = ((int)(c - '0')) % m_diap;
        }
        return result;
    }
};

#endif // BSHASHASCII_H
