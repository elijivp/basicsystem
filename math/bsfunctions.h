#ifndef BSFUNCTIONS_H
#define BSFUNCTIONS_H

#include <math.h>

inline float  fclamp(float v, float a, float b){ return v < a? a : v > b? b : v; }
inline float  fclamp_from(float v, float a){ return v < a? a : v; }
inline float  fclamp_to(float v, float b){ return v > b? b : v; }
inline float  fmix(float a, float b, float c){ return a*(1.0f - c) + c*b; }
inline float  fsqr(float a){ return a*a; }
inline float  fquad(float a){ return a*a*a*a; }
inline float  fsixt(float a){ return a*a*a*a*a*a; }
inline int    fround(float v){ return v >= 0.0f ? int(v + 0.5f) : int(v - float(int(v-1)) + 0.5f) + int(v-1); }
inline void   framp01(float* varr, int count){ for (int i=0; i<count; i++)  varr[i] = i/float(count-1); }


inline float  bsf_0C_parabola(float x, float finalC){  return finalC*x*x; }
///  1 |                                                                                         x
///    |                                                                                      xxx 
///    |                                                                                   xxx www
///    |                                                                               xxxxwwww ++
///    |                                                                            xxxxwwww ++++       x =0.99
///    |                                                                         xxxxwwww++++     
///    |                                                                     xxxxxwww+++++              w =0.90
///    |                                                                  xxxxwww+++++            
///    |                                                              xxxxwww+++++             ooo      + =0.80
///    |                                                         xxxxxwww++++            oooooo   
///    |                                                     xxxxxwww+++          ooooooo               o =0.50
///    |                                                xxxxxwww+++        oooooooo               
///    |                                          xxxxxxwww+++     ooooooooo                            * =0.10
///    |                                   xxxxxxxxww++   oooooooooo                              
///    |                           xxxxxxxxxww++ooooooooooo                                    ***
///    |                xxxxxxxxxxxxw++oooooooo           *************************************   
///    |xxxxxxxxxxxxxxxxw+ooooo****************************                                       
///  0 TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT 1



inline float  bsf_0C_grumpy(float x, float finalC){ return 1.0f - (1.0f / (1.0f + (1.0f/(1.0f - finalC)-1.0f)*x)); }
///  1 |                            xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
///    |         xxxxxxxxxxxxxxxxxxxx                                                             
///    |     xxxx                                             wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww
///    |   xx                              wwwwwwwwwwwwwwwwwww                          ++++++++++
///    |  xx                     wwwwwwwwwww                     ++++++++++++++++++++++++               x =0.99
///    |  x                wwwwwww                 +++++++++++++++                                
///    | x            wwwwww             ++++++++++                                                     w =0.90
///    |           wwww          ++++++++                                                         
///    | x       www        ++++++                                                     ooooooooooo      + =0.80
///    |x      ww      +++++                                         ooooooooooooooooooo          
///    |     ww     ++++                               ooooooooooooooo                                  o =0.50
///    |    ww   +++                       oooooooooooo                                           
///    |x  w  +++                ooooooooooo                                                            * =0.10
///    |  w +++         oooooooooo                                                                
///    | w+++    oooooooo                                                                  *******
///    |ww+ooooooo                **********************************************************      
///    |xoo***********************                                                                
///  0 TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT 1



inline float  bsf_1C_smile(float x, float finalC){  return 1.0f/(1.0f + (1.0f/finalC - 1.0f)*x); }
///  1 |xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
///    |**   ooooooo          ++++++++++++++++++++++++++  wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww
///    | **         oooooooo                            +++++++++++++++++++++++++++++             
///    |  **               ooooooooo                                                 +++++++++++++
///    |   **                      ooooooooooo                                                          x =0.99
///    |    **                               oooooooooooo                                         
///    |     **                                         ooooooooooooooo                                 w =0.90
///    |       **                                                     oooooooooooooooooo          
///    |         ***                                                                    oooooooooo      + =0.80
///    |           ****                                                                           
///    |              *****                                                                             o =0.50
///    |                  ******                                                                  
///    |                        *********                                                               * =0.10
///    |                                ***************                                           
///    |                                              *****************************               
///    |                                                                           ***************
///    |                                                                                          
///  0 TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT 1



