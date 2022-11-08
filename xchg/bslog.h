/***********************************************************************/
// Обозначение файла:           log.h
// Назначение:					простое логирование на этапе отладки
// Входные данные:				defines
// Выходные данные:				отсутствуют
// Разработчик:					Власов Илья Александрович, 161, НИС-323
// Дата последней корректировки: см. дату изменения файла
/***********************************************************************/
#ifndef BSLOG_H
#define BSLOG_H


#ifndef WIN32
#include <qdebug.h>
#endif

#define L0G_(msg)                       LOG_(msg, 0)
#define L0G_1(msg, param)               LOG_1(msg, param, 0)
#define L0G_2(msg, p1,p2)               LOG_2(msg, p1,p2, 0)
#define L0G_3(msg, p1,p2,p3)            LOG_3(msg, p1,p2,p3, 0)
#define L0G_4(msg, p1,p2,p3,p4)         LOG_4(msg, p1,p2,p3,p4, 0)
#define L0G_INCOMP(msg, must, has)      LOG_INCOMP(msg, must, has, 0)
#define L0G_INVALID(msg, val)           LOG_INVALID(msg, val, 0)
#define L0G_INVALIDX(msg, val)          LOG_INVALIDX(msg, val, 0)
#define L0G_WRONG(a)                    LOG_WRONG(a, 0)

//#ifdef L1G_USE
#define L1G_(msg)                       LOG_(msg, 1)
#define L1G_1(msg, param)               LOG_1(msg, param, 1)
#define L1G_2(msg, p1,p2)               LOG_2(msg, p1,p2, 1)
#define L1G_3(msg, p1,p2,p3)            LOG_3(msg, p1,p2,p3, 1)
#define L1G_4(msg, p1,p2,p3,p4)         LOG_4(msg, p1,p2,p3,p4, 1)
#define L1G_INCOMP(msg, must, has)      LOG_INCOMP(msg, must, has, 1)
#define L1G_INVALID(msg, val)           LOG_INVALID(msg, val, 1)
#define L1G_INVALIDX(msg, val)          LOG_INVALIDX(msg, val, 1)
#define L1G_WRONG(a)                    LOG_WRONG(a, 1)
//#endif

//#ifdef L2G_USE
#define L2G_(msg)                       LOG_(msg, 2)
#define L2G_1(msg, param)               LOG_1(msg, param, 2)
#define L2G_2(msg, p1,p2)               LOG_2(msg, p1,p2, 2)
#define L2G_3(msg, p1,p2,p3)            LOG_3(msg, p1,p2,p3, 2)
#define L2G_4(msg, p1,p2,p3,p4)         LOG_4(msg, p1,p2,p3,p4, 2)
#define L2G_INCOMP(msg, must, has)      LOG_INCOMP(msg, must, has, 2)
#define L2G_INVALID(msg, val)           LOG_INVALID(msg, val, 2)
#define L2G_INVALIDX(msg, val)          LOG_INVALIDX(msg, val, 2)
#define L2G_WRONG(a)                    LOG_WRONG(a, 2)
//#endif

//#ifdef L3G_USE
#define L3G_(msg)                       LOG_(msg, 3)
#define L3G_1(msg, param)               LOG_1(msg, param, 3)
#define L3G_2(msg, p1,p2)               LOG_2(msg, p1,p2, 3)
#define L3G_3(msg, p1,p2,p3)            LOG_3(msg, p1,p2,p3, 3)
#define L3G_4(msg, p1,p2,p3,p4)         LOG_4(msg, p1,p2,p3,p4, 3)
#define L3G_INCOMP(msg, must, has)      LOG_INCOMP(msg, must, has, 3)
#define L3G_INVALID(msg, val)           LOG_INVALID(msg, val, 3)
#define L3G_INVALIDX(msg, val)          LOG_INVALIDX(msg, val, 3)
#define L3G_WRONG(a)                    LOG_WRONG(a, 3)
//#endif

#ifdef LOG_ONEANDONLY 
#define LOG_INIT(name)              		LOG_INIT(undef, name)
#define LOG_(msg)                     	LOG_(undef, msg)
#define LOG_1(msg, param)           		LOG_1(undef, msg, param)
#define LOG_2(msg, p1,p2)               LOG_2(undef, msg, p1, p2)
#define LOG_3(idmsg, p1,p2,p3)        	LOG_3(undef, msg, p1,p2,p3)
#define LOG_INCOMP(msg, must, has)      LOG_INCOMP(undef, msg, must, has)
#define LOG_INVALID(msg, val)         	LOG_INVALID(undef, msg, val)
#define LOG_INVALIDX(msg, val)          LOG_INVALIDX(undef, msg, val)
#define LOG_WRONG(a)                    LOG_WRONG(undef, a)
#endif

struct  LOG
{
  const char* log_name;
  int         log_ctr;
  short       log_lvl;
  char        log_hbuf[256];
  char        log_buf[256];
  LOG(const char* name="-", short lvl=1): log_name(name), log_ctr(1), log_lvl(lvl){}
  void        setlev1(){ log_lvl = 1; }
  void        setlev2(){ log_lvl = 2; }
  void        setlev3(){ log_lvl = 3; }
};

