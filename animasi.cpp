#pragma GCC optimize("O2")
#include "ANIMASI.h"
#include <windows.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

static const double PI = 3.14159265358979323846;

void warna(int kode)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), (WORD)kode);
}

static void kursor(bool tampil)
{
    CONSOLE_CURSOR_INFO info;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
    info.bVisible = tampil ? TRUE : FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}

static void keXY(int x, int y)
{
    COORD c;
    c.X = (SHORT)x;
    c.Y = (SHORT)y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void ketik(string teks, int jeda)
{
    for (size_t i = 0; i < teks.size(); i++)
    {
        cout << teks[i] << flush;
        Sleep(jeda);
    }
    cout << endl;
}

void animasiMemuat(string teks)
{
    kursor(false);
    const char putaran[] = "|/-\\";
    for (int i = 0; i <= 30; i++)
    {
        warna(11);
        cout << "\r  " << putaran[i % 4] << " ";
        warna(7);
        cout << teks << " [";
        warna(10);
        for (int j = 0; j < 30; j++)
        {
            cout << (j < i ? '#' : '.');
        }
        warna(7);
        cout << "] " << (i * 100 / 30) << "%   " << flush;
        Sleep(30);
    }
    cout << endl;
    kursor(true);
}

void judulBagian(string judul)
{
    string garis(judul.size() + 8, '=');
    cout << endl;
    warna(11);
    cout << garis << endl;
    cout << "==  ";
    warna(15);
    for (size_t i = 0; i < judul.size(); i++)
    {
        cout << judul[i] << flush;
        Sleep(10);
    }
    warna(11);
    cout << "  ==" << endl;
    cout << garis << endl;
    warna(7);
}

void animasiPembuka()
{
    system("cls");
    kursor(false);
    srand(7);
    warna(8);
    for (int i = 0; i < 70; i++)
    {
        keXY(rand() % 78, rand() % 16);
        cout << (i % 6 == 0 ? '*' : '.');
    }

    const char *bola[5] = {
        "  .-----.  ",
        " / o  .  \\ ",
        "|  .  o . |",
        " \\ .  o  / ",
        "  '-----'  "
    };
    int cx = 39;
    int cy = 8;
    warna(14);
    for (int i = 0; i < 5; i++)
    {
        keXY(cx - 5, cy - 2 + i);
        cout << bola[i];
    }

    int px = -1;
    int py = -1;
    for (int f = 0; f < 120; f++)
    {
        double a = f * 0.11;
        int x = cx + (int)lround(26 * cos(a));
        int y = cy + (int)lround(6 * sin(a));
        bool diBalik = sin(a) < 0 && abs(x - cx) <= 5 && abs(y - cy) <= 2;

        if (px >= 0)
        {
            keXY(px, py);
            if (abs(px - cx) <= 5 && abs(py - cy) <= 2)
            {
                warna(14);
                cout << bola[py - (cy - 2)][px - (cx - 5)];
            }
            else
            {
                warna(3);
                cout << '.';
            }
        }

        if (!diBalik)
        {
            keXY(x, y);
            warna(15);
            cout << 'O' << flush;
            px = x;
            py = y;
        }
        else
        {
            px = -1;
        }
        Sleep(16);
    }

    keXY(0, 17);
    warna(11);
    string judul = "S I S T E M   E K S P L O R A S I   T A T A   S U R Y A";
    cout << string((80 - judul.size()) / 2, ' ');
    ketik(judul, 10);
    warna(7);
    string sub = "Multi Linked List  |  Planet (Parent)  &  Satelit (Child)";
    cout << string((80 - sub.size()) / 2, ' ');
    ketik(sub, 6);
    cout << endl;
    kursor(true);
}

struct V3
{
    double x, y, z;
};

static inline V3 v3(double x, double y, double z)
{
    V3 v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}
static inline V3 operator+(V3 a, V3 b) { return v3(a.x + b.x, a.y + b.y, a.z + b.z); }
static inline V3 operator-(V3 a, V3 b) { return v3(a.x - b.x, a.y - b.y, a.z - b.z); }
static inline V3 operator*(V3 a, double s) { return v3(a.x * s, a.y * s, a.z * s); }
static inline double dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static inline double panjang(V3 a) { return sqrt(dot(a, a)); }
static inline V3 normal(V3 a)
{
    double p = panjang(a);
    return p > 0 ? a * (1.0 / p) : a;
}
static inline V3 putarX(V3 p, double s)
{
    double c = cos(s), n = sin(s);
    return v3(p.x, c * p.y - n * p.z, n * p.y + c * p.z);
}
static inline V3 putarY(V3 p, double s)
{
    double c = cos(s), n = sin(s);
    return v3(c * p.x + n * p.z, p.y, -n * p.x + c * p.z);
}
static inline V3 putarZ(V3 p, double s)
{
    double c = cos(s), n = sin(s);
    return v3(c * p.x - n * p.y, n * p.x + c * p.y, p.z);
}
static inline double batas(double v, double a, double b) { return v < a ? a : (v > b ? b : v); }
static inline V3 campur(V3 a, V3 b, double t)
{
    t = batas(t, 0, 1);
    return a + (b - a) * t;
}

static double acak3(int x, int y, int z)
{
    unsigned int h = (unsigned int)x * 374761393u + (unsigned int)y * 668265263u + (unsigned int)z * 2246822519u;
    h = (h ^ (h >> 13)) * 1274126177u;
    h ^= h >> 16;
    return (h & 0xFFFFFFu) / 16777215.0;
}

static double noise3(double x, double y, double z)
{
    int xi = (int)floor(x), yi = (int)floor(y), zi = (int)floor(z);
    double fx = x - xi, fy = y - yi, fz = z - zi;
    double u = fx * fx * (3 - 2 * fx), v = fy * fy * (3 - 2 * fy), w = fz * fz * (3 - 2 * fz);
    double c000 = acak3(xi, yi, zi), c100 = acak3(xi + 1, yi, zi);
    double c010 = acak3(xi, yi + 1, zi), c110 = acak3(xi + 1, yi + 1, zi);
    double c001 = acak3(xi, yi, zi + 1), c101 = acak3(xi + 1, yi, zi + 1);
    double c011 = acak3(xi, yi + 1, zi + 1), c111 = acak3(xi + 1, yi + 1, zi + 1);
    double x00 = c000 + (c100 - c000) * u, x10 = c010 + (c110 - c010) * u;
    double x01 = c001 + (c101 - c001) * u, x11 = c011 + (c111 - c011) * u;
    double y0 = x00 + (x10 - x00) * v, y1 = x01 + (x11 - x01) * v;
    return y0 + (y1 - y0) * w;
}

static double fbm(V3 p, int oktaf)
{
    double total = 0, amp = 0.5, frek = 1, norm = 0;
    for (int i = 0; i < oktaf; i++)
    {
        total += amp * noise3(p.x * frek + 17.3 * i, p.y * frek, p.z * frek);
        norm += amp;
        amp *= 0.5;
        frek *= 2.07;
    }
    return total / norm;
}

static string hurufKecil(string s)
{
    for (size_t i = 0; i < s.size(); i++)
    {
        s[i] = (char)tolower((unsigned char)s[i]);
    }
    return s;
}

static unsigned int hashTeks(const string &s)
{
    unsigned int h = 2166136261u;
    for (size_t i = 0; i < s.size(); i++)
    {
        h ^= (unsigned char)s[i];
        h *= 16777619u;
    }
    return h;
}

struct Gaya
{
    int jenis;
    double tilt;
    int cincin;
    V3 atmos;
    double atmosKuat;
};

static Gaya gayaPlanet(adrParent P)
{
    string n = hurufKecil(P->info.namaPlanet);
    string t = hurufKecil(P->info.tipePlanet);
    Gaya g;
    g.jenis = 8;
    g.tilt = 0.1;
    g.cincin = 0;
    g.atmos = v3(120, 150, 200);
    g.atmosKuat = 0.0;
    if (n == "merkurius") { g.jenis = 0; g.tilt = 0.0; }
    else if (n == "venus") { g.jenis = 1; g.tilt = 0.05; g.atmos = v3(255, 215, 150); g.atmosKuat = 0.9; }
    else if (n == "bumi") { g.jenis = 2; g.tilt = 0.41; g.atmos = v3(90, 160, 255); g.atmosKuat = 1.1; }
    else if (n == "mars") { g.jenis = 3; g.tilt = 0.44; g.atmos = v3(255, 150, 110); g.atmosKuat = 0.35; }
    else if (n == "jupiter") { g.jenis = 4; g.tilt = 0.05; g.atmos = v3(255, 220, 180); g.atmosKuat = 0.5; }
    else if (n == "saturnus") { g.jenis = 5; g.tilt = 0.47; g.cincin = 1; g.atmos = v3(255, 230, 180); g.atmosKuat = 0.45; }
    else if (n == "uranus") { g.jenis = 6; g.tilt = 1.71; g.cincin = 2; g.atmos = v3(170, 240, 255); g.atmosKuat = 0.7; }
    else if (n == "neptunus") { g.jenis = 7; g.tilt = 0.49; g.atmos = v3(120, 160, 255); g.atmosKuat = 0.8; }
    else if (t.find("gas") != string::npos) { g.jenis = 9; g.atmos = v3(255, 220, 180); g.atmosKuat = 0.5; }
    else if (t.find("es") != string::npos && t.find("terestrial") == string::npos) { g.jenis = 10; g.atmos = v3(170, 240, 255); g.atmosKuat = 0.7; }
    return g;
}

static double selisihSudut(double a, double b)
{
    double d = fmod(a - b + 3 * PI, 2 * PI) - PI;
    return d;
}

static V3 warnaPlanet(int jenis, V3 b)
{
    double lat = asin(batas(b.y, -1, 1));
    double lon = atan2(b.z, b.x);
    V3 c;
    if (jenis == 0 || jenis == 8)
    {
        double n = fbm(b * 4.0, 5);
        c = campur(v3(85, 80, 78), v3(185, 178, 168), (n - 0.3) * 2.5);
        if (noise3(b.x * 9, b.y * 9, b.z * 9) > 0.74) c = c * 0.62;
    }
    else if (jenis == 1)
    {
        double w = fbm(b * 3.0, 3);
        double n = fbm(v3(b.x * 2, b.y * 6 + w * 2.5, b.z * 2), 4);
        c = campur(v3(195, 150, 85), v3(250, 230, 175), (n - 0.3) * 2.5);
    }
    else if (jenis == 2)
    {
        double n = fbm(b * 2.2 + v3(10, 4, 7), 5);
        if (n > 0.53)
        {
            double m = fbm(b * 5.0 + v3(3, 3, 3), 3);
            c = campur(v3(45, 115, 50), v3(150, 130, 80), (m - 0.4) * 3.0);
        }
        else
        {
            c = campur(v3(8, 35, 100), v3(30, 95, 175), (n - 0.3) * 4.0);
        }
        if (fabs(lat) > 1.2) c = v3(232, 238, 245);
        double awan = fbm(b * 3.4 + v3(20, 1, 5), 4);
        if (awan > 0.55) c = campur(c, v3(250, 250, 252), (awan - 0.55) * 4.0);
    }
    else if (jenis == 3)
    {
        double n = fbm(b * 3.0, 5);
        c = campur(v3(115, 42, 22), v3(215, 110, 62), (n - 0.3) * 2.5);
        if (lat > 1.25) c = v3(240, 235, 230);
    }
    else if (jenis == 4 || jenis == 9)
    {
        double t = lat * 9 + (fbm(b * 3.0, 4) - 0.5) * 3.0;
        double v = 0.5 + 0.5 * sin(t);
        double w = 0.5 + 0.5 * sin(lat * 23 + fbm(b * 6.0, 3) * 4.0);
        c = campur(v3(150, 95, 65), v3(238, 218, 185), v);
        c = campur(c, v3(200, 150, 110), w * 0.35);
        if (jenis == 4)
        {
            double dl = (lat + 0.36) / 0.09;
            double dn = selisihSudut(lon, 1.2) / 0.24;
            double k = dl * dl + dn * dn;
            if (k < 1) c = campur(c, v3(195, 85, 55), (1 - k) * 1.4);
        }
    }
    else if (jenis == 5)
    {
        double t = lat * 11 + (fbm(b * 3.0, 3) - 0.5) * 1.5;
        double v = 0.5 + 0.5 * sin(t);
        c = campur(v3(198, 168, 112), v3(242, 224, 176), v);
    }
    else if (jenis == 6 || jenis == 10)
    {
        double v = 0.5 + 0.5 * sin(lat * 6 + fbm(b * 2.0, 3));
        c = campur(v3(135, 198, 214), v3(180, 228, 234), v * 0.6);
    }
    else
    {
        double v = 0.5 + 0.5 * sin(lat * 8 + (fbm(b * 3.0, 4) - 0.5) * 3.0);
        c = campur(v3(38, 66, 168), v3(88, 135, 225), v);
        double dl = (lat + 0.4) / 0.1;
        double dn = selisihSudut(lon, -0.5) / 0.22;
        double k = dl * dl + dn * dn;
        if (k < 1) c = campur(c, v3(20, 30, 90), (1 - k) * 1.3);
    }
    return c;
}

static V3 warnaSatelit(const string &nama, V3 b)
{
    string n = hurufKecil(nama);
    double r = fbm(b * 4.0 + v3(5, 9, 2), 4);
    double t = (r - 0.3) * 2.5;
    V3 c;
    if (n == "io")
    {
        c = campur(v3(200, 168, 60), v3(242, 228, 125), t);
        if (noise3(b.x * 7, b.y * 7, b.z * 7) > 0.72) c = v3(150, 60, 30);
    }
    else if (n == "europa")
    {
        c = campur(v3(190, 170, 150), v3(242, 236, 226), t);
        if (fabs(sin(b.x * 12 + r * 9)) < 0.07) c = v3(150, 100, 80);
    }
    else if (n == "titan") c = campur(v3(190, 128, 48), v3(232, 172, 82), t);
    else if (n == "triton") c = campur(v3(188, 158, 158), v3(236, 216, 210), t);
    else if (n == "bulan")
    {
        c = campur(v3(105, 105, 105), v3(205, 205, 205), t);
        if (noise3(b.x * 8, b.y * 8, b.z * 8) > 0.7) c = c * 0.7;
    }
    else c = campur(v3(95, 90, 85), v3(190, 180, 170), t);
    return c;
}

struct VisSat
{
    adrChild c;
    double a, e, inc, node, theta, arah, kecepatan, radius;
    bool jalurTabrakan;
};

struct Partikel
{
    V3 p, v;
    double umur, umurAwal;
    V3 col;
};

static vector<adrParent> daftarPlanet;
static int idxPlanet = 0;
static HWND hwnd3D = nullptr;
static HDC memDC = nullptr;
static HBITMAP dibBmp = nullptr;
static HBITMAP dibLama = nullptr;
static unsigned int *pix = nullptr;
static vector<float> zbuf;
static vector<unsigned int> latar;
static int lebar = 1100, tinggi = 680;
static double yaw = 0.5, pitch = 0.3, zoom = 1.0, zoomAuto = 1.0, putar = 0.0, popUp = 0.0;
static double fokus = 1000, cx = 0, cy = 0;
static V3 Lv;
static bool jeda = false, jalan = true, seret = false, autoTabrakan = true;
static int mouseX0 = 0, mouseY0 = 0;
static vector<VisSat> sats;
static vector<Partikel> partikel;
static vector<string> logTabrakan;
static string peringatan, namaSorot;
static double waktuPeringatan = 0, waktuAuto = 0, cooldown = 0, kilat = 0, waktuSorot = 0, waktuTotal = 0;
static HFONT fBesar = nullptr, fSedang = nullptr, fKecil = nullptr, fMono = nullptr;
static const double JARAK_KAMERA = 12.0;

static inline unsigned int keRGB(V3 c)
{
    int r = (int)batas(c.x, 0, 255), g = (int)batas(c.y, 0, 255), b = (int)batas(c.z, 0, 255);
    return (unsigned int)((r << 16) | (g << 8) | b);
}

static inline V3 dariRGB(unsigned int p)
{
    return v3((p >> 16) & 255, (p >> 8) & 255, p & 255);
}

static inline void tambahPiksel(int idx, V3 c)
{
    pix[idx] = keRGB(dariRGB(pix[idx]) + c);
}

static inline void campurPiksel(int idx, V3 c, double alpha)
{
    pix[idx] = keRGB(campur(dariRGB(pix[idx]), c, alpha));
}

static inline V3 keArahKamera(V3 w) { return putarX(putarY(w, yaw), pitch); }
static inline V3 keKamera(V3 w)
{
    V3 p = keArahKamera(w);
    p.z += JARAK_KAMERA;
    return p;
}
static inline V3 keDunia(V3 n) { return putarY(putarX(n, -pitch), -yaw); }

static double radiusSat(double diameter) { return 0.03 + 0.1 * sqrt(diameter / 5300.0); }

static double jarakOrbit(const VisSat &s) { return s.a * (1 - s.e * s.e) / (1 + s.e * cos(s.theta)); }

static V3 posisiSat(const VisSat &s, double tilt)
{
    double r = jarakOrbit(s);
    V3 p = v3(r * cos(s.theta), 0, r * sin(s.theta));
    p = putarX(p, s.inc);
    p = putarY(p, s.node);
    return putarZ(p, tilt);
}

static void buatLatar()
{
    latar.assign((size_t)lebar * tinggi, 0);
    for (int y = 0; y < tinggi; y++)
    {
        for (int x = 0; x < lebar; x++)
        {
            V3 col = campur(v3(4, 6, 16), v3(10, 8, 26), (double)y / tinggi);
            double neb = fbm(v3(x * 0.004, y * 0.004, 3.1), 4);
            col = col + v3(40, 20, 70) * batas((neb - 0.5) * 2.2, 0, 1);
            double neb2 = fbm(v3(x * 0.006 + 9, y * 0.006, 1.7), 3);
            col = col + v3(10, 30, 60) * batas((neb2 - 0.55) * 2.5, 0, 1);
            double dx = (x + lebar * 0.15) / (double)lebar, dy = (y - tinggi * 0.35) / (double)lebar;
            col = col + v3(255, 190, 110) * (exp(-(dx * dx + dy * dy) * 5.0) * 0.35);
            latar[(size_t)y * lebar + x] = keRGB(col);
        }
    }
    int jumlah = lebar * tinggi / 700;
    for (int i = 0; i < jumlah; i++)
    {
        int x = (int)(acak3(i, 1, 7) * (lebar - 1));
        int y = (int)(acak3(i, 2, 7) * (tinggi - 1));
        double s = acak3(i, 3, 7);
        V3 c = v3(150, 160, 190) + v3(105, 95, 65) * s;
        latar[(size_t)y * lebar + x] = keRGB(c * (0.3 + 0.7 * s));
    }
}

static void buatBuffer(HWND h, int w, int t)
{
    if (w < 300) w = 300;
    if (t < 300) t = 300;
    lebar = w;
    tinggi = t;
    if (memDC == nullptr)
    {
        HDC layar = GetDC(h);
        memDC = CreateCompatibleDC(layar);
        ReleaseDC(h, layar);
    }
    if (dibBmp != nullptr)
    {
        SelectObject(memDC, dibLama);
        DeleteObject(dibBmp);
    }
    BITMAPINFO bi;
    ZeroMemory(&bi, sizeof(bi));
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -t;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void *bits = nullptr;
    dibBmp = CreateDIBSection(memDC, &bi, DIB_RGB_COLORS, &bits, NULL, 0);
    pix = (unsigned int *)bits;
    dibLama = (HBITMAP)SelectObject(memDC, dibBmp);
    zbuf.assign((size_t)w * t, 1e9f);
    buatLatar();
}

static void bangunSatelit(adrParent P)
{
    sats.clear();
    Gaya g = gayaPlanet(P);
    double aMin = g.cincin == 1 ? 2.6 : (g.cincin == 2 ? 2.25 : 1.7);
    double rMaks = g.cincin == 1 ? 2.3 : 1.25;
    int k = 0;
    for (adrChild C = P->firstChild; C != nullptr; C = C->next, k++)
    {
        int h = (int)hashTeks(C->info.namaSatelit);
        VisSat s;
        s.c = C;
        s.a = aMin + 0.42 * k + 0.15 * acak3(h, 1, 0);
        s.e = 0.02 + 0.10 * acak3(h, 2, 0);
        s.inc = (acak3(h, 3, 0) - 0.5) * 0.5;
        s.node = acak3(h, 4, 0) * 2 * PI;
        s.theta = acak3(h, 5, 0) * 2 * PI;
        s.arah = 1;
        s.kecepatan = 0.9 / pow(s.a, 1.5);
        s.radius = radiusSat(C->info.diameter);
        s.jalurTabrakan = false;
        sats.push_back(s);
        rMaks = max(rMaks, s.a * (1 + s.e) + s.radius);
    }
    zoomAuto = batas(2.9 / rMaks, 0.45, 1.2);
}

static void gantiPlanet()
{
    bangunSatelit(daftarPlanet[idxPlanet]);
    popUp = 0;
    partikel.clear();
    peringatan.clear();
    waktuAuto = 0;
    cooldown = 1.5;
}

static void setPeringatan(const string &teks, double durasi)
{
    peringatan = teks;
    waktuPeringatan = durasi;
}

static void aturJalurTabrakan()
{
    if (sats.size() < 2)
    {
        setPeringatan("Butuh minimal 2 satelit untuk simulasi tabrakan.", 2.5);
        return;
    }
    size_t i = (size_t)(rand() % (int)sats.size());
    size_t j = (size_t)(rand() % (int)(sats.size() - 1));
    if (j >= i) j++;
    double aBaru = 0;
    for (size_t k = 0; k < sats.size(); k++) aBaru = max(aBaru, sats[k].a * (1 + sats[k].e) + sats[k].radius);
    aBaru += 0.3;
    zoomAuto = batas(2.9 / (aBaru + 0.2), 0.45, 1.2);
    sats[i].a = aBaru;
    sats[j].a = aBaru;
    sats[i].e = 0;
    sats[j].e = 0;
    sats[j].inc = sats[i].inc;
    sats[j].node = sats[i].node;
    sats[j].theta = sats[i].theta + PI;
    sats[i].arah = 1;
    sats[j].arah = -1;
    sats[i].kecepatan = 0.55;
    sats[j].kecepatan = 0.55;
    sats[i].jalurTabrakan = true;
    sats[j].jalurTabrakan = true;
    setPeringatan("PERINGATAN: " + sats[i].c->info.namaSatelit + " dan " + sats[j].c->info.namaSatelit + " berada di jalur tabrakan!", 30);
    waktuAuto = 0;
    cooldown = 0.5;
}

static void ledakan(V3 titik)
{
    for (int i = 0; i < 220; i++)
    {
        Partikel q;
        V3 arah = normal(v3((rand() % 2001 - 1000) / 1000.0, (rand() % 2001 - 1000) / 1000.0, (rand() % 2001 - 1000) / 1000.0));
        q.p = titik;
        q.v = arah * (0.25 + (rand() % 1000) / 1000.0 * 1.1);
        q.umurAwal = 0.7 + (rand() % 1000) / 1000.0 * 1.0;
        q.umur = q.umurAwal;
        int jenis = rand() % 3;
        q.col = jenis == 0 ? v3(255, 250, 220) : (jenis == 1 ? v3(255, 170, 60) : v3(255, 90, 40));
        partikel.push_back(q);
    }
}

static void prosesTabrakan(size_t i, size_t j, V3 titik)
{
    adrParent P = daftarPlanet[idxPlanet];
    adrChild A = sats[i].c;
    adrChild B = sats[j].c;
    size_t iKecil = (B->info.diameter > A->info.diameter) ? i : j;
    size_t iBesar = (iKecil == i) ? j : i;
    string namaA = A->info.namaSatelit;
    string namaB = B->info.namaSatelit;
    string namaBesar = sats[iBesar].c->info.namaSatelit;
    string namaKecil = sats[iKecil].c->info.namaSatelit;
    double dLama = sats[iBesar].c->info.diameter;

    adrChild hasil = tabrakanSatelit(P, namaA, namaB);
    if (hasil == nullptr) return;

    sats[iBesar].c = hasil;
    sats[iBesar].radius = radiusSat(hasil->info.diameter);
    sats[iBesar].arah = 1;
    sats[iBesar].kecepatan = 0.9 / pow(sats[iBesar].a, 1.5);
    sats.erase(sats.begin() + iKecil);
    for (size_t k = 0; k < sats.size(); k++) sats[k].jalurTabrakan = false;

    peringatan.clear();
    ledakan(titik);
    kilat = 1.0;
    cooldown = 1.0;
    namaSorot = namaBesar;
    waktuSorot = 5.0;

    char b1[200], b2[200];
    snprintf(b1, sizeof(b1), "%s: %s menabrak %s", P->info.namaPlanet.c_str(), namaKecil.c_str(), namaBesar.c_str());
    snprintf(b2, sizeof(b2), "   %s hancur | %s %.1f -> %.1f km", namaKecil.c_str(), namaBesar.c_str(), dLama, hasil->info.diameter);
    logTabrakan.push_back(b1);
    logTabrakan.push_back(b2);
    while (logTabrakan.size() > 8) logTabrakan.erase(logTabrakan.begin());

    warna(12);
    cout << "[TABRAKAN] " << b1 << endl;
    warna(14);
    cout << "           " << namaKecil << " dihapus dari list satelit " << P->info.namaPlanet
         << ", " << namaBesar << " di-update: diameter " << dLama << " -> " << hasil->info.diameter << " km" << endl;
    warna(7);
}

static void cekTabrakan()
{
    Gaya g = gayaPlanet(daftarPlanet[idxPlanet]);
    for (size_t i = 0; i < sats.size(); i++)
    {
        for (size_t j = i + 1; j < sats.size(); j++)
        {
            V3 a = posisiSat(sats[i], g.tilt);
            V3 b = posisiSat(sats[j], g.tilt);
            if (panjang(a - b) < sats[i].radius + sats[j].radius)
            {
                prosesTabrakan(i, j, (a + b) * 0.5);
                return;
            }
        }
    }
}

static void perbarui(double dt)
{
    waktuTotal += dt;
    popUp = min(1.0, popUp + dt * 1.5);
    kilat = max(0.0, kilat - dt * 2.5);
    waktuSorot = max(0.0, waktuSorot - dt);
    if (waktuPeringatan > 0)
    {
        waktuPeringatan -= dt;
        if (waktuPeringatan <= 0) peringatan.clear();
    }
    if (jeda) return;

    putar += dt * 0.25;
    if (!seret) yaw += dt * 0.04;
    for (size_t i = 0; i < sats.size(); i++)
    {
        VisSat &s = sats[i];
        double r = jarakOrbit(s);
        s.theta += dt * s.arah * s.kecepatan * (s.a / r) * (s.a / r);
    }

    bool adaJalur = false;
    for (size_t i = 0; i < sats.size(); i++)
    {
        if (sats[i].jalurTabrakan) adaJalur = true;
    }
    if (autoTabrakan && !adaJalur && sats.size() >= 2)
    {
        waktuAuto += dt;
        if (waktuAuto > 15) aturJalurTabrakan();
    }

    cooldown -= dt;
    if (cooldown <= 0) cekTabrakan();

    for (size_t i = 0; i < partikel.size(); i++)
    {
        partikel[i].p = partikel[i].p + partikel[i].v * dt;
        partikel[i].v = partikel[i].v * 0.97;
        partikel[i].umur -= dt;
    }
    partikel.erase(remove_if(partikel.begin(), partikel.end(), [](const Partikel &q) { return q.umur <= 0; }), partikel.end());
}

static void gambarBola(V3 pusat, double r, bool planet, const Gaya &g, const string &namaSat, double sorot)
{
    V3 C = keKamera(pusat);
    double rHalo = (planet && g.atmosKuat > 0) ? r * 1.07 : r;
    if (C.z <= rHalo + 0.05) return;
    double rpx = fokus * rHalo / sqrt(C.z * C.z - rHalo * rHalo) + 2;
    double sx = cx + fokus * C.x / C.z;
    double sy = cy - fokus * C.y / C.z;
    int x0 = max(0, (int)(sx - rpx)), x1 = min(lebar - 1, (int)(sx + rpx));
    int y0 = max(0, (int)(sy - rpx)), y1 = min(tinggi - 1, (int)(sy + rpx));
    double CC = dot(C, C);
    for (int y = y0; y <= y1; y++)
    {
        for (int x = x0; x <= x1; x++)
        {
            V3 d = normal(v3((x - cx) / fokus, -(y - cy) / fokus, 1.0));
            double b = dot(d, C);
            double jarak2 = CC - b * b;
            int idx = y * lebar + x;
            if (jarak2 > r * r)
            {
                if (planet && g.atmosKuat > 0 && b > 0 && b < zbuf[idx])
                {
                    double k = 1.0 - (sqrt(jarak2) - r) / (r * 0.07);
                    if (k > 0)
                    {
                        V3 n = normal(d * b - C);
                        double cahaya = batas(dot(n, Lv) + 0.35, 0, 1);
                        tambahPiksel(idx, g.atmos * (k * k * 0.55 * g.atmosKuat * cahaya));
                    }
                }
                continue;
            }
            double t = b - sqrt(r * r - jarak2);
            if (t >= zbuf[idx]) continue;
            V3 n = (d * t - C) * (1.0 / r);
            double dif = dot(n, Lv);
            V3 nw = keDunia(n);
            V3 col;
            if (planet) col = warnaPlanet(g.jenis, putarY(putarZ(nw, -g.tilt), -putar));
            else col = warnaSatelit(namaSat, putarY(nw, -putar * 0.5));
            col = col * (0.05 + 0.95 * batas(dif * 1.1, 0, 1));
            if (planet && g.atmosKuat > 0)
            {
                double rim = pow(1.0 - batas(-dot(n, d), 0, 1), 3.0);
                col = col + g.atmos * (rim * 0.6 * g.atmosKuat * batas(dif + 0.4, 0, 1));
            }
            if (sorot > 0) col = campur(col, v3(255, 235, 140), sorot);
            zbuf[idx] = (float)t;
            pix[idx] = keRGB(col);
        }
    }
}

static void gambarOrbit(const VisSat &s, double tilt)
{
    VisSat t = s;
    for (int i = 0; i < 900; i++)
    {
        t.theta = i * 2 * PI / 900;
        V3 p = keKamera(posisiSat(t, tilt));
        if (p.z <= 0.1) continue;
        int x = (int)(cx + fokus * p.x / p.z);
        int y = (int)(cy - fokus * p.y / p.z);
        if (x < 0 || y < 0 || x >= lebar || y >= tinggi) continue;
        int idx = y * lebar + x;
        if (panjang(p) >= zbuf[idx] - 0.05) continue;
        campurPiksel(idx, s.jalurTabrakan ? v3(255, 80, 80) : v3(120, 180, 240), s.jalurTabrakan ? 0.85 : 0.6);
    }
}

static void gambarCincin(const Gaya &g)
{
    if (g.cincin == 0) return;
    double rIn = g.cincin == 1 ? 1.25 : 1.55;
    double rOut = g.cincin == 1 ? 2.25 : 1.95;
    V3 C = keKamera(v3(0, 0, 0));
    V3 nR = keArahKamera(putarZ(v3(0, 1, 0), g.tilt));
    double rpx = fokus * rOut / (C.z - rOut) + 2;
    double sx = cx + fokus * C.x / C.z;
    double sy = cy - fokus * C.y / C.z;
    int x0 = max(0, (int)(sx - rpx)), x1 = min(lebar - 1, (int)(sx + rpx));
    int y0 = max(0, (int)(sy - rpx)), y1 = min(tinggi - 1, (int)(sy + rpx));
    double CdotN = dot(C, nR);
    for (int y = y0; y <= y1; y++)
    {
        for (int x = x0; x <= x1; x++)
        {
            V3 d = normal(v3((x - cx) / fokus, -(y - cy) / fokus, 1.0));
            double dn = dot(d, nR);
            if (fabs(dn) < 1e-5) continue;
            double t = CdotN / dn;
            int idx = y * lebar + x;
            if (t <= 0 || t >= zbuf[idx]) continue;
            V3 h = d * t - C;
            double rr = panjang(h);
            if (rr < rIn || rr > rOut) continue;
            double alpha;
            V3 col;
            if (g.cincin == 1)
            {
                alpha = 0.35 + 0.45 * noise3(rr * 40, 0.5, 0.5);
                if (rr > 1.92 && rr < 2.0) alpha *= 0.12;
                if (rr < 1.38) alpha *= 0.45;
                col = campur(v3(150, 130, 100), v3(238, 218, 178), noise3(rr * 18, 1.5, 2.5));
            }
            else
            {
                alpha = fmod(rr * 30, 1.0) < 0.25 ? 0.45 : 0.04;
                col = v3(170, 210, 220);
            }
            double proj = dot(h, Lv);
            V3 tegak = h - Lv * proj;
            double cahaya = (proj < 0 && dot(tegak, tegak) < 1.0) ? 0.2 : 0.95;
            campurPiksel(idx, col * cahaya, alpha);
        }
    }
}

static void gambarPartikel()
{
    for (size_t i = 0; i < partikel.size(); i++)
    {
        const Partikel &q = partikel[i];
        V3 p = keKamera(q.p);
        if (p.z <= 0.1) continue;
        int x = (int)(cx + fokus * p.x / p.z);
        int y = (int)(cy - fokus * p.y / p.z);
        double f = q.umur / q.umurAwal;
        for (int dy = 0; dy < 2; dy++)
        {
            for (int dx = 0; dx < 2; dx++)
            {
                int xx = x + dx, yy = y + dy;
                if (xx < 0 || yy < 0 || xx >= lebar || yy >= tinggi) continue;
                int idx = yy * lebar + xx;
                if (panjang(p) >= zbuf[idx]) continue;
                tambahPiksel(idx, q.col * f);
            }
        }
    }
}

static void gelapkan(int x, int y, int w, int t, double alpha)
{
    for (int j = max(0, y); j < min(tinggi, y + t); j++)
    {
        for (int i = max(0, x); i < min(lebar, x + w); i++)
        {
            campurPiksel(j * lebar + i, v3(8, 12, 26), alpha);
        }
    }
    for (int i = max(0, x); i < min(lebar, x + w); i++)
    {
        if (y >= 0 && y < tinggi) pix[y * lebar + i] = keRGB(v3(60, 130, 190));
    }
}

static void tulis(int x, int y, const string &s, COLORREF warnaTeks, HFONT font)
{
    SelectObject(memDC, font);
    SetTextColor(memDC, warnaTeks);
    TextOutA(memDC, x, y, s.c_str(), (int)s.size());
}

static void gambarHUD()
{
    adrParent P = daftarPlanet[idxPlanet];
    char buf[256];
    gelapkan(16, 16, 330, tinggi - 72, 0.62);
    gelapkan(0, tinggi - 44, lebar, 44, 0.7);
    if (!logTabrakan.empty()) gelapkan(lebar - 440, 16, 424, 34 + 18 * (int)logTabrakan.size(), 0.62);
    GdiFlush();
    SetBkMode(memDC, TRANSPARENT);

    tulis(32, 26, "SISTEM EKSPLORASI TATA SURYA", RGB(110, 200, 255), fKecil);
    snprintf(buf, sizeof(buf), "Planet %d dari %d", idxPlanet + 1, (int)daftarPlanet.size());
    tulis(32, 44, buf, RGB(150, 160, 185), fKecil);
    tulis(32, 66, P->info.namaPlanet, RGB(255, 255, 255), fBesar);
    tulis(32, 108, P->info.tipePlanet, RGB(255, 210, 120), fSedang);
    snprintf(buf, sizeof(buf), "Jarak ke Matahari : %.1f juta km", P->info.jarakMatahari);
    tulis(32, 140, buf, RGB(215, 220, 232), fMono);
    snprintf(buf, sizeof(buf), "Diameter          : %.0f km", P->info.diameter);
    tulis(32, 160, buf, RGB(215, 220, 232), fMono);
    snprintf(buf, sizeof(buf), "Jumlah satelit    : %d", countSatelit(P));
    tulis(32, 180, buf, RGB(215, 220, 232), fMono);

    tulis(32, 214, "SATELIT ALAMI", RGB(110, 200, 255), fSedang);
    int y = 242;
    if (P->firstChild == nullptr) tulis(36, y, "Belum ada satelit yang tercatat.", RGB(150, 160, 185), fKecil);
    for (adrChild C = P->firstChild; C != nullptr && y < tinggi - 130; C = C->next)
    {
        bool baru = C->info.namaSatelit == namaSorot && waktuSorot > 0;
        snprintf(buf, sizeof(buf), "%-10s %9.1f km", C->info.namaSatelit.c_str(), C->info.diameter);
        tulis(36, y, buf, baru ? RGB(255, 225, 110) : RGB(225, 230, 240), fMono);
        if (baru) snprintf(buf, sizeof(buf), "baru saja di-update (hasil tabrakan)");
        else if (C->info.tahunDitemukan > 0) snprintf(buf, sizeof(buf), "ditemukan tahun %d", C->info.tahunDitemukan);
        else snprintf(buf, sizeof(buf), "dikenal sejak zaman kuno");
        tulis(36, y + 17, buf, baru ? RGB(255, 200, 90) : RGB(130, 140, 165), fKecil);
        y += 40;
    }

    for (size_t i = 0; i < logTabrakan.size(); i++)
    {
        if (i == 0) tulis(lebar - 424, 24, "LOG TABRAKAN  (update data satelit)", RGB(255, 120, 100), fKecil);
        tulis(lebar - 424, 46 + 18 * (int)i, logTabrakan[i], i % 2 == 0 ? RGB(255, 200, 190) : RGB(255, 225, 140), fMono);
    }

    if (!peringatan.empty() && fmod(waktuTotal, 0.9) < 0.6)
    {
        SIZE ukuran;
        SelectObject(memDC, fSedang);
        GetTextExtentPoint32A(memDC, peringatan.c_str(), (int)peringatan.size(), &ukuran);
        int px = 346 + (lebar - 346 - ukuran.cx) / 2;
        tulis(px, tinggi - 84, peringatan, RGB(255, 90, 80), fSedang);
    }

    snprintf(buf, sizeof(buf), "[<-/->] ganti planet   [seret mouse] putar   [scroll] zoom   [T] tabrakan   [O] auto: %s   [Spasi] %s   [R] reset   [Esc] tutup",
             autoTabrakan ? "ON" : "OFF", jeda ? "lanjut" : "jeda");
    tulis(16, tinggi - 32, buf, RGB(190, 205, 225), fKecil);
}

static void render()
{
    GdiFlush();
    size_t N = (size_t)lebar * tinggi;
    memcpy(pix, latar.data(), N * 4);
    fill(zbuf.begin(), zbuf.end(), 1e9f);

    double t = popUp;
    double c1 = 1.70158, c3 = c1 + 1, u = t - 1;
    double skala = max(0.02, 1 + c3 * u * u * u + c1 * u * u);
    fokus = min(lebar - 346, tinggi) * 0.26 * JARAK_KAMERA * zoom * zoomAuto * skala;
    cx = 346 + (lebar - 346) / 2.0;
    cy = tinggi * 0.47;
    Lv = normal(v3(-0.6, 0.35, -0.72));

    adrParent P = daftarPlanet[idxPlanet];
    Gaya g = gayaPlanet(P);
    gambarBola(v3(0, 0, 0), 1.0, true, g, "", 0);
    for (size_t i = 0; i < sats.size(); i++)
    {
        double sorot = (sats[i].c->info.namaSatelit == namaSorot && waktuSorot > 0) ? 0.45 * (0.5 + 0.5 * sin(waktuTotal * 8)) : 0;
        gambarBola(posisiSat(sats[i], g.tilt), sats[i].radius, false, g, sats[i].c->info.namaSatelit, sorot);
    }
    for (size_t i = 0; i < sats.size(); i++) gambarOrbit(sats[i], g.tilt);
    gambarCincin(g);
    gambarPartikel();

    if (kilat > 0)
    {
        V3 putih = v3(255, 240, 220) * (kilat * 0.18);
        for (size_t i = 0; i < N; i++) pix[i] = keRGB(dariRGB(pix[i]) + putih);
    }
    gambarHUD();
}

static void tombol(int k)
{
    int n = (int)daftarPlanet.size();
    if (k == VK_RIGHT || k == 'D') { idxPlanet = (idxPlanet + 1) % n; gantiPlanet(); }
    else if (k == VK_LEFT || k == 'A') { idxPlanet = (idxPlanet + n - 1) % n; gantiPlanet(); }
    else if (k == VK_SPACE) jeda = !jeda;
    else if (k == 'T') aturJalurTabrakan();
    else if (k == 'O') autoTabrakan = !autoTabrakan;
    else if (k == 'R') { yaw = 0.5; pitch = 0.3; zoom = 1.0; }
    else if (k == VK_UP) zoom = batas(zoom * 1.1, 0.3, 2.5);
    else if (k == VK_DOWN) zoom = batas(zoom / 1.1, 0.3, 2.5);
    else if (k == VK_ESCAPE && hwnd3D != nullptr) DestroyWindow(hwnd3D);
}

static LRESULT CALLBACK prosesJendela(HWND h, UINT m, WPARAM w, LPARAM l)
{
    switch (m)
    {
    case WM_CREATE:
        hwnd3D = h;
        return 0;
    case WM_SIZE:
        if (w != SIZE_MINIMIZED && LOWORD(l) > 0 && HIWORD(l) > 0) buatBuffer(h, LOWORD(l), HIWORD(l));
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(h, &ps);
        if (memDC != nullptr) BitBlt(dc, 0, 0, lebar, tinggi, memDC, 0, 0, SRCCOPY);
        EndPaint(h, &ps);
        return 0;
    }
    case WM_KEYDOWN:
        tombol((int)w);
        return 0;
    case WM_LBUTTONDOWN:
        seret = true;
        mouseX0 = (short)LOWORD(l);
        mouseY0 = (short)HIWORD(l);
        SetCapture(h);
        return 0;
    case WM_LBUTTONUP:
        seret = false;
        ReleaseCapture();
        return 0;
    case WM_MOUSEMOVE:
        if (seret)
        {
            int mx = (short)LOWORD(l), my = (short)HIWORD(l);
            yaw += (mx - mouseX0) * 0.008;
            pitch = batas(pitch + (my - mouseY0) * 0.008, -1.3, 1.3);
            mouseX0 = mx;
            mouseY0 = my;
        }
        return 0;
    case WM_MOUSEWHEEL:
        zoom = batas(zoom * (((short)HIWORD(w)) > 0 ? 1.1 : 0.9), 0.3, 2.5);
        return 0;
    case WM_DESTROY:
        jalan = false;
        hwnd3D = nullptr;
        return 0;
    }
    return DefWindowProcA(h, m, w, l);
}

