#include <stdio.h>

#include "database.h"
#include "input.h"
#include "menu.h"

int main(void)
{
    Database db;
    int pilihan;

    db_init(&db, MAX_RUANGAN);

    printf("\nSISTEM MONITORING PENERANGAN INDUSTRI\n\n");
    tampilkanJenisLampu(&db);

    for (;;) {
        printf("\nMenu\n1. Input Data\n2. Cetak Data\n3. Keluar Program\n");
        if (!bacaInt("Pilihan: ", &pilihan) || pilihan < 1 || pilihan > 3) {
            printf("nilai opsi menu tidak valid, masukan nilai 1, 2 atau 3.\n");
            continue;
        }
        if      (pilihan == 1) menuInput(&db);
        else if (pilihan == 2) menuCetak(&db);
        else { printf("Program selesai.\n"); break; }
    }
    return 0;
}
