#include <stdio.h>
#include <string.h>
#include "randevu_islemleri.h"
#include "dosya_islemleri.h"

int hastaBilgisiDogrula(const char *adSoyad, const char *tcNo, const char *telefon) {
    if (adSoyad == NULL || strlen(adSoyad) == 0) return 0;
    if (tcNo == NULL || strlen(tcNo) != 11) return 0;
    if (telefon == NULL || strlen(telefon) < 10) return 0;
    return 1;
}

int hastaKaydet(const char *adSoyad, const char *tcNo, const char *telefon) {
    if (!hastaBilgisiDogrula(adSoyad, tcNo, telefon)) {
        return -1;
    }

    Hasta h;
    h.id = otomatikIdUret(HASTALAR_DOSYA);
    strcpy(h.adSoyad, adSoyad);
    strcpy(h.tcNo, tcNo);
    strcpy(h.telefon, telefon);

    if (dosyayaEkle(TIP_HASTA, &h)) {
        return h.id;
    }
    return 0;
}

int hastalariGetir(Hasta *hastalar, int maxSayi) {
    return dosyadanOku(TIP_HASTA, hastalar, maxSayi);
}

int doktorlariGetir(Doktor *doktorlar, int maxSayi) {
    return dosyadanOku(TIP_DOKTOR, doktorlar, maxSayi);
}

int idKontrolEt(int tip, int id) {
    if (tip == TIP_HASTA) {
        Hasta hastalar[MAX_KAYIT];
        int sayi = hastalariGetir(hastalar, MAX_KAYIT);
        for (int i = 0; i < sayi; i++) {
            if (hastalar[i].id == id) return 1;
        }
    } else if (tip == TIP_DOKTOR) {
        Doktor doktorlar[MAX_KAYIT];
        int sayi = doktorlariGetir(doktorlar, MAX_KAYIT);
        for (int i = 0; i < sayi; i++) {
            if (doktorlar[i].id == id) return 1;
        }
    } else if (tip == TIP_RANDEVU) {
        Randevu randevular[MAX_KAYIT];
        int sayi = dosyadanOku(TIP_RANDEVU, randevular, MAX_KAYIT);
        for (int i = 0; i < sayi; i++) {
            if (randevular[i].randevuId == id) return 1;
        }
    }
    return 0;
}

int doktorUygunMu(int doktorId) {
    Doktor doktorlar[MAX_KAYIT];
    int sayi = doktorlariGetir(doktorlar, MAX_KAYIT);

    for (int i = 0; i < sayi; i++) {
        if (doktorlar[i].id == doktorId) {
            if (strcmp(doktorlar[i].uygunlukDurumu, "UYGUN") == 0) {
                return 1;
            }
            return 0;
        }
    }
    return 0;
}

int calismaSaatiKontrolEt(int doktorId, const char *saat) {
    Doktor doktorlar[MAX_KAYIT];
    int sayi = doktorlariGetir(doktorlar, MAX_KAYIT);
    int bSaat, bDk, sSaat, sDk, gSaat, gDk;

    if (sscanf(saat, "%d:%d", &gSaat, &gDk) != 2) {
        return 0;
    }

    for (int i = 0; i < sayi; i++) {
        if (doktorlar[i].id == doktorId) {
            if (sscanf(doktorlar[i].calismaSaatleri, "%d:%d-%d:%d", &bSaat, &bDk, &sSaat, &sDk) == 4) {
                int baslangic = bSaat * 60 + bDk;
                int bitis = sSaat * 60 + sDk;
                int girilen = gSaat * 60 + gDk;

                if (girilen >= baslangic && girilen <= bitis) {
                    return 1;
                }
            }
            return 0;
        }
    }
    return 0;
}

