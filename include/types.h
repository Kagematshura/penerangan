#ifndef TYPES_H
#define TYPES_H

#include "config.h"

typedef struct {
    int  kode;
    char jenisLampu[LEN_JENIS + 1];
    int  efikasiCahaya;
    char karakteristik[LEN_KARAKT + 1];
} LampuRow;

typedef struct {
    int  kode;
    char namaArea[LEN_NAMA + 1];
    char jenisLampu[LEN_JENIS + 1];
    int  dayaLampu;
    int  jumlahLampu;
    int  luasArea;
    int  targetLux;
    char status[LEN_STATUS + 1];
    int  persentase;
} RuanganRow;

typedef struct { LampuRow    rows[MAX_LAMPU];   int count; } LampuTable;
typedef struct { RuanganRow  rows[MAX_RUANGAN]; int count; int capacity; } RuanganTable;

typedef struct {
    LampuTable   lampu;
    RuanganTable ruangan;
} Database;

typedef enum {
    DB_OK = 0,
    DB_ERR_NULL,
    DB_ERR_LENGTH,
    DB_ERR_DUPLICATE,
    DB_ERR_FK,
    DB_ERR_VALUE,
    DB_ERR_FULL
} DbResult;

#endif
