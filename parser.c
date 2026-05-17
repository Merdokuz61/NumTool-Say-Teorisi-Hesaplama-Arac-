/*
 * Ad Soyad : [Mehmet Erdem Dokuz, Necdet Arda Atakan]
 * Numara   : [443555, 443564]
 * Dosya    : parser.c
 * Aciklama : Giris dosyasini okuma, bosluk temizleme, komut ayristirma
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "parser.h"
#include "math_utils.h"

#define SATIR_MAX 1024

/* Stringin bas ve sonundaki boslukları siler (yerinde) */
static char *trim(char *s)
{
    while (isspace((unsigned char)*s)) //Bu karakter boşluk mu diye soruyor. Eğer boşluk ise s pointerını bir sonraki karaktere kaydırıyor. Böylece baştaki boşlukları atlamış oluyoruz.
        s++;
    if (*s == '\0')
        return s; // '\0' → stringin sonu demek. Eğer tamamen boş satırsa direkt dön.
    char *son = s + strlen(s) - 1; //Son karakterin adresini bulmak için s'nin sonuna gidip bir karakter geri geliyoruz.
    while (son > s && isspace((unsigned char)*son))
        son--;
    *(son + 1) = '\0'; //Son karakterin bir sonraki karakterine '\0' koyarak stringin sonunu belirliyoruz. Böylece sondaki boşlukları atlamış oluyoruz.
    return s;
}

/* Tek bir "KOMUT ARG1 ARG2 ..." stringini isle, kayda doldur */
static void isle_komut(char *token, CommandRecord *rec)
{
    char komut[20] = {0}; //Komut dizisi, 20 karaktere kadar komutları tutacak şekilde tanımlanmış. Başta sıfırlarla doldurulmuş.
    long long a = 0, b = 0, m = 0;
    int okunan;

    /* Komutu al */
    okunan = sscanf(token, "%19s", komut); //sscanf → string içinden okur. "GCD 48 18" stringinden ilk kelimeyi alır → komut = "GCD". %19s → 19 karaktere kadar oku, böylece buffer overflow olmaz.
    if (okunan < 1) {
        rec->is_error = 1;
        snprintf(rec->result, sizeof(rec->result), "ERROR_INVALID_INPUT");
        return;
    }
    strncpy(rec->command, komut, sizeof(rec->command) - 1); /* komut adini struct'a kopyala. */
    rec->command[sizeof(rec->command) - 1] = '\0';          /* string sonunu garantile. */
    rec->is_error = 0;                                       /* henuz hata yok. */

    if (strcmp(komut, "GCD") == 0) {
        /* GCD A B: iki sayinin en buyuk ortak bolenini bulur. */
        /* %*s ile ilk kelimeyi (GCD) atlayip sadece sayilari okuyoruz. */
        if (sscanf(token, "%*s %lld %lld", &a, &b) != 2 || a < 0 || b < 0) {
            rec->is_error = 1;
            snprintf(rec->result, sizeof(rec->result), "ERROR_INVALID_INPUT");
            return;
        }
        rec->args[0] = a; rec->args[1] = b; rec->arg_count = 2;
        snprintf(rec->result, sizeof(rec->result), "%lld", gcd(a, b)); /* sonucu stringe yaz */

    } else if (strcmp(komut, "POW") == 0) {
        /* POW A B M: A'nin B. kuvvetinin M'ye göre modunu hesaplamaktadır. */
        /* m <= 0 olmamali, sifira bolme hatasını önluyoruxz. */
        if (sscanf(token, "%*s %lld %lld %lld", &a, &b, &m) != 3
            || a < 0 || b < 0 || m <= 0) {
            rec->is_error = 1;
            snprintf(rec->result, sizeof(rec->result), "ERROR_INVALID_INPUT");
            return;
        }
        rec->args[0] = a; rec->args[1] = b; rec->args[2] = m;
        rec->arg_count = 3;
        snprintf(rec->result, sizeof(rec->result), "%lld", power_mod(a, b, m));

    } else if (strcmp(komut, "PRIME") == 0) {
        /* PRIME N: N sayisinin asal olup olmadığını kontrol eder. */
        if (sscanf(token, "%*s %lld", &a) != 1 || a < 0) {
            rec->is_error = 1;
            snprintf(rec->result, sizeof(rec->result), "ERROR_INVALID_INPUT");
            return;
        }
        rec->args[0] = a; rec->arg_count = 1;
        if (a <= 1) {
            /* 1 ve daha küçük sayılar asal kabul edilmez. */
            rec->is_error = 1;
            snprintf(rec->result, sizeof(rec->result), "ERROR_INVALID_INPUT");
        } else {
            /* is_prime 1 dönerse YES, 0 dönerse NO yazıyoruz */
            snprintf(rec->result, sizeof(rec->result),
                     is_prime(a) ? "YES" : "NO");
        }

    } else if (strcmp(komut, "INV") == 0) {
        /* INV A M: A'nin M modundaki moduler tersini bulur */
        /* GCD(A,M) != 1 ise ters yoktur, mod_inverse hata=1 dondurur */
        if (sscanf(token, "%*s %lld %lld", &a, &m) != 2 || a <= 0 || m <= 0) {
            rec->is_error = 1;
            snprintf(rec->result, sizeof(rec->result), "ERROR_INVALID_INPUT");
            return;
        }
        rec->args[0] = a; rec->args[1] = m; rec->arg_count = 2;
        int hata = 0;
        long long inv = mod_inverse(a, m, &hata); /* hatayı pointer ile dışarıya bildirmek için. */
        if (hata) {
            rec->is_error = 1;
            snprintf(rec->result, sizeof(rec->result), "ERROR_NO_INVERSE");
        } else {
            snprintf(rec->result, sizeof(rec->result), "%lld", inv);
        }

    } else if (strcmp(komut, "PHI") == 0) {
        /* PHI N: Euler Totient fonksiyonu, 1'den N'e kadar N ile */
        /* ortak böleni olmayan sayilarin adedini veren kod için. */
        if (sscanf(token, "%*s %lld", &a) != 1 || a <= 0) {
            rec->is_error = 1;
            snprintf(rec->result, sizeof(rec->result), "ERROR_INVALID_INPUT");
            return;
        }
        rec->args[0] = a; rec->arg_count = 1;
        snprintf(rec->result, sizeof(rec->result), "%lld", euler_phi(a));

    } else if (strcmp(komut, "CHECK") == 0) {
        /* CHECK A M: A'nin moduler tersini bulup A ile çarpıyoruz */
        /* sonucu M'ye gore mod aliyoruz, 1 çıkıyorsa CORRECT */
        if (sscanf(token, "%*s %lld %lld", &a, &m) != 2 || a <= 0 || m <= 0) {
            rec->is_error = 1;
            snprintf(rec->result, sizeof(rec->result), "ERROR_INVALID_INPUT");
            return;
        }
        rec->args[0] = a; rec->args[1] = m; rec->arg_count = 2;
        int hata = 0;
        long long inv = mod_inverse(a, m, &hata);
        if (hata) {
            rec->is_error = 1;
            snprintf(rec->result, sizeof(rec->result), "ERROR_NO_INVERSE");
        } else {
            long long kontrol = (a % m) * (inv % m) % m; /* (A * ters) mod M = 1 olmalı */
            snprintf(rec->result, sizeof(rec->result),
                     kontrol == 1 ? "CORRECT" : "INCORRECT");
        }

    } else {
        /* Tanımlı olmayan bir komut girilmişse hata vermesi için. */
        rec->is_error = 1;
        snprintf(rec->result, sizeof(rec->result), "ERROR_INVALID_INPUT");
    }
}

