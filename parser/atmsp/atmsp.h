/** *********************************************************************** **
 ** Copyright (C) 1989-2013 Heinz van Saanen                                **
 **                                                                         **
 ** This file may be used under the terms of the GNU General Public         **
 ** License version 3 or later as published by the Free Software Foundation **
 ** and appearing in the file LICENSE.GPL included in the packaging of      **
 ** this file.                                                              **
 **                                                                         **
 ** This file is provided AS IS with NO WARRANTY OF ANY KIND, INCLUDING THE **
 ** WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR        **
 ** PURPOSE.                                                                **
 **                                                                         **
 ** Verson: 1.0.4                                                           **
 ** *********************************************************************** **/

#ifndef _ATMSP_H_INCLUDED_
#define _ATMSP_H_INCLUDED_

/** Includes **/
#include <string.h>   // copying operations
#include <csetjmp>    // longjump()
#include <cstdlib>    // strtod()
#include <cmath>      // Math. functions
#include <ctype.h>

#include "ez/BSCArray.h"
#include "../BSParserBase.h"

/** *********************************************************************** **
 ** Determine maximum sizes for stack and var/val/num/con arrays.           **
 ** Note that sizes may have chache-effects e.g. Play here for tuning       **
 ** *********************************************************************** **/
#define ATMSP_SIZE 256                // Stack, values-array and bytecode-operators
#define ATMSP_MAXNUM ATMSP_SIZE/2     // Numeric-array. Holds all numbers
#define ATMSP_MAXVAR ATMSP_SIZE/2     // Variables-array. Holds all variables
#define ATMSP_MAXCON ATMSP_SIZE/2    // Constants-array. Holds all constants


#define ATMSP_MAXVARLEN 32
#define ATMSP_MAXFUNLEN 16
#define ATMSP_MAXBUFFER 2048


/** *********************************************************************** **
 ** Templatized stack, minimalistic version without STL overhead. Spare all **
 ** error checks as these are done in the parser anyhow                     **
 ** *********************************************************************** **/
template <typename T>
class ATMSP_STACK {

	T stack[ATMSP_SIZE];    // Stack grows from left (position 0) to right
	long sp;                // Stack-pointer (-1 for empty stack)

public:

	/// Constructor and clear
	ATMSP_STACK() : sp(-1) {}
	void clear() { sp = -1; }

	/// Usual push/pop operations
	void push(T const &elem) { stack[++sp] = elem; }
	T pop() { return stack[sp--]; }

	/// Get/set stack top without push-operation
	T top() { return stack[sp]; }
	void setTop(T const &elem) { stack[sp] = elem; }
};


/** *********************************************************************** **
 ** Bytecode struct. Executes the bytecode produced by the parser. Once     **
 ** the bytecode contains a valid set of instructions, it acts completely   **
 ** independent from the parser itself.                                     **
 ** *********************************************************************** **/
template <typename T>
class ATMSB: public BSParserB
{
    template <typename _T> friend class ATMSP;
	/// Push num, var and con values onto the stack
	void ppush()  { stk.push(*val[valInd++]); }

	/// Most basic operators working for nearly any type. So int's, bignums, SSE2, ..
	void padd()   { T t(stk.pop()); stk.setTop(t+stk.top()); }
	void psub()   { T t(stk.pop()); stk.setTop(stk.top()-t); }
	void pmul()   { T t(stk.pop()); stk.setTop(t*stk.top()); }
	void pdiv()   { T t(stk.pop()); t!=(T)0 ? stk.setTop(stk.top()/t) : stk.setTop(T((fltErr=1)-1)); }
	void pchs()   { stk.setTop(-stk.top()); }

	#if !defined(COMPLEX) && !defined(MPFR)
	void pabs()   { stk.setTop(std::abs(stk.top())); }
	#else
	void pabs()   { stk.setTop(abs(stk.top())); }
	#endif

	#if !defined(COMPLEX)
	void psqrt()  { T t(stk.top()); t>=(T)0 ? stk.setTop(sqrt(t)) : stk.setTop(T((fltErr=1)-1)); }
	#else
	void psqrt()  { stk.setTop(sqrt(stk.top())); }
	#endif

