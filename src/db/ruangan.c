#include <string.h>

#include "lampu.h"
#include "ruangan.h"

int ruangan_next_kode(const Database *db)
{
    int i, max = 0;
    for (i = 0; i < db->ruangan.count; i++)
        if (db->ruangan.rows[i].kode > max) max = db->ruangan.rows[i].kode;
    return max + 1;
}

const RuanganRow *ruangan_find_by_kode(const Database *db, int kode)
{
    int i;
    for (i = 0; i < db->ruangan.count; i++)
        if (db->ruangan.rows[i].kode == kode) return &db->ruangan.rows[i];
    return NULL;
}

DbResult ruangan_insert(Database *db, int kode, const char *nama,
                        const char *jenis, int daya, int jumlah,
                        int luas, int target)
{
    int i;
    long long fluks, pembilang, penyebut;
    const LampuRow *lamp;
    RuanganRow *r;
    RuanganTable *t = &db->ruangan;

    if (nama[0] == '\0' || jenis[0] == '\0')         return DB_ERR_NULL;
    if (strlen(nama) > LEN_NAMA || strlen(jenis) > LEN_JENIS)
                                                     return DB_ERR_LENGTH;
    if (daya <= 0 || jumlah <= 0 || luas <= 0 || target <= 0)
                                                     return DB_ERR_VALUE;
    if (t->count >= t->capacity)                     return DB_ERR_FULL;
    for (i = 0; i < t->count; i++)
        if (t->rows[i].kode == kode)                 return DB_ERR_DUPLICATE;
    lamp = lampu_find_by_jenis(db, jenis);
    if (lamp == NULL)                                return DB_ERR_FK;

    fluks     = (long long)daya * jumlah * lamp->efikasiCahaya;
    pembilang = fluks * 100;
    penyebut  = (long long)luas * target;

    r = &t->rows[t->count];
    r->kode        = kode;
    strcpy(r->namaArea, nama);
    strcpy(r->jenisLampu, jenis);
    r->dayaLampu   = daya;
    r->jumlahLampu = jumlah;
    r->luasArea    = luas;
    r->targetLux   = target;
    r->persentase  = (int)(pembilang / penyebut);

    if (pembilang < 80 * penyebut)       strcpy(r->status, "KURANG");
    else if (pembilang < 100 * penyebut) strcpy(r->status, "WARNING");
    else                                 strcpy(r->status, "MEMENUHI");

    t->count++;
    return DB_OK;
}

int ruangan_total_daya(const RuanganRow *r)
{
    return r->dayaLampu * r->jumlahLampu;
}

double ruangan_lux_aktual(const Database *db, const RuanganRow *r)
{
    const LampuRow *l = lampu_find_by_jenis(db, r->jenisLampu);
    double fluks = (double)ruangan_total_daya(r) * l->efikasiCahaya;
    return fluks / r->luasArea;
}

double ruangan_kekurangan_lux(const Database *db, const RuanganRow *r)
{
    if (strcmp(r->status, "KURANG") != 0) return 0.0;
    return r->targetLux - ruangan_lux_aktual(db, r);
}
