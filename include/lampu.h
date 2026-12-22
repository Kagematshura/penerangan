#ifndef LAMPU_H
#define LAMPU_H

#include "types.h"

DbResult lampu_insert(Database *db, int kode, const char *jenis,
                      int efikasi, const char *karakt);
const LampuRow *lampu_find_by_kode(const Database *db, int kode);
const LampuRow *lampu_find_by_jenis(const Database *db, const char *jenis);

#endif
