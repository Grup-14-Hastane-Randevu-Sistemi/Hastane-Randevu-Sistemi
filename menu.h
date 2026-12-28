#ifndef MENU_H
#define MENU_H

#include "modeller.h"

void programiBaslat(void);
void anaMenuGoster(void);
int secimAl(void);
void secimIsle(int secim);
void poliklinikleriListele(const char poliklinikler[][30], int sayi);
void kayitlariListele(int tip);
void poliklinikDoktorListele(const char *poliklinik, const Doktor *doktorlar, int sayi);
void guvenliCikis(void);

#endif