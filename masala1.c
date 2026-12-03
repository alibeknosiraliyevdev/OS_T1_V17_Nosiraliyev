/*
 * 1-topshiriq, 17-variant, 1-masala (C asoslari)
 * Menyuli harorat konvertori: Selsiy, Farengeyt, Kelvin (switch bilan).
 * Absolyut noldan past harorat (0 K dan kichik) xato hisoblanadi.
 *
 * Kompilyatsiya: gcc -Wall -Wextra -o masala1 masala1.c
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define QATOR_UZ 128

/* Absolyut nol uch shkalada */
#define ABS_NOL_C (-273.15)
#define ABS_NOL_F (-459.67)
#define ABS_NOL_K 0.0

/* Satrni butun songa aylantiradi. Muvaffaqiyatli bo'lsa 1, aks holda 0. */
int butun_oqi(const char *satr, int *natija)
{
    char *oxiri;
    long v = strtol(satr, &oxiri, 10);
    if (oxiri == satr)                 /* birorta ham raqam o'qilmadi */
        return 0;
    while (*oxiri == ' ' || *oxiri == '\t')
        oxiri++;
    if (*oxiri != '\0')                /* sondan keyin ortiqcha belgi bor */
        return 0;
    *natija = (int)v;
    return 1;
}

/* Satrni haqiqiy songa aylantiradi. Muvaffaqiyatli bo'lsa 1, aks holda 0. */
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

/* Bir qatorni o'qib, oxiridagi '\n' ni olib tashlaydi. EOF bo'lsa 0. */
int qator_oqi(char *buf, int hajm)
{
    if (fgets(buf, hajm, stdin) == NULL)
        return 0;
    buf[strcspn(buf, "\n")] = '\0';
    return 1;
}

/* Kiritilgan harorat o'z shkalasida absolyut noldan past emasligini tekshiradi */
int harorat_togrimi(double t, double abs_nol)
{
    return t >= abs_nol;
}

void menyu(void)
{
    printf("\n===== HARORAT KONVERTORI =====\n");
    printf("1. Selsiy    -> Farengeyt\n");
    printf("2. Selsiy    -> Kelvin\n");
    printf("3. Farengeyt -> Selsiy\n");
    printf("4. Farengeyt -> Kelvin\n");
    printf("5. Kelvin    -> Selsiy\n");
    printf("6. Kelvin    -> Farengeyt\n");
    printf("0. Chiqish\n");
    printf("Tanlang: ");
}

int main(void)
{
    char buf[QATOR_UZ];
    int tanlov;
    double t, natija, abs_nol;
    const char *kirish_nomi;

    while (1) {
        menyu();
        if (!qator_oqi(buf, QATOR_UZ))
            break;                                 /* EOF */
        if (!butun_oqi(buf, &tanlov) || tanlov < 0 || tanlov > 6) {
            printf("Xato: menyudan 0..6 oralig'idagi raqamni kiriting!\n");
            continue;
        }
        if (tanlov == 0)
            break;

        /* Kirish shkalasini aniqlash */
        if (tanlov <= 2)      { kirish_nomi = "Selsiy";    abs_nol = ABS_NOL_C; }
        else if (tanlov <= 4) { kirish_nomi = "Farengeyt"; abs_nol = ABS_NOL_F; }
        else                  { kirish_nomi = "Kelvin";    abs_nol = ABS_NOL_K; }

        printf("Haroratni kiriting (%s): ", kirish_nomi);
        if (!qator_oqi(buf, QATOR_UZ))
            break;
        if (!haqiqiy_oqi(buf, &t)) {
            printf("Xato: son kiritilmadi!\n");
            continue;
        }
        if (!harorat_togrimi(t, abs_nol)) {
            printf("Xato: %.2f %s absolyut noldan (0 K) past!\n", t, kirish_nomi);
            continue;
        }

        switch (tanlov) {
        case 1: natija = t * 9.0 / 5.0 + 32.0;
                printf("%.2f C = %.2f F\n", t, natija); break;
        case 2: natija = t + 273.15;
                printf("%.2f C = %.2f K\n", t, natija); break;
        case 3: natija = (t - 32.0) * 5.0 / 9.0;
                printf("%.2f F = %.2f C\n", t, natija); break;
        case 4: natija = (t - 32.0) * 5.0 / 9.0 + 273.15;
                printf("%.2f F = %.2f K\n", t, natija); break;
        case 5: natija = t - 273.15;
                printf("%.2f K = %.2f C\n", t, natija); break;
        case 6: natija = (t - 273.15) * 9.0 / 5.0 + 32.0;
                printf("%.2f K = %.2f F\n", t, natija); break;
        }
    }
    printf("Dastur tugadi.\n");
    return 0;
}