	void ppow()   { T t(stk.pop()); stk.setTop(pow(stk.top(), t)); }
	void ppow2()  { stk.setTop(stk.top()*stk.top()); }
	void ppow3()  { stk.setTop(stk.top()*stk.top()*stk.top()); }
	void ppow4()  { stk.setTop((stk.top()*stk.top()) * (stk.top()*stk.top())); }

	/// Basic operators even working for compilers like MSVC
	void psin()   { stk.setTop(sin(stk.top())); }
	void pcos()   { stk.setTop(cos(stk.top())); }
	void ptan()   { stk.setTop(tan(stk.top())); }

	void psinh()  { stk.setTop(sinh(stk.top())); }
	void ptanh()  { stk.setTop(tanh(stk.top())); }
	void pcosh()  { stk.setTop(cosh(stk.top())); }

	void pexp()   { stk.setTop(exp(stk.top())); }
	void plog()   { stk.setTop(log(stk.top())); }
	void plog10() { stk.setTop(log10(stk.top())); }
	void plog2()  { stk.setTop(log10(stk.top())/log10((T)2)); }

	/// More basic operators, but not for complex
	#if !defined(COMPLEX)
	void pasin()  { T t(stk.top()); t>=(T)-1 && t<=(T)1 ? stk.setTop(asin(stk.top())) : stk.setTop(T((fltErr=1)-1)); }
	void pacos()  { T t(stk.top()); t>=(T)-1 && t<=(T)1 ? stk.setTop(acos(stk.top())) : stk.setTop(T((fltErr=1)-1)); }
	void patan()  { stk.setTop(atan(stk.top())); }
	void patan2() { T t(stk.pop()); stk.setTop(atan2(stk.top(), t)); }

	void pmax()   { T t(stk.pop()); if (t>stk.top()) stk.setTop(t); }
	void pmin()   { T t(stk.pop()); if (t<stk.top()) stk.setTop(t); }
	void psig()   { stk.top()>(T)0 ? stk.setTop((T)1) : stk.top()<(T)0 ? stk.setTop((T)-1) : stk.setTop((T)0); }

	void pfloor() { stk.setTop(floor(stk.top())); }
	void pround() { stk.setTop(floor(stk.top()+(T)0.5)); }
	#endif
    
private:
	/// Indices, stack and pointers to functions for operating on bytecode
	size_t opCnt, valInd;
	ATMSP_STACK<T> stk;
	void (ATMSB<T>::*fun[ATMSP_SIZE])();

private:
	/// All num, var and con values are consecutively mapped into the val-array.
	/// So in run() the bytecode operators work on the val-array only
	T *val[ATMSP_SIZE];
	T num[ATMSP_MAXNUM];
	T var[ATMSP_MAXVAR];
    
    /// Catch NaN/inf-errors for x/0 et al. 0==success, 1 else
    size_t fltErr, nopErr;
public:
    ATMSB(): nopErr(1){}
    
    inline  int     set(parserkey_t key, const T& value)
    {
        if ((unsigned)key >= ATMSP_MAXVAR)
            return EBS_KEYFAILURE;
        var[key] = value;
        return EBS_NORMAL;
    }

	/// Bytecode execution
    int     process(T& result)
    {
        if (nopErr != 0)
            return EBP_NOTPARSED;
		stk.clear(); 
        valInd = 0; 
        fltErr = 0;
		for (size_t i=0; i<opCnt; i++) 
            (*this.*fun[i])();
		result = fltErr == 0? stk.top() : 2;
        return EBP_NORMAL;
	}
public:
    virtual int     uniprocess(void* result, unsigned int rsize){  if (rsize < sizeof(T))   return EBP_OOMDST;   return process(*(T*)result);        }
    virtual int     uniset(parserkey_t key, const void* value){ return set(key, *(T*)value);    }
};


/** *********************************************************************** **
 ** Parser class. Parses a string and generates the bytecode. For certain   **
 ** kind of strings ("x^2", ...) the bytecode is optimzed for speed.        **
 ** *********************************************************************** **/
template <typename T>
class ATMSP: public BSParserP
{  
    /// Buffer
    char save[ATMSP_MAXBUFFER];

	/// Recursive bytecode generation
	char *cp;                         // Character-pointer for parsing
	void expression(ATMSB<T> &bc);    // Handle expression as 1.st recursion level
	void term(ATMSB<T> &bc);          // Handle terms as 2.nd recursion level
	void factor(ATMSB<T> &bc);        // Handle factors as last recursion level