/*
 * Dosyadan tüm komutları okur.
 * - Yorum satırları (#) atlanır.
 * - Boş satırlar atlanır.
 * - Aynı satirda ; ile birden fazla komut olabilir.
 * Dinamik dizi (malloc + realloc) kullanılır.
 * count -> okunan toplam komut sayısını verir.
 */
CommandRecord *parse_file(FILE *fp, int *count)
{
    int kapasite    = 16;  /* baslangicta 16 komutluk yer ayiriyoruz */
    int adet        = 0;   /* su ana kadar okunan komut sayisi */
    CommandRecord *dizi = malloc(kapasite * sizeof(CommandRecord)); /* dinamik dizi */
    if (!dizi) {
        fprintf(stderr, "Bellek hatasi\n");
        exit(EXIT_FAILURE);
    }

    char satir[SATIR_MAX]; /* her satiri buraya okuyoruz, max 1024 karakter */

    while (fgets(satir, sizeof(satir), fp)) { /* dosyadan satir satir oku */
        char *temiz = trim(satir);            /* bas/son boslukları temizle */

        /* Bos satir veya yorum satiri atla */
        if (temiz[0] == '\0' || temiz[0] == '#')
            continue;

        /* Ayni satirda ; ile ayrilan komutlari isle */
        /* strtok ilk cagirida satiri ; ile boluyor */
        char *token = strtok(temiz, ";");
        while (token) {
            char *t = trim(token); /* token'in da bosluktan temizle */
            if (t[0] != '\0') {
                /* Dizi dolduysa kapasiteyi iki katina cikar (realloc) */
                /* Boylece kac komut gelecegini onceden bilmemize gerek kalmaz */
                if (adet == kapasite) {
                    kapasite *= 2;
                    CommandRecord *yeni = realloc(dizi,
                                         kapasite * sizeof(CommandRecord));
                    if (!yeni) {
                        fprintf(stderr, "Bellek hatasi (realloc)\n");
                        free(dizi);
                        exit(EXIT_FAILURE);
                    }
                    dizi = yeni;
                }
                memset(&dizi[adet], 0, sizeof(CommandRecord)); /* yeni kaydi sifirla */
                strncpy(dizi[adet].raw, t, sizeof(dizi[adet].raw) - 1); /* ham satiri sakla */
                dizi[adet].raw[sizeof(dizi[adet].raw) - 1] = '\0';
                isle_komut(t, &dizi[adet]); /* komutu isle, sonucu dizi[adet]'e yaz */
                adet++;
            }
            token = strtok(NULL, ";"); /* ayni satirda sonraki komutu al */
        }
    }

    *count = adet;  /* kac komut okundu, disariya bildir */
    return dizi;    /* dinamik diziyi cagiran fonksiyona dondur */
}