inline float  bsf_C0_grumpy(float x, float startC){ return 1.0f - 1.0f/(1.0f + startC/(1.0f-startC)*(1.0f-x)); }
///  1 |xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx              
///    |wwwwwwwwwwwwwww                                                            xxxxxxxx       
///    |               wwwwwwwwwwwwwwwwwwwwwwwwwwwww                                       xxx    
///    |+++++++++++++++++                          wwwwwwwwwwwwwww                           xx   
///    |                 +++++++++++++++++++                     wwwwwwwww                     x        x =0.99
///    |                                    +++++++++++++                 wwwwww               xx 
///    |                                                ++++++++++             wwwww            x       w =0.90
///    |                                                         ++++++++          wwww           
///    |oooooooooo                                                      ++++++        www       x       + =0.80
///    |          ooooooooooooooooo                                           ++++       ww      x
///    |                           oooooooooooooo                                 ++++     ww           o =0.50
///    |                                         ooooooooooo                         ++++   ww    
///    |                                                    ooooooooooo                 +++  ww  x      * =0.10
///    |                                                              ooooooooo            ++ ww  
///    |                                                                      oooooooo       ++ww 
///    |****************************************                                      ooooooo  +ww
///    |                                       *********************************************oooo+x
///  0 TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT 1




inline float  bsf_C1_smile(float x, float startC){ return 1.0f/(1.0f + (1.0f-startC)/startC*(1.0f-x)); }
///  1 |xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
///    |wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww  ++++++++++++++++++++++++++          ooooooo   **
///    |            ++++++++++++++++++++++++++++++                            oooooooo         ** 
///    |+++++++++++++                                                 ooooooooo               **  
///    |                                                    ooooooooooo                      **         x =0.99
///    |                                         ooooooooooo                                **    
///    |                           oooooooooooooo                                          **           w =0.90
///    |          ooooooooooooooooo                                                      **       
///    |oooooooooo                                                                    ***               + =0.80
///    |                                                                           ****           
///    |                                                                       *****                    o =0.50
///    |                                                                  ******                  
///    |                                                         *********                              * =0.10
///    |                                           ***************                                
///    |               *****************************                                              
///    |***************                                                                           
///    |                                                                                          
///  0 TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT 1




inline float  bsf_0C_submissive(float x, float finalC){ return x/(1.0f + (1.0f/finalC - 1.0f)*fabs(x)); }
///  1 |                                                                                     xxxxx
///    |                                                                                xxxxxx  ww
///    |                                                                          xxxxxx wwwwwww  
///    |                                                                     xxxxxxwwwwwww   +++++
///    |                                                                xxxxxxwwwww  ++++++++           x =0.99
///    |                                                          xxxxxxwwwww++++++++             
///    |                                                     xxxxxxwwww+++++++                          w =0.90
///    |                                                xxxxxxwww+++++                            
///    |                                          xxxxxxwww++++                         oooooooooo      + =0.80
///    |                                     xxxxxxww+++              oooooooooooooooooo          
///    |                                xxxxxxw+++      ooooooooooooooo                                 o =0.50
///    |                          xxxxxxw++  oooooooooooo                                         
///    |                     xxxxxxw+ooooooooo                                                          * =0.10
///    |                xxxxxx+ooooo                                                              
///    |          xxxxxxwooo                                                                      
///    |     xxxxxxo******************************************************************************
///    |xxxxxx******                                                                              
///  0 TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT 1