	/// Little helper functions
    bool getVarOrFunc(char *pResult);       // Variable/constant extraction

	/// Error handling and inits
	jmp_buf errJmp;                   // Buffer address for leaving recursions on error
	void init(bool add_consts=true);                      // Init function, constant and error message lists

	/// Basic counters and indices
	size_t opCnt, varCnt, valInd, numInd, varInd, conInd, funInd;

	/// Lists. Note: 6/21 hardcoded here for not to waste any memory
    BSCArray<const char*, 21> funLst;              // Our 21 recognized functions abs..tanh
    BSCArray<char [ATMSP_MAXVARLEN], ATMSP_MAXVAR> varLst;    // Extracted variables (static or dynamic)
    BSCArray<T, ATMSP_MAXCON> conLst;               // Our constants. no default

    ATMSB<T>*                   pATMSB;
public:

	/// Constructor. Creates our lists funLst, conLst
	ATMSP(ATMSB<T> &bc, bool  const_included = true) {  pATMSB = &bc; init(const_included); }

    int     addSVars(unsigned int count, const char*    names[], const T values[], parserkey_t* keys=NULL)
    {
        int lastInd = conLst.size();
        if (!varLst.resize(lastInd + count) || !(conLst.resize(lastInd + count))) 
            return EPS_OOMVALS;
        for (unsigned int i=0; i<count; i++)
        {
            strcpy(varLst[lastInd + i], names[i]);
            conLst[lastInd + i] = values[i];
            if (keys)
                keys[i] = (parserkey_t)(lastInd + i);
        }
        return EPS_NORMAL;
    }

    int     addSVars(const char*    name, const T& value, parserkey_t* key=NULL)
    {
        int lastInd = conLst.size();
        if (!varLst.resize(lastInd + 1) || !(conLst.resize(lastInd + 1)))   
            return EPS_OOMVALS;
        strcpy(varLst[lastInd], name);
        conLst[lastInd + 1] = value;
        if (key)
            key = (parserkey_t)lastInd;
        return EPS_NORMAL;
    }

	/// Parse and simultaneously generate bytecode
	/// Returns noErr==0 on success, error code else
	int     parse(const char *inputstr);

public:
    unsigned        getDVarsCnt() const {  return (unsigned int)(varLst.size() - conLst.size());  }
	dvar_t          getDVarAt(unsigned idx) const { return dvar_t(varLst[conLst.size() + idx], parserkey_t(conLst.size() + idx)); }
};


/** *********************************************************************** **
 ** Init/error handling and little helper functions                         **
 ** *********************************************************************** **/
template <typename T>
void ATMSP<T>::init(bool add_consts) {

	// Default functions all/complex
	funLst.add("abs");  funLst.add("cos");  funLst.add("cosh");
	funLst.add("exp");  funLst.add("log");  funLst.add("log10");
	funLst.add("log2"); funLst.add("sin");  funLst.add("sinh");
	funLst.add("sqrt"); funLst.add("tan");  funLst.add("tanh");

	// Default functions all/cmath
	#if !defined(COMPLEX)
	funLst.add("asin");  funLst.add("acos");  funLst.add("atan");
	funLst.add("atan2"); funLst.add("max");   funLst.add("min");
	funLst.add("sig");   funLst.add("floor"); funLst.add("round");
	#endif
    
    conLst.clear();
    varLst.clear();

	// Default constants
    if (add_consts)
    {
        const char*     con_names[] = { "pi", "e" };
        double          con_values[] = { 3.141592653589793238462643383279L, 2.718281828459045235360287471353L };
        
        unsigned int csize = sizeof(con_names) / sizeof(const char*);
        varLst.resize(csize);
        conLst.resize(csize);
        for (unsigned int i=0; i<csize; i++)
        {
            strcpy(varLst[i], con_names[i]);
            conLst[i] = T(con_values[i]);
        }
    }
//	#if defined(COMPLEX)
//	conLst.add(CONTYPE("$i", T(0.0, 1.0)));
//	#endif
}

template <typename T>
bool ATMSP<T>::getVarOrFunc(char *pResult)       // Variable/constant or function extraction
{
    while ( isalnum(*cp) )    *pResult++ = *cp++;
    *pResult = '\0';
	return (*cp == '(' ? false : true);
}

