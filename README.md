# OS_T1_V17_Nosiraliyev — 1-topshiriq, 17-variant

C tili asoslari, kompilyatsiya bosqichlari va pointerlar.

## A qism — Hello World 4 bosqichda

```bash
gcc -E hello.c -o hello.i   # 1. preprotsessor: #include va makroslar ochiladi
gcc -S hello.i -o hello.s   # 2. kompilyatsiya: assembler kodi
gcc -c hello.s -o hello.o   # 3. assemblerlash: obyekt (mashina) kodi
gcc hello.o -o hello        # 4. linking: bajariluvchi fayl
./hello
```

## B qism

**1-masala** (`masala1.c`) — menyuli harorat konvertori (Selsiy, Farengeyt, Kelvin), `switch` bilan.
0 K dan past harorat xato hisoblanadi.

**2-masala** (`masala2.c`) — 6 ta konvertatsiya funksiyasi `double (*f[6])(double)`
funksiya pointerlari massivida saqlanadi, menyu tanlovi indeks bo'ladi.

```bash
gcc -Wall -Wextra -o masala1 masala1.c
./masala1

gcc -Wall -Wextra -o masala2 masala2.c
./masala2
```