inline float  bsf_1CC_bell2(float x, float finalCpow2){ float v = 1.0f/(1.0f + (1-finalCpow2)/finalCpow2*x*x); return v*v;}
///  1 |xxxxxxxxxxxxxxxx                                                                          
///    | *oo ++wwwwww  xxxxxxxxxxxxx                                                              
///    |  *oo   ++++wwwww          xxxxxxxxxx                                                     
///    |   * o     +++  wwww                xxxxxxxxx                                             
///    |   *  o      +++    wwww                    xxxxxxxx                                            x =0.65
///    |    *  o        +++    wwww                        xxxxxxxxx                              
///    |    *  oo         +++     wwww                             xxxxxxxx                             w =0.27
///    |     *  oo          +++       wwww                                 xxxxxxxx               
///    |     **  oo            +++       wwwww                                    xxxxxxxxx             + =0.15
///    |      *    o             ++++        wwwww                                         xxxxxxx
///    |       *    o               ++++         wwwww                                                  o =0.03
///    |       **    oo                +++++          wwwwww                                      
///    |        **     oo                  ++++++          wwwwwwww                                     * =0.01
///    |         ***     ooo                    +++++++           wwwwwwwwww                      
///    |           ***     ooooo                      +++++++++++          wwwwwwwwwwwwwwww       
///    |             *******    ooooooooooo                      +++++++++++++++++++++++++wwwwwwww
///    |                   ***************ooooooooooooooooooooooooooooooooooooooooooooooo+++++++++
///  0 TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT 1


inline float  bsf_1CCCC_bell4(float x, float finalCpow4){ float v = 1.0f/(1.0f + (1-finalCpow4)/finalCpow4*x*x); return v*v*v*v;}
///  1 |xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx                                                       
///    |   **ooo++++wwwwwwwwww             xxxxxxxxxxxxxxxxxxxxxxxxxxx                            
///    |     **  oooo +++++  wwwwwwww                                 xxxxxxxxxxxxxxxxxxxx        
///    |      **    ooo    ++++     wwwwwww                                              xxxxxxxxx
///    |       **      ooo    ++++        wwwwwww                                                       x =0.95
///    |         *       ooo      ++++          wwwwww                                            
///    |          **       ooo        ++++           wwwwwww                                            w =0.70
///    |           **         ooo        +++++             wwwwww                                 
///    |            **          ooo          ++++                wwwwww                                 + =0.50
///    |             ***           ooo           +++++                wwwwwww                     
///    |               **            oooo            +++++                   wwwwwww                    o =0.30
///    |                ***             oooo             ++++++                     wwwwwwww      
///    |                  ***               oooo               ++++++                       wwwwww      * =0.10
///    |                    ***                 oooooo               ++++++++                     
///    |                       ****                  oooooooo                ++++++++++++         
///    |                           *********                 oooooooooooooooo           ++++++++++
///    |                                   **********************************ooooooooooooooooooooo
///  0 TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT 1


inline float  bsf_CC1_bell2(float x, float finalCpow2){ float v = 1.0f/(1.0f + (1-finalCpow2)/finalCpow2*(1-x)*(1-x)); return v*v; }
///  1 |                                                                          xxxxxxxxxxxxxxxx
///    |                                                              xxxxxxxxxxxxx  wwwwww++ oo* 
///    |                                                     xxxxxxxxxx          wwwww++++   oo*  
///    |                                             xxxxxxxxx                wwww  +++     o *   
///    |                                      xxxxxxxx                    wwww    +++      o  *         x =0.65
///    |                              xxxxxxxx                         wwww    +++        o  *    
///    |                       xxxxxxxx                             www      +++         oo  *          w =0.27
///    |               xxxxxxxx                                 wwww       +++          oo  *     
///    |       xxxxxxxxx                                    wwwww       +++            oo  **           + =0.15
///    |xxxxxxx                                         wwwww        ++++             o    *      
///    |                                            wwwww         ++++              oo    *             o =0.03
///    |                                      wwwwww          +++++                oo    **       
///    |                               wwwwwwww          ++++++                  oo     **              * =0.01
///    |                      wwwwwwwwww           +++++++                    ooo     ***         
///    |       wwwwwwwwwwwwwwww          +++++++++++                      ooooo     ***           
///    |wwwwwwww+++++++++++++++++++++++++                      ooooooooooo    *******             
///    |+++++++++ooooooooooooooooooooooooooooooooooooooooooooooo***************                   
///  0 TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT 1