/** *********************************************************************** **
 ** Core parser stuff                                                       **
 ** *********************************************************************** **/
template <typename T>
int  ATMSP<T>::parse(const char *inputstr) 
{
    pATMSB->nopErr = 1;

	// First always force recursion break on errors
	size_t eLevel = EPP_NORMAL;
	if ( (eLevel=setjmp(errJmp)) != EPP_NORMAL ) return (int)eLevel;

	// Prepare clean expression and variable strings
    
    size_t  savedlen = 0;
    {
        int sk_left = 0, sk_right = 0;  // static parenthesis check
        for (const char* pi=inputstr; *pi != '\0'; pi++)
        {
            if (*pi == ' ' || *pi == '\t')
                continue;
            if (*pi == '(')
                sk_left++;
            else if (*pi == ')')
            {
                sk_right++;
                if ( sk_right > sk_left ) longjmp(errJmp, EPP_PARENTHES);
            }
            save[savedlen++] = *pi;
        }
        if ( sk_right != sk_left ) longjmp(errJmp, EPP_PARENTHES);
    
        save[savedlen] = '\0';
        if ( savedlen == 0 ) longjmp(errJmp, EPP_ZEROINPUT);
    }

	// Reset all our counters and indices
	// opCnt  = Operator count. For bytecode and memory checks
	// varCnt = Variable count. For check if we have a constant expression
	// valInd = All num, var and con values are mapped into the bytecode-val-array
	// numInd = Numerical numbers array index
	opCnt = varCnt = valInd = numInd = 0;    
    
	// Run it once for parsing and generating the bytecode
    cp = &save[0];
	expression(*pATMSB);
    if (! (cp == &save[savedlen] ))
        return EPP_CONTINUOUS;
	pATMSB->opCnt = opCnt;
    
    pATMSB->nopErr = 0;
	return EPP_NORMAL;
}


template <typename T>
void ATMSP<T>::expression(ATMSB<T> &bc) {

	// Enter next recursion level
	term(bc);

	while ( *cp=='+' || *cp=='-' )
		if ( *cp++ == '+' ) {
			term(bc);
			bc.fun[opCnt++] = &ATMSB<T>::padd;
		}
		else {
			term(bc);
			bc.fun[opCnt++] = &ATMSB<T>::psub;
		}
}


template <typename T>
void ATMSP<T>::term(ATMSB<T> &bc) {

	// Enter next recursion level
	factor(bc);

	while ( *cp=='*' || *cp=='/' )
		if ( *cp++ == '*' ) {
			factor(bc);
			bc.fun[opCnt++] = &ATMSB<T>::pmul;
		}
		else {
			factor(bc);
			bc.fun[opCnt++] = &ATMSB<T>::pdiv;
		}
}


