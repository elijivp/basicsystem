#ifndef VRDEFUNIFY_H
#define VRDEFUNIFY_H

#define DIMM_SMPLS  600
#define DIMM_VEERS  3
#define DIMM_VEERPK 40
#define DIMM_PKS    DIMM_VEERS*DIMM_VEERPK

#define DIMM_TARGETS 18

struct timesns_t
{
  int		sec;			// Время в секундах. Либо UTC, либо от старта системы, не регламентируется
  int		nsec;			// Время в наносекундах
};

struct	HSSync
{
  int		traktnum;		// Порядковый номер формирования данных. Служебная информация для некоторых режимов
  timesns_t	time;		// Время формирования данных. В режимах используется изменение этого времени
};

#endif // VRDEFUNIFY_H