inline float  bsf_CCCC1_bell2(float x, float finalCpow4){ float v = 1.0f/(1.0f + (1-finalCpow4)/finalCpow4*(1-x)*(1-x)); return v*v*v*v; }
///  1 |                                                                               xxxxxxxxxxx
///    |                                                                      xxxxxxxxx  wwww++oo 
///    |                                                                xxxxxxx       wwww++  oo* 
///    |                                                           xxxxxx           www ++    o*  
///    |                                                      xxxxx               ww  +++    o *        x =0.65
///    |                                                xxxxxx                 www   ++     oo**  
///    |                                            xxxxx                    www   +++      o *         w =0.27
///    |                                       xxxxxx                      www    ++       o  *   
///    |                                  xxxxxx                         www    +++       oo *          + =0.15
///    |                            xxxxxx                            www      ++         o  *    
///    |                      xxxxxxx                              wwww      ++          o   *          o =0.03
///    |               xxxxxxxx                                 wwww      +++           o   *     
///    |      xxxxxxxxxx                                    wwwww       +++            oo  **           * =0.01
///    |xxxxxxx                                         wwwww        ++++            oo    *      
///    |                                         wwwwwww        +++++              ooo   **       
///    |                         wwwwwwwwwwwwwwww    +++++++++++               ooooo   ***        
///    |wwwwwwwwwwwwwwwwwwwwwwwwww++++++++++++++++++++oooooooooooooooooooooooooo********          
///  0 TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT 1


/********/
/********/
/********/
/********/
/********/
/********/


inline float  bsf_step(float x, float xpos, float speed=200.0f){ return 0.5f + 0.5f*(x-xpos)*speed/(1.0f + fabs(x-xpos)*speed); }
///  1 |                                                xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
///    |                                              xxx                                         
///    |                                             xx                                           
///    |                                                                                          
///    |                                             x                                                  x =0.99
///    |                                                                                          
///    |                                             x                                                  
///    |                                                                                          
///    |                                                                                                
///    |                                                                                          
///    |                                            x                                                   
///    |                                                                                          
///    |                                            x                                                   
///    |                                                                                          
///    |                                           xx                                             
///    |                                         xxx                                              
///    |xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx                                                
///  0 TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT 1


inline float  bsf_blocker(float x, float xpos, float speed=200.0f){ return 0.5f + 0.5f*(xpos-x)*speed/(1.0f + fabs(xpos-x)*speed); }
///  1 |************                                                                              
///    |           *****                                                                          
///    |                *                                                                         
///    |                 *                                                                        
///    |                                                                                          
///    |                 *                                                                        
///    |                                                                                          
///    |                                                                                          
///    |                                                                                          
///    |                  *                                                                       
///    |                                                                                          
///    |                                                                                          
///    |                  *                                                                             * =0.20
///    |                  *                                                                       
///    |                   *                                                                      
///    |                    *****                                                                 
///    |                        ******************************************************************
///  0 TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT 1



/********/
/********/
/********/
/********/
/********/
/********/



inline float  bsf_curver_full(float x, float coeff){ return x + (x-1)*x*coeff; }        // coeff unlimited -..+
///  1 |                                                                          **********ooo+xx
///    |                                                              ************ oooooo+++wxxxx 
///    |                                                      *********    oooooooo+++++wwxxxx    
///    |                                                *******     oooooooo  ++++++wwwxxxx       
///    |                                          ******      ooooooo   +++++++wwwwwxxxx                x =1.00
///    |                                     ******     oooooo     ++++++  wwwwwxxxxx             
///    |                                ******    oooooo     ++++++   wwwwww xxxx                       w =0.50
///    |                            *****    oooooo    +++++++    wwwww  xxxxx                    
///    |                        *****   ooooo     ++++++     wwwww   xxxxx                              + =0.00
///    |                    *****  ooooo    +++++++    wwwwww    xxxxx                            
///    |                 **** ooooo    ++++++     wwwwww    xxxxxx                                      o =-0.50
///    |             *****ooooo  ++++++     wwwwww     xxxxxx                                     
///    |          ****ooooo+++++++   wwwwwww      xxxxxx                                                * =-1.00
///    |       ***oooo++++++  wwwwwwww     xxxxxxx                                                
///    |    **oo++++++wwwwwwwww    xxxxxxxxx                                                      
///    | *o++wwwwwwwwww xxxxxxxxxxxx                                                              
///    |xxxxxxxxxxxxxxxx                                                                          
///  0 TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT 1



