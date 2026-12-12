/* zam.h : "Mergen algoritm" togloomiin Si hel deerh talbar.
   Togloomiin "Si helnii kod" tsonhnii kodoo huulj, ene failtai neg havtast
   hadgalaad khurvuulj ajilluulna. Tuvshnii dugaaraa #include-iin umnu
   #define TUVSHIN 7 gej bichne (1-16).
   Zohiogch: T.Pagamdulam. "Programmchlalyn undes: Flowgorithm ba Si hel". */
#ifndef ZAM_H
#define ZAM_H
#include <stdio.h>
#include <stdlib.h>

#ifndef TUVSHIN
#define TUVSHIN 1
#endif
#define ZAM_TOO 16
#define ZAM_MUR 8

static const char *zam_g[ZAM_TOO][ZAM_MUR] = {
    {"S..*", 0, 0, 0, 0, 0, 0, 0},   /* 1 */
    {"..*", "...", "S..", 0, 0, 0, 0, 0},   /* 2 */
    {"*..", ".#.", "S.*", 0, 0, 0, 0, 0},   /* 3 */
    {"S......*", 0, 0, 0, 0, 0, 0, 0},   /* 4 */
    {"*..*", "....", "....", "S..*", 0, 0, 0, 0},   /* 5 */
    {"S....", "####.", "*....", 0, 0, 0, 0, 0},   /* 6 */
    {"...*", "..*.", ".*..", "S...", 0, 0, 0, 0},   /* 7 */
    {".....*", "....*.", "...*..", "..*...", ".*....", "S.....", 0, 0},   /* 8 */
    {"..*..", ".....", "*.S.*", ".....", "..*..", 0, 0, 0},   /* 9 */
    {"S.........*", 0, 0, 0, 0, 0, 0, 0},   /* 10 */
    {".......*", "......*.", ".....*..", "....*...", "...*....", "..*.....", ".*......", "S......."},   /* 11 */
    {".....", ".###.", "..*#.", "####.", "S....", 0, 0, 0},   /* 12 */
    {"S.....", "#####.", "...*#.", ".####.", "*....*", 0, 0, 0},   /* 13 */
    {"S....", "####.", ".....", ".####", "....*", 0, 0, 0},   /* 14 */
    {"S......*", 0, 0, 0, 0, 0, 0, 0},   /* 15 */
    {"S.....*", "######.", "*......", ".######", "......*", "######.", "*......", 0}   /* 16 */
};
static const int zam_zug[ZAM_TOO] = {1, 0, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1};
static char zam_m[ZAM_MUR][12];
static int zam_mur, zam_bagana, zam_r, zam_c, zam_d, zam_n = -1, zam_alham, zam_dun;
static const int zam_dr[4] = {-1, 0, 1, 0}, zam_dc[4] = {0, 1, 0, -1};

void zam_zur(void)
{
    int r, c;
    for (r = 0; r < zam_mur; r++) {
        for (c = 0; c < zam_bagana; c++) {
            if (r == zam_r && c == zam_c) printf("%c ", "^>v<"[zam_d]);
            else printf("%c ", zam_m[r][c]);
        }
        printf("\n");
    }
}

void zam_duusgah(void)
{
    zam_zur();
    if (zam_dun == 1) printf("Amjilttai! Buh odyg %d alhamd tsugluullaa.\n", zam_alham);
    else if (zam_dun == 2) printf("Murguldluu! Alhmaa dahin tool.\n");
    else printf("Od uldlee: %d.\n", zam_n);
}

void zam_ekhleh(void)
{
    int r, c, t = TUVSHIN - 1;
    if (zam_n >= 0) return;
    if (t < 0 || t >= ZAM_TOO) { printf("TUVSHIN 1-%d baina.\n", ZAM_TOO); exit(1); }
    zam_n = 0;
    zam_d = zam_zug[t];
    for (r = 0; r < ZAM_MUR && zam_g[t][r] != 0; r++) {
        for (c = 0; zam_g[t][r][c] != '\0'; c++) {
            zam_m[r][c] = zam_g[t][r][c];
            if (zam_m[r][c] == '*') zam_n++;
            if (zam_m[r][c] == 'S') { zam_r = r; zam_c = c; zam_m[r][c] = '.'; }
        }
        zam_bagana = c;
    }
    zam_mur = r;
    printf("Mergen algoritm. Tuvshin %d\n", TUVSHIN);
    zam_zur();
    printf("\n");
    atexit(zam_duusgah);
}

/* urd nud haalttai (chuluu esvel talbariin zah) bol 1 */
int khaalttai(void)
{
    int r, c;
    zam_ekhleh();
    r = zam_r + zam_dr[zam_d];
    c = zam_c + zam_dc[zam_d];
    return r < 0 || c < 0 || r >= zam_mur || c >= zam_bagana || zam_m[r][c] == '#';
}

/* buh od tsuglarsan bol 1 */
int od_duussan(void)
{
    zam_ekhleh();
    return zam_n == 0;
}

void zuun(void)
{
    zam_ekhleh();
    zam_alham++;
    zam_d = (zam_d + 3) % 4;
}

void baruun(void)
{
    zam_ekhleh();
    zam_alham++;
    zam_d = (zam_d + 1) % 4;
}

void urag(void)
{
    zam_ekhleh();
    zam_alham++;
    if (khaalttai()) { zam_dun = 2; exit(0); }
    zam_r += zam_dr[zam_d];
    zam_c += zam_dc[zam_d];
    if (zam_m[zam_r][zam_c] == '*') {
        zam_m[zam_r][zam_c] = '.';
        zam_n--;
        if (zam_n == 0) { zam_dun = 1; exit(0); }
    }
}

#endif
