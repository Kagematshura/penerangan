#ifndef RUANGAN_H
#define RUANGAN_H

#include "types.h"

int ruangan_next_kode(const Database *db);
const RuanganRow *ruangan_find_by_kode(const Database *db, int kode);
DbResult ruangan_insert(Database *db, int kode, const char *nama,
                        const char *jenis, int daya, int jumlah,
                        int luas, int target);
int ruangan_total_daya(const RuanganRow *r);
double ruangan_lux_aktual(const Database *db, const RuanganRow *r);
double ruangan_kekurangan_lux(const Database *db, const RuanganRow *r);

#endif