inline float  bsf_curver(float x, float coeff){ return x + (x-1)*x*(2-x)*(coeff*2 - 1); }             // coeff 0..1
///  1 |                                                             ***********************ooo+xx
///    |                                                **************           oooooooo+++wxxxx 
///    |                                         ********               oooooooooo +++++wwxxxx    
///    |                                   *******             ooooooooo      ++++++wwwwxxx       
///    |                               *****            oooooooo        +++++++ wwwwwxxx                x =1.00
///    |                           ****           ooooooo          ++++++    wwww xxx             
///    |                       ****         oooooo           ++++++      wwww  xxxx                     w =0.75
///    |                    ****       oooooo          +++++++      wwwww   xxxx                  
///    |                 ****     ooooo           ++++++        wwwww    xxxx                           + =0.50
///    |              ****    oooo          +++++++        wwwwww     xxx                         
///    |            ***   oooo         ++++++          wwwww      xxxx                                  o =0.25
///    |         ***  oooo       ++++++           wwwwww       xxxx                               
///    |       *** oooo    +++++++           wwwwww        xxxx                                         * =0.00
///    |     **oooo   ++++++           wwwwww          xxxxx                                      
///    |   *oooo+++++++        wwwwwwww           xxxxxx                                          
///    | oo++++++    wwwwwwwwwww             xxxxxx                                               
///    |xxxxwwwwwwwww                 xxxxxxxx                                                    
///  0 TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT 1


        
/********/
/********/
/********/
/********/
/********/
/********/

        

inline float  bsf_interpolator(float x, float coeff){ return x - 2*coeff*(x-1)*x*(1-2*x); }
///  1 |                                                                                    **owxx
///    |                                                                               ***oo+wxx  
///    |                                                                          ***ooo++wxxx    
///    |                                                                    *****ooo+++wwxxx      
///    |                                                               ****ooooo+++wwwxxxx              x =1.00
///    |                                                          ***ooooo+++++wwwxxxxx           
///    |                                                     **oooo++++++wwwwwxxxxx                     w =0.75
///    |                                               *oo++++wwwwwwwwxxxxxxxx                    
///    |                           xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx                                 + =0.50
///    |                    xxxxxxxxwwwwwwww++++oo*                                               
///    |               xxxxxwwwww++++++oooo**                                                           o =0.25
///    |           xxxxxwww+++++ooooo***                                                          
///    |        xxxxwww+++ooooo****                                                                     * =0.00 line
///    |      xxxww++oooo*****                                                                    
///    |    xxxw++ooo***                                                                          
///    |  xxw+oo***                                                                               
///    |xxwo**                                                                                    
///  0 TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT 1
        
        
/********/
/********/
/********/
/********/
/********/
/********/
        
        



inline float  bsf_sigmoid_raisen(float x, float xpos, float ypos, float halfdiap=0.3f, float speed=4.0f){ return ypos + halfdiap*(x-xpos)*speed/(1.0f + fabs(x-xpos)*speed); }
///  1 |                                                                                          
///    |                                                                                          
///    |                                                                                          
///    |                                                                                          
///    |                                 ************************************ooooooooooooooooooooo      x =0.99
///    |                    **************                     ooooooooooooooo            ++++++++
///    |             *******                             ooooooo                    +++++++  wwwww      w =0.90
///    |          ****                                oooo                       ++++     wwww    
///    |        ***                                oooo                       +++      www     xxx      + =0.80
///    |    ****                                oooo                       ++++     wwww    xxxx  
///    |*****                             ooooooo                    +++++++  wwwwwww xxxxxxx           o =0.50
///    |                    ooooooooooooooo            +++++++++wwwwwwwwxxxxxxxxxxxxxx            
///    |wwwwwxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx                               * =0.10
///    |xxxxx                                                                                     
///    |                                                                                          
///    |                                                                                          
///    |                                                                                          
///  0 TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT 1
/// 
///  1 |                                          xxxxwwwww    +++++++++++++                      
///    |                                      xxxxx www  ++++++                                   
///    |                               xxxxxxxx  wwww +++                                         
///    |           xxxxxxxxxxxxxxxxxxxx    wwwwww  +++                                            
///    |xxxxxxxxxxxx            wwwwwwwwwwww    ++++                         ooooooooooooooooooooo      x =0.99
///    |wwwwwwwwwwwwwwwwwwwwwwwww        +++++++               ooooooooooooooo                    
///    |                  ++++++++++++++++               ooooooo                                        w =0.90
///    |++++++++++++++++++                            oooo                                        
///    |                                           oooo                                                 + =0.80
///    |                                        oooo                                              
///    |                                  ooooooo                                                       o =0.50
///    |                    ooooooooooooooo                              *************************
///    |ooooooooooooooooooooo                                 ************                              * =0.10
///    |                                                *******                                   
///    |                                             ****                                         
///    |                                           ***                                            
///    |                                ************                                              
///  0 TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT 1



