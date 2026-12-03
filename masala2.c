/*
 * 1-topshiriq, 17-variant, 2-masala (pointerlar)
 * 6 ta konvertatsiya funksiyasi (C->F, C->K, F->C, F->K, K->C, K->F)
 * funksiyaga pointerlar massivida saqlanadi: double (*f[6])(double).
 * Menyu tanlovi (1..6) massiv indeksiga aylantiriladi: f[tanlov - 1].
 *
 * Kompilyatsiya: gcc -Wall -Wextra -o masala2 masala2.c
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define QATOR_UZ 128
#define AMALLAR_SONI 6

/* ---------- 6 ta konvertatsiya funksiyasi (bir xil imzoli) ---------- */
double c_dan_f(double c) { return c * 9.0 / 5.0 + 32.0; }
double c_dan_k(double c) { return c + 273.15; }
double f_dan_c(double f) { return (f - 32.0) * 5.0 / 9.0; }
double f_dan_k(double f) { return (f - 32.0) * 5.0 / 9.0 + 273.15; }
double k_dan_c(double k) { return k - 273.15; }
double k_dan_f(double k) { return (k - 273.15) * 9.0 / 5.0 + 32.0; }

/* Har bir amal uchun: kirish/chiqish shkalasi va kirishdagi absolyut nol.
 * Indekslar f[] massividagi indekslarga mos keladi. */
const char kirish_belgi[AMALLAR_SONI]  = { 'C', 'C', 'F', 'F', 'K', 'K' };
const char chiqish_belgi[AMALLAR_SONI] = { 'F', 'K', 'C', 'K', 'C', 'F' };
const double abs_nol[AMALLAR_SONI] = { -273.15, -273.15, -459.67, -459.67, 0.0, 0.0 };

/* Natija pointer orqali qaytariladi: muvaffaqiyat bo'lsa 1, aks holda 0. */
int butun_oqi(const char *satr, int *natija)
{
    char *oxiri;
    long v = strtol(satr, &oxiri, 10);
    if (oxiri == satr)
        return 0;
    while (*oxiri == ' ' || *oxiri == '\t')
        oxiri++;
    if (*oxiri != '\0')
        return 0;
    *natija = (int)v;
    return 1;
}

int haqiqiy_oqi(const char *satr, double *natija)
{
    char *oxiri;
    double v = strtod(satr, &oxiri);
    if (oxiri == satr)
        return 0;
    while (*oxiri == ' ' || *oxiri == '\t')
        oxiri++;
    if (*oxiri != '\0')
        return 0;
    *natija = v;
    return 1;
}

int qator_oqi(char *buf, int hajm)
{
    if (fgets(buf, hajm, stdin) == NULL)
        return 0;
    buf[strcspn(buf, "\n")] = '\0';
    return 1;
}

/* Konvertatsiyani bajaradi: funksiya pointer orqali chaqiriladi,
 * natija esa *natija ga yoziladi. Harorat 0 K dan past bo'lsa 0 qaytaradi. */
int konvertla(double (*amal)(double), double t, double chegara, double *natija)
{
    if (t < chegara)
        return 0;
    *natija = amal(t);      /* (*amal)(t) bilan bir xil */
    return 1;
}

void menyu(void)
{
    printf("\n===== HARORAT KONVERTORI (funksiya pointerlari) =====\n");
    printf("1. C -> F   2. C -> K   3. F -> C\n");
    printf("4. F -> K   5. K -> C   6. K -> F\n");
    printf("0. Chiqish\n");
    printf("Tanlang: ");
}

int main(void)
{
    /* Funksiyaga pointerlar massivi */
    double (*f[AMALLAR_SONI])(double) = {
        c_dan_f, c_dan_k, f_dan_c, f_dan_k, k_dan_c, k_dan_f
    };
    char buf[QATOR_UZ];
    int tanlov, i;
    double t, natija;

    /* Manzillarni %p bilan chiqarish */
    printf("Funksiya pointerlari massivi manzili: f = %p\n", (void *)f);
    for (i = 0; i < AMALLAR_SONI; i++)
        printf("  f[%d] = %p  (%c -> %c)\n", i, (void *)f[i],
               kirish_belgi[i], chiqish_belgi[i]);
    printf("Lokal o'zgaruvchi 'natija' manzili: %p\n", (void *)&natija);

    while (1) {
        menyu();
        if (!qator_oqi(buf, QATOR_UZ))
            break;
        if (!butun_oqi(buf, &tanlov) || tanlov < 0 || tanlov > AMALLAR_SONI) {
            printf("Xato: menyudan 0..6 oralig'idagi raqamni kiriting!\n");
            continue;
        }
        if (tanlov == 0)
            break;

        i = tanlov - 1;                       /* menyu tanlovi -> indeks */
        printf("Haroratni kiriting (%c): ", kirish_belgi[i]);
        if (!qator_oqi(buf, QATOR_UZ))
            break;
        if (!haqiqiy_oqi(buf, &t)) {
            printf("Xato: son kiritilmadi!\n");
            continue;
        }
        if (!konvertla(f[i], t, abs_nol[i], &natija)) {
            printf("Xato: %.2f %c absolyut noldan (0 K) past!\n", t, kirish_belgi[i]);
            continue;
        }
        printf("%.2f %c = %.2f %c   (chaqirilgan funksiya: %p)\n",
               t, kirish_belgi[i], natija, chiqish_belgi[i], (void *)f[i]);
    }
    printf("Dastur tugadi.\n");
    return 0;
}
