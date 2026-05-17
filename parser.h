/*
 * Ad Soyad : [Mehmet Erdem Dokuz, Necdet Arda Atakan]
 * Numara   : [443555, 443564]
 * Dosya    : parser.h
 * Aciklama : Komut okuma ve ayristirma - baslik dosyasi
 */

#ifndef PARSER_H
#define PARSER_H

#include <stdio.h>

/* Her komut ve sonucu bu yapida tutulur */
typedef struct {
    char      command[20];    /* GCD, POW, PRIME, INV, PHI, CHECK */
    long long args[3];        /* komut parametreleri (en fazla 3) */
    int       arg_count;      /* kac parametre var */
    char      result[64];     /* hesaplanan sonuc yazisi */
    int       is_error;       /* hata varsa 1 */
    char      raw[256];       /* orijinal komut satiri (hata ciktisi icin) */
} CommandRecord;

/* Dosyadan tum komutlari okuyup dinamik dizi dondurur */
CommandRecord *parse_file(FILE *fp, int *count);

#endif
// #ifndef #define ve # endif yapıları bu başlık dosyalarının birden fazla ked include edilmesini engellemeyi sağlamaktadır. Bu sayede derleyici aynı fonksiyonları birden fazla kez görmemekte ve hata vermemektedir.