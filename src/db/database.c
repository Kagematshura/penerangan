#include <string.h>

#include "database.h"
#include "lampu.h"

void db_init(Database *db, int kapasitasRuangan)
{
    memset(db, 0, sizeof(*db));
    db->ruangan.capacity = kapasitasRuangan;

    lampu_insert(db, 1, "LED",       120,
                 "Menghasilkan fluks cahaya relatif tinggi dengan konsumsi daya rendah");
    lampu_insert(db, 2, "Fluoresen",  80,
                 "Menggunakan teknologi pelepasan listrik dalam tabung fluoresen");
    lampu_insert(db, 3, "Halogen",    20,
                 "Menghasilkan cahaya melalui pemanasan filamen");
}
