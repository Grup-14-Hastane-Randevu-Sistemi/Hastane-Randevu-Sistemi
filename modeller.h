#ifndef MODELLER_H
#define MODELLER_H

#define TIP_HASTA 1
#define TIP_DOKTOR 2
#define TIP_RANDEVU 3

#define MAX_KAYIT 200

typedef struct {
    int id;
    char adSoyad[50];
    char tcNo[15];
    char telefon[20];
} Hasta;

typedef struct {
    int id;
    char adSoyad[50];
    char poliklinik[30];
    char calismaSaatleri[20];
    char uygunlukDurumu[25];
} Doktor;

typedef struct {
    int randevuId;
    int hastaId;
    int doktorId;
    char tarih[12];
    char saat[10];
    char durum[15];
} Randevu;

#endif