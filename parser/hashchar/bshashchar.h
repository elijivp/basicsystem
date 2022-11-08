#ifndef BSHASHCHAR_H
#define BSHASHCHAR_H


class BSHashChar
{
public:
    virtual unsigned int        diap() const =0;
    virtual int                 hash(char) const =0;
    virtual ~BSHashChar(){}
};

#endif // BSHASHCHAR_H
