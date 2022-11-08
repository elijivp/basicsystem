#ifndef BSPARSERBASE_H
#define BSPARSERBASE_H


typedef unsigned int    parserkey_t;

class   BSParserB
{
public:
  enum    ERRROR_B_PROCESS    {   EBP_NORMAL=0, EBP_NOTPARSED, EBP_OOMDST   };
  enum    ERRROR_B_SET        {   EBS_NORMAL=0, EBS_NULLVALUE, EBS_OOMVALUE, EBS_KEYFAILURE };
  virtual int     uniprocess(void* result, unsigned int resultsize) =0;
  virtual int     uniset(parserkey_t, const void* value) =0;
	virtual ~BSParserB() {}
};

class   BSParserP
{
public:
  struct  dvar_t
  {
    const char*     pname;
    parserkey_t      key;
    dvar_t(const char*  k, parserkey_t  v){ pname = k; key = v; }
  };
  virtual unsigned        getDVarsCnt() const =0 ;
  virtual dvar_t          getDVarAt(unsigned idx) const =0;
public:
  enum    ERRROR_P_STATIC     {   EPS_NORMAL=0, EPS_OOMVALS   };
  enum    ERRROR_P_PARSE      {   EPP_NORMAL=0, EPP_NOTFOUNDFUNC, EPP_OOMVARS, EPP_CONTINUOUS, EPP_PARENTHES, EPP_OOMSTACK, EPP_NAN, EPP_OOMINPUT, EPP_ZEROINPUT   };
  virtual int     parse(const char* src)=0;
	virtual ~BSParserP(){}
};

#endif // BSPARSERBASE_H
