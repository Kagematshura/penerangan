#include <stdio.h>

#include "input.h"
#include "lampu.h"
#include "menu.h"
#include "rekap.h"
#include "ruangan.h"

void tampilkanJenisLampu(const Database *db)
{
    int i;
    printf("Jenis Lampu\n");
    printf("%-5s %-12s %-16s %s\n", "Kode", "Jenis Lampu", "Efikasi Cahaya", "Karakteristik");
    for (i = 0; i < db->lampu.count; i++) {
        const LampuRow *l = &db->lampu.rows[i];
        char efi[24];
        sprintf(efi, "%d lumen/W", l->efikasiCahaya);
        printf("%-5d %-12s %-16s %s\n", l->kode, l->jenisLampu, efi, l->karakteristik);
    }
}

static void pesanErrorInput(void)
{
    printf("\nData sistem penerangan tidak valid!\n");
    printf("Periksa Kembali kode area, nama area, jenis lampu, daya lampu, luas area, dan target lux\n");
    printf("Ulangi pengisian data.\n");
}

void menuInput(Database *db)
{
    char nama[LEN_INPUT];
    int  kodeLampu, daya, jumlah, luas, target, kode, ok;
    const LampuRow *lamp;
    DbResult res;

    if (db->ruangan.count >= db->ruangan.capacity) {
        printf("Kapasitas penuh! Jumlah area (%d) sudah tercapai.\n",
               db->ruangan.capacity);
        return;
    }

    kode = ruangan_next_kode(db);

    do {
        ok = 1;
        printf("\nMasukkan data area pencahayaan berikut:\n");
        printf("Kode Area                 : L%02d (otomatis)\n", kode % 100);
        bacaBaris("Nama Area                 : ", nama, sizeof(nama));

        if (!bacaInt("Jenis Lampu (1, 2 atau 3) : ", &kodeLampu)) kodeLampu = 0;
        if (!bacaInt("Daya Lampu (W)            : ", &daya))      daya   = 0;
        if (!bacaInt("Jumlah Lampu              : ", &jumlah))    jumlah = 0;
        if (!bacaInt("Luas Area (m2)            : ", &luas))      luas   = 0;
        if (!bacaInt("Target Lux                : ", &target))    target = 0;


        lamp = lampu_find_by_kode(db, kodeLampu);
        if (lamp == NULL) { ok = 0; }
        else {
            res = ruangan_insert(db, kode, nama, lamp->jenisLampu,
                                 daya, jumlah, luas, target);
            if (res != DB_OK) ok = 0;
        }
        if (!ok) pesanErrorInput();
    } while (!ok);

    printf("\nData area L%02d berhasil dicatat (Status: %s).\n", kode % 100,
           ruangan_find_by_kode(db, kode)->status);
}

void menuCetak(const Database *db)
{
    const char *dbl = "==========================================================================================================================================";
    const char *sgl = "------------------------------------------------------------------------------------------------------------------------------------------";
    int i;
    const RuanganRow *low;

    if (db->ruangan.count == 0) {
        printf("\nBelum ada data area penerangan. Silakan input data terlebih dahulu.\n");
        return;
    }

    printf("\n%s\n%*s\n%s\n", dbl, 80, "MONITORING SISTEM PENERANGAN INDUSTRI", dbl);
    printf("%-6s %-26s %-11s %-10s %-8s %-10s %-8s %-10s %-9s %-10s %s\n",
           "Kode", "Nama Area", "Jenis", "Daya Lampu", "Jumlah", "Luas (m2)",
           "Target", "Lux Aktual", "Daya (W)", "Persen", "Status");
    printf("%s\n", sgl);

    for (i = 0; i < db->ruangan.count; i++) {
        const RuanganRow *r = &db->ruangan.rows[i];
        char kode[12], persen[12];
        sprintf(kode, "L%02d", r->kode % 100);
        sprintf(persen, "%d%%", r->persentase);
        printf("%-6s %-26.26s %-11s %-10d %-8d %-10d %-8d %-10.2f %-9d %-10s %s\n",
               kode, r->namaArea, r->jenisLampu, r->dayaLampu, r->jumlahLampu,
               r->luasArea, r->targetLux, ruangan_lux_aktual(db, r),
               ruangan_total_daya(r), persen, r->status);
    }
    printf("%s\n", sgl);

    printf("Total Daya Terpasang : %d Watt\n", db_sum_daya(db));
    printf("Total Kekurangan Lux : %.2f lux\n", db_sum_kekurangan(db));
    printf("Jumlah Area:\n");
    printf("  MEMENUHI : %d\n", db_count_status(db, "MEMENUHI"));
    printf("  WARNING  : %d\n", db_count_status(db, "WARNING"));
    printf("  KURANG   : %d\n", db_count_status(db, "KURANG"));

    low = db_min_lux(db);
    printf("Area dengan Pencahayaan Terendah:\n");
    printf("  Kode Area      : L%02d\n",      low->kode % 100);
    printf("  Nama Area      : %s\n",         low->namaArea);
    printf("  Jenis Lampu    : %s\n",         low->jenisLampu);
    printf("  Target Lux     : %d lux\n",     low->targetLux);
    printf("  Lux Aktual     : %.2f lux\n",   ruangan_lux_aktual(db, low));
    printf("  Kekurangan Lux : %.2f lux\n",   ruangan_kekurangan_lux(db, low));
    printf("%s\n", dbl);
}
