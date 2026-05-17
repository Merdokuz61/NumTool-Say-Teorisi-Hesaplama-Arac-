/*
 * Ad Soyad : [Mehmet Erdem Dokuz , Necdet Arda Atakan]
 * Numara   : [443555, 443564]
 * Dosya    : main.c
 * Aciklama : Ana kontrol akisi - arguman kontrolu, dosya yonetimi, cikti yazimi yapan dosya. Ayrica parse_file fonksiyonunu kullanarak komutlari isler ve sonuc kayitlarini CommandRecord yapisinda tutmaktadır.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parser.h"

int main(int argc, char *argv[])
{
    /* Arguman sayisi kontrolu */
    if (argc != 3) {
        fprintf(stderr, "Kullanim: %s <giris_dosyasi> <cikis_dosyasi>\n",
                argv[0]);
        return EXIT_FAILURE;
    }

    /* Giris dosyasini ac */
    FILE *giris = fopen(argv[1], "r");
    if (!giris) {
        fprintf(stderr, "Hata: '%s' dosyasi acilamadi.\n", argv[1]);
        return EXIT_FAILURE;
    }

    /* Cikis dosyasini ac */
    FILE *cikis = fopen(argv[2], "w");
    if (!cikis) {
        fprintf(stderr, "Hata: '%s' dosyasi olusturulamadi.\n", argv[2]);
        fclose(giris);
        return EXIT_FAILURE;
    }

    /* Tum komutlari ayristir ve isleme al */
    int adet = 0;
    CommandRecord *kayitlar = parse_file(giris, &adet);
    fclose(giris);

    /* Sonuclari cikis dosyasina yaz */
    for (int i = 0; i < adet; i++) {
        CommandRecord *r = &kayitlar[i];

        /* Parametre yazimi: komuta gore kac arg var */
        if (r->arg_count == 1) {
            fprintf(cikis, "%s %lld -> %s\n",
                    r->command, r->args[0], r->result);
        } else if (r->arg_count == 2) {
            fprintf(cikis, "%s %lld %lld -> %s\n",
                    r->command, r->args[0], r->args[1], r->result);
        } else if (r->arg_count == 3) {
            fprintf(cikis, "%s %lld %lld %lld -> %s\n",
                    r->command, r->args[0], r->args[1], r->args[2],
                    r->result);
        } else {
            /* Gecersiz/bilinmeyen komut - ham satiri kullan */
            fprintf(cikis, "%s -> %s\n", r->raw, r->result);
        }
    }

    /* Dinamik bellegi serbest birak */
    free(kayitlar);
    fclose(cikis);

    printf("%d komut islendi. Sonuclar '%s' dosyasina yazildi.\n",
           adet, argv[2]);
    return EXIT_SUCCESS;
}