static HFONT buatFont(int tinggiHuruf, int tebal, const char *nama)
{
    return CreateFontA(-tinggiHuruf, 0, 0, 0, tebal, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                       CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH, nama);
}

void tampilkan3D(ListParent &L)
{
    daftarPlanet.clear();
    for (adrParent P = L.first; P != nullptr; P = P->next) daftarPlanet.push_back(P);
    if (daftarPlanet.empty())
    {
        cout << "[Info] Tidak ada planet untuk ditampilkan." << endl;
        return;
    }

    idxPlanet = 0;
    yaw = 0.5;
    pitch = 0.3;
    zoom = 1.0;
    jeda = false;
    jalan = true;
    seret = false;
    autoTabrakan = true;
    waktuTotal = 0;
    logTabrakan.clear();
    srand((unsigned int)GetTickCount());
    gantiPlanet();

    fBesar = buatFont(34, FW_BOLD, "Segoe UI");
    fSedang = buatFont(18, FW_SEMIBOLD, "Segoe UI");
    fKecil = buatFont(13, FW_NORMAL, "Segoe UI");
    fMono = buatFont(14, FW_NORMAL, "Consolas");

    HINSTANCE inst = GetModuleHandleA(NULL);
    static bool terdaftar = false;
    if (!terdaftar)
    {
        WNDCLASSA wc;
        ZeroMemory(&wc, sizeof(wc));
        wc.style = CS_HREDRAW | CS_VREDRAW;
        wc.lpfnWndProc = prosesJendela;
        wc.hInstance = inst;
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
        wc.lpszClassName = "TataSurya3D";
        RegisterClassA(&wc);
        terdaftar = true;
    }

    RECT rc = {0, 0, 1180, 700};
    AdjustWindowRect(&rc, WS_OVERLAPPEDWINDOW, FALSE);
    int ww = rc.right - rc.left, hh = rc.bottom - rc.top;
    int sx = max(0, (GetSystemMetrics(SM_CXSCREEN) - ww) / 2);
    int sy = max(0, (GetSystemMetrics(SM_CYSCREEN) - hh) / 2);
    HWND h = CreateWindowExA(0, "TataSurya3D", "Sistem Eksplorasi Tata Surya - Tampilan 3D",
                             WS_OVERLAPPEDWINDOW, sx, sy, ww, hh, NULL, NULL, inst, NULL);
    if (h == NULL)
    {
        cout << "[Info] Jendela 3D gagal dibuat." << endl;
        return;
    }
    ShowWindow(h, SW_SHOW);
    UpdateWindow(h);
    SetForegroundWindow(h);

    LARGE_INTEGER frek, t0, t1;
    QueryPerformanceFrequency(&frek);
    QueryPerformanceCounter(&t0);
    MSG msg;
    while (jalan)
    {
        while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }
        if (!jalan || hwnd3D == nullptr || pix == nullptr) break;
        QueryPerformanceCounter(&t1);
        double dt = (double)(t1.QuadPart - t0.QuadPart) / frek.QuadPart;
        t0 = t1;
        if (dt > 0.05) dt = 0.05;
        perbarui(dt);
        render();
        HDC dc = GetDC(hwnd3D);
        BitBlt(dc, 0, 0, lebar, tinggi, memDC, 0, 0, SRCCOPY);
        ReleaseDC(hwnd3D, dc);
        Sleep(1);
    }

    if (hwnd3D != nullptr) DestroyWindow(hwnd3D);
    if (memDC != nullptr)
    {
        SelectObject(memDC, dibLama);
        DeleteObject(dibBmp);
        DeleteDC(memDC);
    }
    memDC = nullptr;
    dibBmp = nullptr;
    dibLama = nullptr;
    pix = nullptr;
    DeleteObject(fBesar);
    DeleteObject(fSedang);
    DeleteObject(fKecil);
    DeleteObject(fMono);
    sats.clear();
    partikel.clear();
}

