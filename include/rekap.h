#ifndef REKAP_H
#define REKAP_H

#include "types.h"

int db_sum_daya(const Database *db);
double db_sum_kekurangan(const Database *db);
int db_count_status(const Database *db, const char *status);
const RuanganRow *db_min_lux(const Database *db);

#endif
