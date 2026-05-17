/*
 * Ad Soyad : [Mehmet Erdem Dokuz, Necdet Arda Atakan]
 * Numara   : [443555, 443564]
 * Dosya    : math_utils.h
 * Aciklama : Sayi teorisi algoritmalari - baslik dosyasi
 */

#ifndef MATH_UTILS_H
#define MATH_UTILS_H

long long gcd(long long a, long long b);
long long mod_inverse(long long a, long long m, int *hata);
long long power_mod(long long base, long long exp, long long mod);
int       is_prime(long long n);
long long euler_phi(long long n);

#endif
// #ifndef #define ve # endif yapıları bu başlık dosyalarının birden fazla ked include edilmesini engellemeyi sağlamaktadır.
// Bu sayede derleyici aynı fonksiyonları birden fazla kez görmemekte ve hata vermemektedir.
