#ifndef RANDEVU_ISLEMLERI_H
#define RANDEVU_ISLEMLERI_H

#include "modeller.h"

int hastaBilgisiDogrula(const char *adSoyad, const char *tcNo, const char *telefon);
int hastaKaydet(const char *adSoyad, const char *tcNo, const char *telefon);
int randevuOlustur(int hastaId, int doktorId, const char *tarih, const char *saat);
int randevuIptalEt(int randevuId);
int doktorUygunMu(int doktorId);
int calismaSaatiKontrolEt(int doktorId, const char *saat);
int cakismaKontrolEt(int doktorId, const char *tarih, const char *saat);
int idKontrolEt(int tip, int id);
int hastalariGetir(Hasta *hastalar, int maxSayi);
int doktorlariGetir(Doktor *doktorlar, int maxSayi);
int poliklinikleriGetir(char poliklinikler[][30], int maxSayi);
int poliklinigeGoreDoktorGetir(const char *poliklinik, Doktor *doktorlar, int maxSayi);
int aktifRandevulariGetir(Randevu *randevular, int maxSayi);

#endif