template <typename T>
void ATMSP<T>::factor(ATMSB<T> &bc) {

	/// Check available memory
	if ( numInd>=ATMSP_MAXNUM || valInd>=ATMSP_SIZE || opCnt>=ATMSP_SIZE ) longjmp(errJmp, EPP_OOMSTACK);

	/// Handle open parenthesis and unary operators first
	if ( *cp == '(' ) {
		++cp; expression(bc);
		if ( *cp++ != ')' ) longjmp(errJmp, EPP_PARENTHES);
	}
	else if ( *cp == '+' ) {
		++cp; factor(bc);
	}
	else if ( *cp == '-' ) {
		++cp; factor(bc);
		bc.fun[opCnt++] = &ATMSB<T>::pchs;
	}

	/// Extract numbers starting with digit or dot
	else if ( isdigit(*cp) || *cp=='.' ) {
		char *end;
		bc.num[numInd] = (T)strtod(cp, &end);
		bc.val[valInd++] = &bc.num[numInd++];
		bc.fun[opCnt++] = &ATMSB<T>::ppush;
		cp = end;
	}
    else
    {
        char    vfname[ATMSP_MAXVARLEN];
        bool    isVariable = getVarOrFunc(vfname);
        if ( isVariable ) 
        {
            for (varInd=0; varInd < varLst.size(); varInd++)
                if (strcmp(varLst[varInd], vfname) == 0)
                    break;
            if (varInd == varLst.size())
            {
                if (!varLst.resize(varInd + 1)) longjmp(errJmp, EPP_OOMVARS);
                strcpy(varLst[varInd], vfname);
            }
            
            bc.val[valInd++] = &bc.var[varInd];
            if (varInd < conLst.size())
            {
                bc.var[varInd] = conLst[varInd];
            }
            varCnt++;
            
            bc.fun[opCnt++] = &ATMSB<T>::ppush;
        }
        else         /// Extract functions
        {
            // Search function and advance cp behind open parenthesis
            for (funInd=0; funInd < funLst.size(); funInd++)
                if (strcmp(funLst[funInd], vfname) == 0)
                    break;
            if ( funInd == funLst.size() ) longjmp(errJmp, EPP_NOTFOUNDFUNC);
            
            ++cp; 
    
            // Set operator function and advance cp
            switch ( funInd ) {
                case  0: expression(bc); bc.fun[opCnt++] = &ATMSB<T>::pabs;    break;
                case  1: expression(bc); bc.fun[opCnt++] = &ATMSB<T>::pcos;    break;
                case  2: expression(bc); bc.fun[opCnt++] = &ATMSB<T>::pcosh;   break;
                case  3: expression(bc); bc.fun[opCnt++] = &ATMSB<T>::pexp;    break;
                case  4: expression(bc); bc.fun[opCnt++] = &ATMSB<T>::plog;    break;
                case  5: expression(bc); bc.fun[opCnt++] = &ATMSB<T>::plog10;  break;
                case  6: expression(bc); bc.fun[opCnt++] = &ATMSB<T>::plog2;   break;
                case  7: expression(bc); bc.fun[opCnt++] = &ATMSB<T>::psin;    break;
                case  8: expression(bc); bc.fun[opCnt++] = &ATMSB<T>::psinh;   break;
                case  9: expression(bc); bc.fun[opCnt++] = &ATMSB<T>::psqrt;   break;
                case 10: expression(bc); bc.fun[opCnt++] = &ATMSB<T>::ptan;    break;
                case 11: expression(bc); bc.fun[opCnt++] = &ATMSB<T>::ptanh;   break;
                #if !defined(COMPLEX)
                case 12: expression(bc); bc.fun[opCnt++] = &ATMSB<T>::pasin;   break;
                case 13: expression(bc); bc.fun[opCnt++] = &ATMSB<T>::pacos;   break;
                case 14: expression(bc); bc.fun[opCnt++] = &ATMSB<T>::patan;   break;
                case 15: expression(bc); bc.fun[opCnt++] = &ATMSB<T>::patan2;  break;
                case 16: expression(bc); ++cp; expression(bc); bc.fun[opCnt++] = &ATMSB<T>::pmax; break;
                case 17: expression(bc); ++cp; expression(bc); bc.fun[opCnt++] = &ATMSB<T>::pmin; break;
                case 18: expression(bc); bc.fun[opCnt++] = &ATMSB<T>::psig;    break;
                case 19: expression(bc); bc.fun[opCnt++] = &ATMSB<T>::pfloor;  break;
                case 20: expression(bc); bc.fun[opCnt++] = &ATMSB<T>::pround;  break;
                #endif
            }
            ++cp;
        }
	}

	/// At last handle univalent operators like ^ or % (not implemented here)
	if ( *cp == '^' ) {

		// Exponent a positive number? Try to optimize later
		bool optPow = isdigit( *++cp ) ? true : false;
		if ( *(cp+1) == '^' ) optPow = false;
		factor(bc);

		// Speed up bytecode for 2^2, x^3 ...
		if ( optPow ) {
			if ( *bc.val[valInd-1] == (T)2.0 ) {
				--valInd;
				bc.fun[opCnt-1] = &ATMSB<T>::ppow2;
			}
			else if ( *bc.val[valInd-1] == (T)3.0 ) {
				--valInd;
				bc.fun[opCnt-1] = &ATMSB<T>::ppow3;
			}
			else if ( *bc.val[valInd-1] == (T)4.0 ) {
				--valInd;
				bc.fun[opCnt-1] = &ATMSB<T>::ppow4;
			}
			// Exponent is a positive number, but not 2-4. Proceed with standard pow()
			else
				bc.fun[opCnt++] = &ATMSB<T>::ppow;
		}
		// Exponent is a not a number or negative. Proceed with standard pow()
		else
			bc.fun[opCnt++] = &ATMSB<T>::ppow;
	}

}

#endif    // _ATMSP_H_INCLUDED_
