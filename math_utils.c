/*
 * Ad Soyad : [Mehmet Erdem Dokuz, Necdet Arda Atakan]
 * Numara   : [443555, 443564]
 * Dosya    : math_utils.c
 * Aciklama : Sayi teorisi algoritmalari implementasyonu
 */

#include "math_utils.h"

/* GCD: Öklid algoritmasının c dilinde implementasyonu. Büyük sayıyı küçüğe böl, kalanı al. Kalan 0 olana kadar devam et. O an elimizde kalan sayı GCD'dir. */
long long gcd(long long a, long long b)
{
    while (b != 0) {
        long long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
    /* Burada int yerine long long kullanmamızın sebebi int modülünün milyarlık sayıları long long modülünün ise 
    katrilyon boyutundaki sayıları hafızada tutabilmesidir.*/
}

/* --- INV: Genisletilmis Oklid ile moduler ters notasyon değeri: O(log(min(a,m))) --- */
/*
// a*x + m*y = GCD(a,m) denklemini çözer. Yani a*x % m ≡ 1  olacak şekilde x'i bulur.
// GCD != 1 ise ters yok → hata=1 verilir, -1 döndürülür.
// GCD == 1 ise x mod m döndürülür.
// Not: C'de mod işlemi negatif sayılar için negatif sonuç verebilir, bu yüzden sonucu pozitif yapmak için (x % m + m) % m formu kullanılır.
 */
long long mod_inverse(long long a, long long m, int *hata) /*a, m, hata parametreleri tanımlandı*/
{
    long long old_r = a, r = m; /*Öklid algoritmasındaki a ve b değerleri gibi düşünebiliriz.*/
    long long old_s = 1, s = 0;/*Bunlar x katsayısını takip ediyor. Algoritma ilerledikçe bu değerler güncellenicek ve en sonunda old_s bize modüler tersi vericek.*/

    while (r != 0) {
        long long q    = old_r / r;
        long long temp = r;
        r              = old_r - q * r;
        old_r          = temp;

        temp  = s;
        s     = old_s - q * s;
        old_s = temp;
    }

    /* old_r = GCD(a, m) */
    if (old_r != 1) {
        *hata = 1;
        return -1;
    }

    *hata = 0;
    return (old_s % m + m) % m; /* Negatif sonucu pozitif yapmak için mod alma işlemini burda kullandık. Ayrıca burdan çıkan sonuç bize x değerini verir. */
}

/* --- POW: İkili sayı olarak üs alma (fast exponentiation) notasyonu: O(log b) --- */
/*
 * Her adimda taban karesi alinir, us tekse sonuc guncellenmektedir.
 * long long kapasitesinin taşmasını önlemek icin her çarpımdan sonra % mod uygulanmıştır.
 */
long long power_mod(long long base, long long exp, long long mod) /*power_mod fonksiyonu içinde base, exp ve mod parametreleri tanımlandı*/
{
    long long result = 1; //Sonucu burada biriktireceğiz, başlangıç değeri 1.
    base = base % mod; //Base'i mod'a göre küçültüyoruz ki taşma olmasın

    while (exp > 0) {
        if (exp % 2 == 1)                        /* üs tek mi? */
            result = result * base % mod;
        base = base * base % mod;
        exp >>= 1;                          /* us ikiye bol, sayının bütün bitlerini sağa kaydırır, bunun sonucunda en sağdaki bit düşer ve exp ikiye bölünmüş olur. */
    }
    return result;
}

/* --- PRIME: Asallik testi, notasyonu: O(sqrt(N)) --- */
/*
 * Optimizasyon: cift sayilar ve 3'un katlari basta elenir.
 * i=5'ten baslanarak sadece 6k-1 ve 6k+1 formu denenir.
 */
int is_prime(long long n)
{
    if (n <= 1) return 0;
    if (n <= 3) return 1; //Burda kastımız n 2 veya 3 ise asal sayıdır, çünkü 2 ve 3'ün kendisi dışında böleni yoktur. Bu if bloğu 1i kapsamaz çünkü 1 için üstte özel if bloğu oluşturduk.
    if (n % 2 == 0 || n % 3 == 0) return 0; //2ye veya 3'e bölümünden kalan 0 ise asal değildir, çünkü 2 veya 3'ün kendisi dışında böleni vardır.

    for (long long i = 5; i * i <= n; i += 6) { /*5'ten başlayarak 6k-1 ve 6k+1 formundaki sayıları kontrol ediyoruz. Çünkü tüm asal sayılar 6k ± 1 formundadır (2 ve 3 hariç). Bu döngüde i=5, i=7, i=11, i=13, i=17, i=19 gibi sayıları kontrol ederiz. */
        if (n % i == 0 || n % (i + 2) == 0)
            return 0;
    }
    return 1;
}

/* --- PHI: Euler Totient Fonksiyonu, notasyonu: O(sqrt(N)) --- */
/*
 * Asal çarpanlara ayırma yöntemi kullanılmaktadır.
 * Hassasiyet kaybı olmasın dıye: sonuc = sonuc - (sonuc / p) ifadesi kullanılır
 * float/double kullanilmaz.
 * Kısaca 1'den n'e kadar olan sayılar içinde n ile ortak böleni olmayan sayıların adedi.
 */
long long euler_phi(long long n)
{
    long long result = n;

    for (long long p = 2; p * p <= n; p++) {
        if (n % p == 0) {
            while (n % p == 0)
                n /= p;
            result = result - (result / p);
        }
    }
    /* n > 1 kalan asal carpan varsa */
    if (n > 1)
        result = result - (result / n);

    return result;
}