#ifdef LOG_USEPRINTF
	#ifdef WIN32
	#define L_G_PRINTPP qDebug
	#define L_G_PRINTCONST (void)0
	#else
	#define L_G_PRINTPP qDebug
	#define L_G_PRINTCONST (void)0
	#endif

	#define LOG_LVLCMP(bnd, lvl, op)        (lvl<=bnd? op : L_G_PRINTCONST)

	#include <stdio.h>
	#define LOG_INIT(name, lvl)             static LOG     bslog(name, lvl);

	#define LOG_CLASSINIT(name, lvl)        bslog.log_ctr = 1; \
                                          bslog.log_name = name; \
                                          bslog.log_lvl = lvl;

/*
	#define LOG_MCLASSINIT(id) \
										inline void	logInit(const char* name, short lvl) \
										{ \
											bslog.log_ctr = 0; \
											bslog.log_name = name; \
											bslog.log_lvl = lvl; \
										}
	*/									
										
	#define LOG_(msg, lvl)                  LOG_LVLCMP(bslog.log_lvl, lvl, L_G_PRINTPP(strcpy(bslog.log_buf, strcat(strcpy(bslog.log_hbuf, "%s-%03d:\t"), msg)), bslog.log_name, bslog.log_ctr++))
	#define LOG_1(msg, param, lvl)          LOG_LVLCMP(bslog.log_lvl, lvl, L_G_PRINTPP(strcpy(bslog.log_buf, strcat(strcpy(bslog.log_hbuf, "%s-%03d:\t"), msg)), bslog.log_name, bslog.log_ctr++, param))
	#define LOG_2(msg, p1,p2, lvl)          LOG_LVLCMP(bslog.log_lvl, lvl, L_G_PRINTPP(strcpy(bslog.log_buf, strcat(strcpy(bslog.log_hbuf, "%s-%03d:\t"), msg)), bslog.log_name, bslog.log_ctr++, p1, p2))
	#define LOG_3(msg, p1,p2,p3, lvl)       LOG_LVLCMP(bslog.log_lvl, lvl, L_G_PRINTPP(strcpy(bslog.log_buf, strcat(strcpy(bslog.log_hbuf, "%s-%03d:\t"), msg)), bslog.log_name, bslog.log_ctr++, p1, p2, p3))
	#define LOG_4(msg, p1,p2,p3,p4,lvl)     LOG_LVLCMP(bslog.log_lvl, lvl, L_G_PRINTPP(strcpy(bslog.log_buf, strcat(strcpy(bslog.log_hbuf, "%s-%03d:\t"), msg)), bslog.log_name, bslog.log_ctr++, p1, p2, p3, p4))
	#define LOG_INCOMP(msg, must, has, lvl)	LOG_LVLCMP(bslog.log_lvl, lvl, (L_G_PRINTPP("%s-%04d:\t%s incompatible: must be %d, has  %d\n", bslog.log_name, bslog.log_ctr++, msg, must, has)) )
	#define LOG_INVALID(msg, val, lvl)      LOG_LVLCMP(bslog.log_lvl, lvl, (L_G_PRINTPP("%s-%04d:\t%s is invalid: has %d value\n", bslog.log_name, bslog.log_ctr++, msg, val)) )
	#define LOG_INVALIDX(msg, val, lvl)     LOG_LVLCMP(bslog.log_lvl, lvl, (L_G_PRINTPP("%s-%04d:\t%s is invalid: has 0x%08x value\n", bslog.log_name, bslog.log_ctr++, msg, val)) )
	#define LOG_WRONG(a, lvl) { if (!a)     L_G_PRINTPP("%s-%04d:\t%s FAILED\n", bslog.log_name, bslog.log_ctr++, #a) }

