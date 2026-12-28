#include <stdio.h>
#include <string.h>
#include "menu.h"
#include "randevu_islemleri.h"

static void satirTemizle(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static void enterSil(char *metin) {
    size_t uzunluk = strlen(metin);
    if (uzunluk > 0 && metin[uzunluk - 1] == '\n') {
        metin[uzunluk - 1] = '\0';
    }
}

void anaMenuGoster(void) {
    printf("\n====================================\n");
    printf("      HASTANE RANDEVU SISTEMI       \n");
    printf("====================================\n");
    printf("1) Doktor Listele\n");
    printf("2) Doktor Sec\n");
    printf("3) Hasta Ekle\n");
    printf("4) Hastalari Listele\n");
    printf("5) Randevu Olustur\n");
    printf("6) Aktif Randevulari Listele\n");
    printf("7) Randevu Iptal Et\n");
    printf("0) Sistemden Cikis\n");
    printf("Seciminiz: ");
}

int secimAl(void) {
    int secim;
    if (scanf("%d", &secim) != 1) {
        satirTemizle();
        return -1;
    }
    satirTemizle();
    return secim;
}

void poliklinikleriListele(const char poliklinikler[][30], int sayi) {
    printf("\n--- MEVCUT POLIKLINIKLER ---\n");
    for (int i = 0; i < sayi; i++) {
        printf("%d) %s\n", i + 1, poliklinikler[i]);
    }
}

void poliklinikDoktorListele(const char *poliklinik, const Doktor *doktorlar, int sayi) {
    printf("\n--- %s POLIKLINIGI DOKTORLARI ---\n", poliklinik);
    printf("%-5s | %-22s | %-15s | %-15s\n", "ID", "DOKTOR ADI SOYADI", "CALISMA SAATI", "DURUM");
    printf("-----------------------------------------------------------------\n");
    for (int i = 0; i < sayi; i++) {
        printf("%-5d | %-22s | %-15s | %-15s\n",
               doktorlar[i].id,
               doktorlar[i].adSoyad,
               doktorlar[i].calismaSaatleri,
               doktorlar[i].uygunlukDurumu);
    }
}

void kayitlariListele(int tip) {
    if (tip == TIP_HASTA) {
        Hasta hastalar[MAX_KAYIT];
        int sayi = hastalariGetir(hastalar, MAX_KAYIT);
        if (sayi == 0) {
            printf("\nSistemde kayitli hasta bulunmamaktadir.\n");
            return;
        }
        printf("\n--- KAYITLI HASTA LISTESI ---\n");
        printf("%-5s | %-22s | %-15s | %-13s\n", "ID", "HASTA ADI SOYADI", "TELEFON", "TC");
        printf("--------------------------------------------------------------\n");
        for (int i = 0; i < sayi; i++) {
            printf("%-5d | %-22s | %-15s | %-13s\n",
                   hastalar[i].id, hastalar[i].adSoyad, hastalar[i].telefon, hastalar[i].tcNo);
        }
        printf("Toplam Hasta: %d\n", sayi);
    } else if (tip == TIP_DOKTOR) {
        Doktor doktorlar[MAX_KAYIT];
        int sayi = doktorlariGetir(doktorlar, MAX_KAYIT);
        if (sayi == 0) {
            printf("\nSistemde kayitli doktor bulunmamaktadir.\n");
            return;
        }
        printf("\n--- MEVCUT DOKTOR LISTESI ---\n");
        printf("%-5s | %-22s | %-18s | %-13s | %-12s\n",
               "ID", "DOKTOR ADI SOYADI", "POLIKLINIK", "CALISMA SAATI", "DURUM");
        printf("------------------------------------------------------------------------------\n");
        for (int i = 0; i < sayi; i++) {
            printf("%-5d | %-22s | %-18s | %-13s | %-12s\n",
                   doktorlar[i].id,
                   doktorlar[i].adSoyad,
                   doktorlar[i].poliklinik,
                   doktorlar[i].calismaSaatleri,
                   doktorlar[i].uygunlukDurumu);
        }
        printf("Toplam Kayitli Doktor: %d\n", sayi);
    } else if (tip == TIP_RANDEVU) {
        Randevu randevular[MAX_KAYIT];
        Hasta hastalar[MAX_KAYIT];
        Doktor doktorlar[MAX_KAYIT];

        int rSayi = aktifRandevulariGetir(randevular, MAX_KAYIT);
        if (rSayi == 0) {
            printf("\nAktif randevu bulunmamaktadir.\n");
            return;
        }

        int hSayi = hastalariGetir(hastalar, MAX_KAYIT);
        int dSayi = doktorlariGetir(doktorlar, MAX_KAYIT);

        printf("\n--- AKTIF RANDEVULAR ---\n");
        printf("%-4s | %-18s | %-20s | %-16s | %-10s %-5s\n",
               "ID", "HASTA", "DOKTOR", "POLIKLINIK", "TARIH", "SAAT");
        printf("------------------------------------------------------------------------------------\n");

        for (int i = 0; i < rSayi; i++) {
            char hastaAdi[50] = "Bilinmiyor";
            char doktorAdi[50] = "Bilinmiyor";
            char poliklinikAdi[30] = "Bilinmiyor";

            for (int j = 0; j < hSayi; j++) {
                if (hastalar[j].id == randevular[i].hastaId) {
                    strcpy(hastaAdi, hastalar[j].adSoyad);
                    break;
                }
            }

            for (int j = 0; j < dSayi; j++) {
                if (doktorlar[j].id == randevular[i].doktorId) {
                    strcpy(doktorAdi, doktorlar[j].adSoyad);
                    strcpy(poliklinikAdi, doktorlar[j].poliklinik);
                    break;
                }
            }

            printf("%-4d | %-18s | %-20s | %-16s | %-10s %-5s\n",
                   randevular[i].randevuId,
                   hastaAdi,
                   doktorAdi,
                   poliklinikAdi,
                   randevular[i].tarih,
                   randevular[i].saat);
        }
    }
}

void guvenliCikis(void) {
    printf("\nSistemden cikis yapilmistir.\n");
}

void secimIsle(int secim) {
    if (secim == 1) {
        kayitlariListele(TIP_DOKTOR);
    } else if (secim == 2) {
        kayitlariListele(TIP_DOKTOR);
        printf("Secmek istediginiz Doktor ID: ");
        int doktorId = secimAl();
        if (!idKontrolEt(TIP_DOKTOR, doktorId)) {
            printf("Gecersiz doktor secimi yaptiniz.\n");
        } else if (!doktorUygunMu(doktorId)) {
            printf("Secilen doktor su an UYGUN DEGIL. Randevu alinamaz!\n");
        } else {
            printf("DOKTOR SECILDI!\n");
        }
    } else if (secim == 3) {
        char adSoyad[50], tcNo[15], telefon[20];
        printf("\n--- HASTA EKLEME FORMU ---\n");
        printf("Adi Soyadi: ");
        fgets(adSoyad, sizeof(adSoyad), stdin);
        enterSil(adSoyad);

        printf("TC (11 hane): ");
        fgets(tcNo, sizeof(tcNo), stdin);
        enterSil(tcNo);

        printf("Telefon: ");
        fgets(telefon, sizeof(telefon), stdin);
        enterSil(telefon);

        int sonuc = hastaKaydet(adSoyad, tcNo, telefon);
        if (sonuc > 0) {
            printf("Hasta basariyla kaydedildi. Hasta ID: %d\n", sonuc);
        } else if (sonuc == -1) {
            printf("Hata: Eksik veya gecersiz bilgi girdiniz!\n");
        } else {
            printf("Hata: Dosyaya kayit yazilamadi.\n");
        }
    } else if (secim == 4) {
        kayitlariListele(TIP_HASTA);
    } else if (secim == 5) {
        char poliklinikler[20][30];
        Doktor bolumDoktorlari[MAX_KAYIT];
        int hastaId, pSecim, doktorId;
        char tarih[12], saat[10];

        // Asama 1: Hasta secimi
        kayitlariListele(TIP_HASTA);
        printf("Randevu alinacak Hastanin ID'si: ");
        hastaId = secimAl();
        if (!idKontrolEt(TIP_HASTA, hastaId)) {
            printf("Gecersiz hasta ID!\n");
            return;
        }

        // Poliklinik secimi
        int pSayi = poliklinikleriGetir(poliklinikler, 20);
        if (pSayi == 0) {
            printf("Sistemde poliklinik bulunamadi.\n");
            return;
        }
        poliklinikleriListele(poliklinikler, pSayi);
        printf("Poliklinik seciniz (Numara): ");
        pSecim = secimAl();
        if (pSecim < 1 || pSecim > pSayi) {
            printf("Gecersiz poliklinik secimi!\n");
            return;
        }

        // Asama 2: Doktor secimi
        int dSayi = poliklinigeGoreDoktorGetir(poliklinikler[pSecim - 1], bolumDoktorlari, MAX_KAYIT);
        if (dSayi == 0) {
            printf("Bu poliklinikte doktor yoktur.\n");
            return;
        }
        poliklinikDoktorListele(poliklinikler[pSecim - 1], bolumDoktorlari, dSayi);
        printf("Secilen Doktor ID: ");
        doktorId = secimAl();
        if (!idKontrolEt(TIP_DOKTOR, doktorId)) {
            printf("Gecersiz doktor ID!\n");
            return;
        }
        if (!doktorUygunMu(doktorId)) {
            printf("Bu doktor su an UYGUN DEGIL, randevu alinamaz.\n");
            return;
        }

        // Asama 3: Tarih ve Saat
        printf("Tarih (GG.AA.YYYY): ");
        fgets(tarih, sizeof(tarih), stdin);
        enterSil(tarih);

        printf("Saat (SS:DD): ");
        fgets(saat, sizeof(saat), stdin);
        enterSil(saat);

        int sonuc = randevuOlustur(hastaId, doktorId, tarih, saat);
        if (sonuc > 0) {
            printf("Randevu basariyla olusturuldu! Randevu ID: %d\n", sonuc);
        } else if (sonuc == -4) {
            printf("Hata: Secilen saat doktorun calisma saatleri disindadir!\n");
        } else if (sonuc == -5) {
            printf("Hata: Bu tarih ve saatte doktorun baska bir randevusu bulunmaktadir!\n");
        } else {
            printf("Randevu olusturulamadi.\n");
        }
    } else if (secim == 6) {
        kayitlariListele(TIP_RANDEVU);
    } else if (secim == 7) {
        Randevu aktifler[MAX_KAYIT];
        if (aktifRandevulariGetir(aktifler, MAX_KAYIT) == 0) {
            printf("\nAKTIF RANDEVU BULUNAMADI!\n");
            return;
        }

        kayitlariListele(TIP_RANDEVU);
        printf("Iptal edilecek Randevu ID: ");
        int randevuId = secimAl();

        char onay;
        printf("Iptali onayliyor musunuz? (E/H): ");
        scanf(" %c", &onay);
        satirTemizle();

        if (onay != 'E' && onay != 'e') {
            printf("Iptal islemi vazgecildi.\n");
            return;
        }

        int sonuc = randevuIptalEt(randevuId);
        if (sonuc == 1) {
            printf("RANDEVU IPTAL EDILDI!\n");
        } else if (sonuc == -1) {
            printf("Girilen ID'ye ait randevu bulunamadi.\n");
        } else if (sonuc == -2) {
            printf("Bu randevu daha once iptal edilmistir.\n");
        } else {
            printf("Iptal islemi sirasinda hata olustu.\n");
        }
    } else if (secim == 0) {
        guvenliCikis();
    } else {
        printf("Gecersiz secim! Lutfen tekrar deneyin.\n");
    }
}

void programiBaslat(void) {
    int secim;
    do {
        anaMenuGoster();
        secim = secimAl();
        secimIsle(secim);
    } while (secim != 0);
}