inline float  bsf_sigmoid_raisen_05(float x){ return 0.5f + 2*(x-0.5f)/(1.0f + 2.0f*fabs(x-0.5f)); }
///  1 |                                                                                xxxxxxxxxx
///    |                                                                        xxxxxxxxx         
///    |                                                                  xxxxxxx                 
///    |                                                             xxxxxx                       
///    |                                                        xxxxx                                   
///    |                                                    xxxxx                                 
///    |                                                 xxxx                                           
///    |                                              xxx                                         
///    |                                           xxxx                                                 
///    |                                        xxxx                                              
///    |                                     xxxx                                                       
///    |                                 xxxxx                                                    
///    |                             xxxxx                                                              
///    |                       xxxxxx                                                             
///    |                 xxxxxxx                                                                  
///    |         xxxxxxxxx                                                                        
///    |xxxxxxxxxx                                                                                
///  0 TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT 1



inline float  bsf_sigmoid_raisen_ceiled(float x, float center_ypos){ return center_ypos + 4*(1.0f - center_ypos)*(x-0.5f)/(1.0f + 2.0f*fabs(x-0.5f)); }
///  1 |xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
///    |                                        wwwwwwwwwwwwwwwww+++++++++++++  ooooooooo****     
///    |                 wwwwwwwwwwwwwwwwwwwwwwww      ++++++++++         ooooooo  *****          
///    |wwwwwwwwwwwwwwwwww                      ++++++++             oooooo    ****               
///    |                               ++++++++++               ooooo      *****                        x =0.99
///    |                 +++++++++++++++                    ooooo       ****                      
///    |++++++++++++++++++                               oooo        ****                               w =0.90
///    |                                              ooo          ***                            
///    |                                           oooo         ***                                     + =0.80
///    |                                        oooo          ***                                 
///    |                                     oooo           ***                                         o =0.50
///    |                                 ooooo            **                                      
///    |                             ooooo              ***                                             * =0.10
///    |                       oooooo                  **                                         
///    |                 ooooooo                     **                                           
///    |         ooooooooo                          **                                            
///    |oooooooooo                              ****                                              
///  0 TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT 1



inline float  bsf_sigmoid_raisen_floored(float x, float center_ypos){ return center_ypos + 4*center_ypos*(x-0.5f)/(1.0f + 2.0f*fabs(x-0.5f)); }
///  1 |                                            xxww +++                            oooooooooo
///    |                                          xxww ++                       ooooooooo         
///    |                                         xxww+++                  ooooooo                 
///    |                                       xxww ++               oooooo                       
///    |                                     xxxww++            ooooo                                   x =0.99
///    |                                   xxxww+++         ooooo                                 
///    |                                 xxxww+++        oooo                                           w =0.90
///    |                               xxxww++        ooo                                         
///    |                             xxxww++       oooo                                                 + =0.80
///    |                          xxxww+++      oooo                                              
///    |                       xxxxww++      oooo                                                       o =0.50
///    |                    xxxxww++     ooooo                                                    
///    |                 xxxxww++    ooooo                                                              * =0.10
///    |             xxxxxw++  oooooo                                           ******************
///    |         xxxxxw++ooooooo                         ************************                 
///    |     xxxxxw+oooooo               ****************                                         
///    |xxxxxx+ooo************************                                                        
///  0 TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT 1



/********/
/********/
/********/
/********/
/********/
/********/



