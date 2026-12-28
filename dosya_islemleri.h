#ifndef DOSYA_ISLEMLERI_H
#define DOSYA_ISLEMLERI_H

#include "modeller.h"

#define HASTALAR_DOSYA "hastalar.txt"
#define DOKTORLAR_DOSYA "doktorlar.txt"
#define RANDEVULAR_DOSYA "randevular.txt"

int dosyayaEkle(int tip, const void *kayit);
int dosyadanOku(int tip, void *dizi, int maxSayi);
int dosyaGuncelle(const Randevu *randevular, int sayi);
int otomatikIdUret(const char *dosyaAdi);

#endif