int cakismaKontrolEt(int doktorId, const char *tarih, const char *saat) {
    Randevu randevular[MAX_KAYIT];
    int sayi = dosyadanOku(TIP_RANDEVU, randevular, MAX_KAYIT);

    for (int i = 0; i < sayi; i++) {
        if (randevular[i].doktorId == doktorId &&
            strcmp(randevular[i].tarih, tarih) == 0 &&
            strcmp(randevular[i].saat, saat) == 0 &&
            strcmp(randevular[i].durum, "AKTIF") == 0) {
            return 1; // cakisma var
        }
    }
    return 0;
}

int randevuOlustur(int hastaId, int doktorId, const char *tarih, const char *saat) {
    if (!idKontrolEt(TIP_HASTA, hastaId)) return -1;
    if (!idKontrolEt(TIP_DOKTOR, doktorId)) return -2;
    if (!doktorUygunMu(doktorId)) return -3;
    if (!calismaSaatiKontrolEt(doktorId, saat)) return -4;
    if (cakismaKontrolEt(doktorId, tarih, saat)) return -5;

    Randevu r;
    r.randevuId = otomatikIdUret(RANDEVULAR_DOSYA);
    r.hastaId = hastaId;
    r.doktorId = doktorId;
    strcpy(r.tarih, tarih);
    strcpy(r.saat, saat);
    strcpy(r.durum, "AKTIF");

    if (dosyayaEkle(TIP_RANDEVU, &r)) {
        return r.randevuId;
    }
    return 0;
}

int randevuIptalEt(int randevuId) {
    Randevu randevular[MAX_KAYIT];
    int sayi = dosyadanOku(TIP_RANDEVU, randevular, MAX_KAYIT);
    int bulundu = 0;

    for (int i = 0; i < sayi; i++) {
        if (randevular[i].randevuId == randevuId) {
            bulundu = 1;
            if (strcmp(randevular[i].durum, "IPTAL") == 0) {
                return -2; // zaten iptal
            }
            strcpy(randevular[i].durum, "IPTAL");
            break;
        }
    }

    if (!bulundu) return -1; // bulunamadi
    if (dosyaGuncelle(randevular, sayi)) return 1;
    return 0;
}

int poliklinikleriGetir(char poliklinikler[][30], int maxSayi) {
    Doktor doktorlar[MAX_KAYIT];
    int sayi = doktorlariGetir(doktorlar, MAX_KAYIT);
    int pSayi = 0;

    for (int i = 0; i < sayi; i++) {
        int varMi = 0;
        for (int j = 0; j < pSayi; j++) {
            if (strcmp(poliklinikler[j], doktorlar[i].poliklinik) == 0) {
                varMi = 1;
                break;
            }
        }
        if (!varMi && pSayi < maxSayi) {
            strcpy(poliklinikler[pSayi], doktorlar[i].poliklinik);
            pSayi++;
        }
    }
    return pSayi;
}

int poliklinigeGoreDoktorGetir(const char *poliklinik, Doktor *doktorlar, int maxSayi) {
    Doktor tumDoktorlar[MAX_KAYIT];
    int toplam = doktorlariGetir(tumDoktorlar, MAX_KAYIT);
    int sayac = 0;

    for (int i = 0; i < toplam && sayac < maxSayi; i++) {
        if (strcmp(tumDoktorlar[i].poliklinik, poliklinik) == 0) {
            doktorlar[sayac] = tumDoktorlar[i];
            sayac++;
        }
    }
    return sayac;
}

int aktifRandevulariGetir(Randevu *randevular, int maxSayi) {
    Randevu tumRandevular[MAX_KAYIT];
    int toplam = dosyadanOku(TIP_RANDEVU, tumRandevular, MAX_KAYIT);
    int sayac = 0;

    for (int i = 0; i < toplam && sayac < maxSayi; i++) {
        if (strcmp(tumRandevular[i].durum, "AKTIF") == 0) {
            randevular[sayac] = tumRandevular[i];
            sayac++;
        }
    }
    return sayac;
}