inline float  bsf_sigmoid_lessen(float x, float xpos, float ypos, float halfdiap=0.3f, float speed=4.0f){ return ypos + halfdiap*2*(xpos-x)*speed/(1.0f + 2.0f*fabs(xpos-x)*speed); }
///  1 |                                                                                          
///    |                                                                                          
///    |                                                                                          
///    |xxxxx                                                                                     
///    |wwwwwxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx                               x =0.99
///    |                    ooooooooooooooo            +++++++++wwwwwwwwxxxxxxxxxxxxxx            
///    |*****                             ooooooo                    +++++++  wwwwwww xxxxxxx           w =0.90
///    |    ****                                oooo                       ++++     wwww    xxxx  
///    |        ***                                oooo                       +++      www     xxx      + =0.80
///    |          ****                                oooo                       ++++     wwww    
///    |             *******                             ooooooo                    +++++++  wwwww      o =0.50
///    |                    **************                     ooooooooooooooo            ++++++++
///    |                                 ************************************ooooooooooooooooooooo      * =0.10
///    |                                                                                          
///    |                                                                                          
///    |                                                                                          
///    |                                                                                          
///  0 TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT 1
///
///  1 |                      +++++++++++++    wwwwwxxxx                                          
///    |                                   ++++++  www xxxxx                                      
///    |                                        ++++ wwww  xxxxxxxx                               
///    |                                            +++ wwwwwww    xxxxxxxxxxxxxxxxxxxx           
///    |ooooooooooooooooooooo                         ++++    wwwwwwwwwwww            xxxxxxxxxxxx      x =0.99
///    |                    ooooooooooooooo               +++++++        wwwwwwwwwwwwwwwwwwwwwwwww
///    |                                  ooooooo               ++++++++++++++++                        w =0.90
///    |                                        oooo                            ++++++++++++++++++
///    |                                           oooo                                                 + =0.80
///    |                                              oooo                                        
///    |                                                 ooooooo                                        o =0.50
///    |*************************                              ooooooooooooooo                    
///    |                        ************                                 ooooooooooooooooooooo      * =0.10
///    |                                   ******                                                 
///    |                                         ****                                             
///    |                                            ***                                           
///    |                                              ************                                
///  0 TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT 1



inline float  bsf_sigmoid_lessen_05(float x){ return 0.5f + 2*(0.5f-x)/(1.0f + 2.0f*fabs(0.5f-x)); }
///  1 |xxxxxxxxxx                                                                                
///    |         xxxxxxxxx                                                                        
///    |                 xxxxxxx                                                                  
///    |                       xxxxxx                                                             
///    |                             xxxxx                                                            
///    |                                 xxxxx                                                    
///    |                                     xxxx                                                       
///    |                                        xxxx                                              
///    |                                           xxxx                                                 
///    |                                              xxx                                         
///    |                                                 xxxx                                           
///    |                                                    xxxxx                                 
///    |                                                        xxxxx                                   
///    |                                                             xxxxxx                       
///    |                                                                  xxxxxxx                 
///    |                                                                        xxxxxxxxx         
///    |                                                                                xxxxxxxxxx
///  0 TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT 1



inline float  bsf_sigmoid_lessen_ceiled(float x, float center_ypos){ return center_ypos + 4*(1.0f - center_ypos)*(0.5f-x)/(1.0f + 2.0f*fabs(0.5f-x)); }
///  1 |xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
///    |     ****ooooooooo  +++++++++++++wwwwwwwwwwwwwwww                                         
///    |          *****  ooooooo         ++++++++++      wwwwwwwwwwwwwwwwwwwwwwww                 
///    |               ****    oooooo             +++++++                       wwwwwwwwwwwwwwwwww
///    |                  *****      ooooo               ++++++++++                                     x =0.99
///    |                      ****       ooooo                    +++++++++++++++                 
///    |                         ****        oooo                               ++++++++++++++++++      w =0.90
///    |                            ***         oooo                                              
///    |                               ***         oooo                                                 + =0.80
///    |                                 ***          ooo                                         
///    |                                   ***           oooo                                           o =0.50
///    |                                     ***            ooooo                                 
///    |                                       ***              ooooo                                   * =0.10
///    |                                         **                  oooooo                       
///    |                                           **                     ooooooo                 
///    |                                            **                          ooooooooo         
///    |                                              ***                               oooooooooo
///  0 TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT 1



