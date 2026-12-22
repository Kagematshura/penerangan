#include <string.h>

#include "rekap.h"
#include "ruangan.h"

int db_sum_daya(const Database *db)
{
    int i, total = 0;
    for (i = 0; i < db->ruangan.count; i++)
        total += ruangan_total_daya(&db->ruangan.rows[i]);
    return total;
}

double db_sum_kekurangan(const Database *db)
{
    int i;
    double total = 0.0;
    for (i = 0; i < db->ruangan.count; i++)
        total += ruangan_kekurangan_lux(db, &db->ruangan.rows[i]);
    return total;
}

int db_count_status(const Database *db, const char *status)
{
    int i, c = 0;
    for (i = 0; i < db->ruangan.count; i++)
        if (strcmp(db->ruangan.rows[i].status, status) == 0) c++;
    return c;
}

const RuanganRow *db_min_lux(const Database *db)
{
    int i;
    const RuanganRow *best = NULL;
    for (i = 0; i < db->ruangan.count; i++) {
        const RuanganRow *r = &db->ruangan.rows[i];
        if (best == NULL ||
            ruangan_lux_aktual(db, r) < ruangan_lux_aktual(db, best))
            best = r;
    }
    return best;
}