#elif defined LOG_USEFILE
  #define LOG_INIT(name, lvl)             static FILE*  fbslog = fopen(#name + ".txt", "a"); \
                                          static LOG    bslog(name, lvl);
	#define LOG_(msg, lvl)                  fprintf(fbslog, "%s-%04d: %s\n", bslog.log_name, bslog.log_ctr++, msg)
	#define LOG_1(msg, param, lvl)          fprintf(fbslog, "%s-%04d: ", bslog.log_name, bslog.log_ctr++), fprintf(fbslog, param), fprintf(fbslog, "\n")
	#define LOG_2(msg, p1,p2, lvl)          fprintf(fbslog, "%s-%04d: ", bslog.log_name, bslog.log_ctr++), fprintf(fbslog, p1, p2), fprintf(fbslog, "\n")
	#define LOG_INCOMP(msg, must, has, lvl)	fprintf(fbslog, "%s-%04d: %s incompatible: must be %d, has  %d\n", bslog.log_name, bslog.log_ctr++, msg, must, has)
	#define LOG_INVALID(msg, val, lvl)      fprintf(fbslog, "%s-%04d: %s is invalid: has %d value\n", bslog.log_name, bslog.log_ctr++, msg, val)
	#define LOG_INVALIDX(msg, val, lvl)     fprintf(fbslog, "%s-%04d: %s is invalid: has 0x%08x value\n", bslog.log_name, bslog.log_ctr++, msg, val)
	#define LOG_WRONG(a, lvl) { if (!a)     fprintf(fbslog, "%s-%04d: %s FAILED\n", bslog.log_name, bslog.log_ctr++, #a) }

	#ifdef WIN32
	#define L_G_PRINTPP printf
	#define L_G_PRINTCONST (int)0
	#else
	#define L_G_PRINTPP qWarning
	#define L_G_PRINTCONST (void)0
	#endif

	#define LOG_LVLCMP(bnd, lvl, op)        (lvl<=bnd? op : L_G_PRINTCONST)

	#include <stdio.h>
	#define LOG_INIT(name, lvl)             static FILE*  fbslog = fopen(#name, "a"); \
                                          static LOG    bslog(name, lvl);
									
	#define LOG_CLASSINIT(name, lvl)        fbslog = fopen(#name, "a"); \
                                          bslog.log_ctr = 0; \
                                          bslog.log_name = name; \
                                          bslog.log_lvl = lvl;
  /*
	#define LOG_MCLASSINIT(id) \
									inline void	logInit(const char* name, short lvl) \
									{ \
										fbslog,id = fopen(#name, "a"); \
										bslog.log_ctr = 0; \
										bslog.log_name = name; \
										bslog.log_lvl = lvl; \
									}
	*/								
									
	#define LOG_(msg, lvl)                  LOG_LVLCMP(bslog.log_lvl, lvl, fprintf(fbslog,strcpy(bslog.log_buf, strcat(strcpy(bslog.log_hbuf, "%s-%03d: "), msg)), bslog.log_name, bslog.log_ctr++))
	#define LOG_1(msg, param, lvl)          LOG_LVLCMP(bslog.log_lvl, lvl, fprintf(fbslog,strcpy(bslog.log_buf, strcat(strcpy(bslog.log_hbuf, "%s-%03d: "), msg)), bslog.log_name, bslog.log_ctr++, param))
	#define LOG_2(msg, p1,p2, lvl)          LOG_LVLCMP(bslog.log_lvl, lvl, fprintf(fbslog,strcpy(bslog.log_buf, strcat(strcpy(bslog.log_hbuf, "%s-%03d: "), msg)), bslog.log_name, bslog.log_ctr++, p1, p2))
	#define LOG_3(msg, p1,p2,p3, lvl)       LOG_LVLCMP(bslog.log_lvl, lvl, fprintf(fbslog,strcpy(bslog.log_buf, strcat(strcpy(bslog.log_hbuf, "%s-%03d: "), msg)), bslog.log_name, bslog.log_ctr++, p1, p2, p3))
	#define LOG_4(msg, p1,p2,p3,p4,lvl)     LOG_LVLCMP(bslog.log_lvl, lvl, fprintf(fbslog,strcpy(bslog.log_buf, strcat(strcpy(bslog.log_hbuf, "%s-%03d: "), msg)), bslog.log_name, bslog.log_ctr++, p1, p2, p3, p4))
	#define LOG_INCOMP(msg, must, has, lvl)	LOG_LVLCMP(bslog.log_lvl, lvl, (fprintf(fbslog,"%s-%04d: %s incompatible: must be %d, has  %d\n", bslog.log_name, bslog.log_ctr++, msg, must, has)) )
	#define LOG_INVALID(msg, val, lvl)      LOG_LVLCMP(bslog.log_lvl, lvl, (fbslog,fprintf("%s-%04d: %s is invalid: has %d value\n", bslog.log_name, bslog.log_ctr++, msg, val)) )
	#define LOG_INVALIDX(msg, val, lvl)     LOG_LVLCMP(bslog.log_lvl, lvl, (fbslog,fprintf("%s-%04d: %s is invalid: has 0x%08x value\n", bslog.log_name, bslog.log_ctr++, msg, val)) )
	#define LOG_WRONG(a, lvl) { if (!a)     fprintf(fbslog,"%s-%04d: %s FAILED\n", bslog.log_name, bslog.log_ctr++, #a) }
	#undef LOG_USEFILE
#else

  #define LOG_INIT(name, lvl)
	#define LOG_CLASSINIT(name, lvl)        ((void)0)
	#define LOG_(msg, lvl)                  ((void)0)
	#define LOG_1(msg, param, lvl)          ((void)0)
	#define LOG_2(msg, p1,p2, lvl)          ((void)0)
	#define LOG_3(msg, p1,p2,p3, lvl)       ((void)0)
	#define LOG_INCOMP(msg, must, has, lvl)	((void)0)
	#define LOG_INVALID(msg, val, lvl)      ((void)0)
	#define LOG_INVALIDX(msg, val, lvl)     ((void)0)
	#define LOG_WRONG(a, lvl)               ((void)0)
#endif

#endif // BSLOG_H
