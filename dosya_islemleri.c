#include <stdio.h>
#include <string.h>
#include "dosya_islemleri.h"

int dosyayaEkle(int tip, const void *kayit) {
    FILE *fp = NULL;

    if (tip == TIP_HASTA) {
        const Hasta *h = (const Hasta *)kayit;
        fp = fopen(HASTALAR_DOSYA, "a");
        if (fp == NULL) return 0;
        fprintf(fp, "%d;%s;%s;%s\n", h->id, h->adSoyad, h->tcNo, h->telefon);
    } else if (tip == TIP_RANDEVU) {
        const Randevu *r = (const Randevu *)kayit;
        fp = fopen(RANDEVULAR_DOSYA, "a");
        if (fp == NULL) return 0;
        fprintf(fp, "%d;%d;%d;%s;%s;%s\n",
                r->randevuId, r->hastaId, r->doktorId, r->tarih, r->saat, r->durum);
    } else {
        return 0;
    }

    fclose(fp);
    return 1;
}

int dosyadanOku(int tip, void *dizi, int maxSayi) {
    FILE *fp = NULL;
    char satir[256];
    int sayac = 0;

    if (tip == TIP_HASTA) {
        Hasta *hastalar = (Hasta *)dizi;
        fp = fopen(HASTALAR_DOSYA, "r");
        if (fp == NULL) return 0;

        while (fgets(satir, sizeof(satir), fp) && sayac < maxSayi) {
            if (sscanf(satir, "%d;%49[^;];%14[^;];%19[^\r\n]",
                       &hastalar[sayac].id,
                       hastalar[sayac].adSoyad,
                       hastalar[sayac].tcNo,
                       hastalar[sayac].telefon) == 4) {
                sayac++;
            }
        }
    } else if (tip == TIP_DOKTOR) {
        Doktor *doktorlar = (Doktor *)dizi;
        fp = fopen(DOKTORLAR_DOSYA, "r");
        if (fp == NULL) return 0;

        while (fgets(satir, sizeof(satir), fp) && sayac < maxSayi) {
            if (sscanf(satir, "%d;%49[^;];%29[^;];%19[^;];%24[^\r\n]",
                       &doktorlar[sayac].id,
                       doktorlar[sayac].adSoyad,
                       doktorlar[sayac].poliklinik,
                       doktorlar[sayac].calismaSaatleri,
                       doktorlar[sayac].uygunlukDurumu) == 5) {
                sayac++;
            }
        }
    } else if (tip == TIP_RANDEVU) {
        Randevu *randevular = (Randevu *)dizi;
        fp = fopen(RANDEVULAR_DOSYA, "r");
        if (fp == NULL) return 0;

        while (fgets(satir, sizeof(satir), fp) && sayac < maxSayi) {
            if (sscanf(satir, "%d;%d;%d;%11[^;];%9[^;];%14[^\r\n]",
                       &randevular[sayac].randevuId,
                       &randevular[sayac].hastaId,
                       &randevular[sayac].doktorId,
                       randevular[sayac].tarih,
                       randevular[sayac].saat,
                       randevular[sayac].durum) == 6) {
                sayac++;
            }
        }
    }

    if (fp != NULL) {
        fclose(fp);
    }
    return sayac;
}

int dosyaGuncelle(const Randevu *randevular, int sayi) {
    FILE *fp = fopen(RANDEVULAR_DOSYA, "w");
    if (fp == NULL) return 0;

    for (int i = 0; i < sayi; i++) {
        fprintf(fp, "%d;%d;%d;%s;%s;%s\n",
                randevular[i].randevuId,
                randevular[i].hastaId,
                randevular[i].doktorId,
                randevular[i].tarih,
                randevular[i].saat,
                randevular[i].durum);
    }

    fclose(fp);
    return 1;
}

int otomatikIdUret(const char *dosyaAdi) {
    FILE *fp = fopen(dosyaAdi, "r");
    char satir[256];
    int maxId = 0;
    int id;

    if (fp == NULL) {
        return 1;
    }

    while (fgets(satir, sizeof(satir), fp)) {
        if (sscanf(satir, "%d;", &id) == 1) {
            if (id > maxId) {
                maxId = id;
            }
        }
    }

    fclose(fp);
    return maxId + 1;
}