inline float  bsf_sigmoid_lessen_floored(float x, float center_ypos){ return center_ypos + 4*center_ypos*(0.5f-x)/(1.0f + 2.0f*fabs(0.5f-x)); }
///  1 |oooooooooo                            +++ wwxx
///    |         ooooooooo                      +++ wwxx
///    |                 ooooooo                  +++wwxx
///    |                       oooooo               ++ wxxx
///    |                             ooooo            ++wwxxx                                           x =0.99
///    |                                 ooooo         +++wwxxx
///    |                                     oooo        +++wwxxx                                       w =0.90
///    |                                        oooo       +++wwxxx
///    |                                           oooo       ++wwxxx                                   + =0.80
///    |                                              ooo       +++wwxx
///    |                                                 oooo      ++wwxxxx                             o =0.50
///    |                                                    ooooo     ++wwxxxx
///    |                                                        ooooo    ++wwxxxx                       * =0.10
///    |******************                                           oooooo  ++wxxxxx
///    |                 ************************                         ooooooo++wxxxxx
///    |                                        *****************               oooooo+wxxxxx
///    |                                                        ************************ooo+xxxxxx
///  0 TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT 1





/********/
/********/
/********/
/********/
/********/
/********/


inline float  bsf_hill(float x, float coeff){ return (5*coeff)*(1.0f - 1.0f/(1.0f+x-x*x)); }
///  1 |                                 xxxxxxxxxxxxxxxxxxxxxxxx                                 
///    |                            xxxxx                        xxxxx                            
///    |                        xxxx                                  xxxx                        
///    |                     xxxx                                        xxxx                     
///    |                  xxxx           wwwwwwwwwwwwwwwwwwwwwwww           xxxx                        x =1.00
///    |                xxx       wwwwwww                        wwwwww        xxx                
///    |              xxx     wwwww                                    wwwww     xxx                    w =0.75
///    |            xxx   wwwww                                            wwwww   xxx            
///    |          xxx  wwww              ++++++++++++++++++++++++              wwww  xxx                + =0.50
///    |         xx wwww        +++++++++                        +++++++++        www  xx         
///    |       xx www     +++++++                                        +++++++     www xx             o =0.25
///    |      xxwww   +++++                                                    +++++   wwwxx      
///    |     xxww +++++                  oooooooooooooooooooooooo                  +++++ wwxx           * =0.00
///    |   xxww++++       ooooooooooooooo                        ooooooooooooooo       ++++wwxx   
///    |  xxw+++  ooooooooo                                                    ooooooooo  +++wxx  
///    | xxw+oooooo                                                                    oooooo+wxx 
///    |xx+oo********************************************************************************oo+xx
///  0 TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT 1



/********/
/********/
/********/
/********/
/********/
/********/


inline float  bsf_bell4(float x, float xpos=0.5f, float coeffLessThan1=0.9f){ float v = 1.0f/(1.0f + coeffLessThan1/(1.0f-coeffLessThan1)*(x-xpos)*(x-xpos)); return v*v*v*v; }
///  1 |***********************************oooo++wwwxxwww++oooo***********************************
///    |                           ooooooo+++++www xxxx www+++++ooooooo                           
///    |                      oooooo   ++++  ww    x  x    ww  ++++   oooooo                      
///    |                 ooooo      ++++   ww     x    x     ww   ++++      ooooo                 
///    |            oooooo       ++++     ww      x    x      ww     ++++       oooooo                  x =0.99  STRICTLY < 1
///    |        ooooo          +++      ww        x    x        ww      +++          ooooo        
///    |    ooooo           +++        ww        x      x        ww        +++           ooooo          w =0.85
///    |oooo             ++++        ww          x      x          ww        ++++             oooo
///    |               +++         www           x      x           www         +++                     + =0.65
///    |            +++          www            x       xx            ww           +++            
///    |        ++++            ww              x        x              ww            ++++              o =0.40
///    |    +++++             ww               x          x               ww             +++++    
///    |+++++              www                 x          x                 www              +++++      * =0.00
///    |+               wwww                  x            x                  wwww               +
///    |           wwwww                     x             xx                     wwwww           
///    |wwwwwwwwwww                       xxx                xxx                       wwwwwwwwwww
///    |xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx                    xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
///  0 TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT 1




#endif // BSFUNCTIONS_H