static COORD posisiKursor()
{
    CONSOLE_SCREEN_BUFFER_INFO info;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
    return info.dwCursorPosition;
}

static void sorotSebentar(const string &teks, int warnaSorot, int warnaAkhir, int jeda)
{
    COORD awal = posisiKursor();
    warna(warnaSorot);
    cout << teks << flush;
    Sleep(jeda);
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), awal);
    warna(warnaAkhir);
    cout << teks << flush;
}

static string ratakanKiri(const string &s, size_t lebarKotak)
{
    if (s.size() >= lebarKotak)
    {
        return s;
    }
    return s + string(lebarKotak - s.size(), ' ');
}

void animasiStruktur(ListParent L)
{
    kursor(false);
    size_t lebarKotak = 9;
    for (adrParent P = L.first; P != nullptr; P = P->next)
    {
        lebarKotak = max(lebarKotak, P->info.namaPlanet.size());
    }

    warna(11);
    cout << "L.first" << endl;
    int jumlahPlanet = 0;
    int jumlahSatelit = 0;
    for (adrParent P = L.first; P != nullptr; P = P->next)
    {
        warna(8);
        cout << "   |" << endl;
        cout << "   v" << endl;
        sorotSebentar("[ " + ratakanKiri(P->info.namaPlanet, lebarKotak) + " ]", 0xE0, 14, 220);
        jumlahPlanet++;
        warna(8);
        cout << " --firstChild--> " << flush;
        Sleep(70);
        for (adrChild C = P->firstChild; C != nullptr; C = C->next)
        {
            sorotSebentar("( " + C->info.namaSatelit + " )", 0xB0, 11, 130);
            jumlahSatelit++;
            warna(8);
            cout << " -next-> " << flush;
            Sleep(50);
        }
        warna(12);
        cout << "NULL" << endl;
    }
    warna(8);
    cout << "   |" << endl;
    cout << "   v" << endl;
    warna(12);
    cout << "  NULL" << endl << endl;

    warna(7);
    cout << "Keterangan: [ ] elemen parent (planet), ( ) elemen child (satelit)," << endl;
    cout << "            panah ke bawah = pointer next antar planet, -next-> = pointer next antar satelit." << endl;
    warna(10);
    cout << "Traversal selesai: " << jumlahPlanet << " planet dan " << jumlahSatelit << " satelit dikunjungi." << endl;
    warna(7);
    kursor(true);
}
