#include <string.h>

#include "lampu.h"

DbResult lampu_insert(Database *db, int kode, const char *jenis,
                      int efikasi, const char *karakt)
{
    int i;
    LampuTable *t = &db->lampu;

    if (jenis[0] == '\0' || karakt[0] == '\0')       return DB_ERR_NULL;
    if (strlen(jenis) > LEN_JENIS || strlen(karakt) > LEN_KARAKT)
        return DB_ERR_LENGTH;
    if (efikasi <= 0)                                return DB_ERR_VALUE;
    if (t->count >= MAX_LAMPU)                       return DB_ERR_FULL;
    for (i = 0; i < t->count; i++)
        if (t->rows[i].kode == kode)                 return DB_ERR_DUPLICATE;

    t->rows[t->count].kode          = kode;
    strcpy(t->rows[t->count].jenisLampu, jenis);
    t->rows[t->count].efikasiCahaya = efikasi;
    strcpy(t->rows[t->count].karakteristik, karakt);
    t->count++;
    return DB_OK;
}

const LampuRow *lampu_find_by_kode(const Database *db, int kode)
{
    int i;
    for (i = 0; i < db->lampu.count; i++)
        if (db->lampu.rows[i].kode == kode) return &db->lampu.rows[i];
    return NULL;
}

const LampuRow *lampu_find_by_jenis(const Database *db, const char *jenis)
{
    int i;
    for (i = 0; i < db->lampu.count; i++)
        if (strcmp(db->lampu.rows[i].jenisLampu, jenis) == 0)
            return &db->lampu.rows[i];
    return NULL;
}
