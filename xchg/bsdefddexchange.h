/***********************************************************************/
// Обозначение файла:           HSdefDDexchange.h
// Назначение:				база для обмена данными по TCP&UDP сокетам
// Входные данные:					нет
// Выходные данные:					структуры базы
// Разработчик:              Власов Илья Александрович, 161, НИС-323
// Дата последней корректировки: см. дату изменения файла
// Перечень сокращений и обозначений:   HS	- HydroSearch
/***********************************************************************/
#ifndef BSDEFDDEXCHANGE_H
#define BSDEFDDEXCHANGE_H

struct	BSHeader
{
  unsigned short	nHeader;
  unsigned short	nPkgnum;
};

struct	BSHeaderMD: public BSHeader
{
  unsigned short	nPkgcnt;
  unsigned short	nPkgSizeBytes;
};

typedef BSHeader BSHeaderD;

#endif // BSDEFDDEXCHANGE_H
