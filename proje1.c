#include <windows.h>
#include <string.h>
#include <stdio.h>

#define ID_KILITLE 1
#define ID_AC      2

#define DOSYA  "kilitli.dat"   // notun kaydedildigi dosya
#define ISARET "KILIT:"        // dogru parolayi anlamak icin

HWND hMetin, hParola;

// Veriyi parola ile karistirir (ayni islem hem kilitler hem acar)
void karistir(char veri[], int uzunluk, char parola[])
{
    int p = strlen(parola);
    int i;
    for (i = 0; i < uzunluk; i++)
        veri[i] = veri[i] ^ parola[i % p];
}

void kilitle(void)
{
    char parola[50];
    char metin[5000];
    char veri[5100];

    GetWindowTextA(hParola, parola, 50);
    GetWindowTextA(hMetin, metin, 5000);

    if (strlen(parola) == 0)
    {
        MessageBoxA(NULL, "Parola yazin!", "Uyari", MB_OK | MB_ICONWARNING);
        return;
    }

    // Basa isaret ekle, sonra karistir
    strcpy(veri, ISARET);
    strcat(veri, metin);
    int uzunluk = strlen(veri);
    karistir(veri, uzunluk, parola);

    FILE *f = fopen(DOSYA, "wb");
    if (f == NULL)
    {
        MessageBoxA(NULL, "Dosya kaydedilemedi!", "Hata", MB_OK | MB_ICONERROR);
        return;
    }
    fwrite(veri, 1, uzunluk, f);
    fclose(f);

    SetWindowTextA(hMetin, "");   // ekrandaki notu temizle
    MessageBoxA(NULL, "Not kilitlendi!", "Basarili", MB_OK | MB_ICONINFORMATION);
}

void ac(void)
{
    char parola[50];
    char veri[5100];

    GetWindowTextA(hParola, parola, 50);

    if (strlen(parola) == 0)
    {
        MessageBoxA(NULL, "Parola yazin!", "Uyari", MB_OK | MB_ICONWARNING);
        return;
    }

    FILE *f = fopen(DOSYA, "rb");
    if (f == NULL)
    {
        MessageBoxA(NULL, "Kilitli not yok!", "Hata", MB_OK | MB_ICONERROR);
        return;
    }
    int uzunluk = fread(veri, 1, 5099, f);
    fclose(f);

    karistir(veri, uzunluk, parola);
    veri[uzunluk] = '\0';

    // Isaret yoksa parola yanlis demektir
    if (strncmp(veri, ISARET, strlen(ISARET)) != 0)
    {
        MessageBoxA(NULL, "Parola yanlis!", "Hata", MB_OK | MB_ICONERROR);
        return;
    }

    SetWindowTextA(hMetin, veri + strlen(ISARET));
}

LRESULT CALLBACK pencereIslem(HWND hwnd, UINT mesaj, WPARAM w, LPARAM l)
{
    switch (mesaj)
    {
    case WM_CREATE:
        CreateWindowA("STATIC", "Notunu yaz:", WS_VISIBLE | WS_CHILD,
                      20, 15, 200, 20, hwnd, NULL, NULL, NULL);
        hMetin = CreateWindowA("EDIT", "",
                      WS_VISIBLE | WS_CHILD | WS_BORDER | WS_VSCROLL |
                      ES_MULTILINE | ES_AUTOVSCROLL | ES_WANTRETURN,
                      20, 38, 340, 150, hwnd, NULL, NULL, NULL);

        CreateWindowA("STATIC", "Parola:", WS_VISIBLE | WS_CHILD,
                      20, 200, 200, 20, hwnd, NULL, NULL, NULL);
        hParola = CreateWindowA("EDIT", "",
                      WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL | ES_PASSWORD,
                      20, 222, 340, 24, hwnd, NULL, NULL, NULL);

        CreateWindowA("BUTTON", "Kilitle", WS_VISIBLE | WS_CHILD,
                      20, 265, 160, 34, hwnd, (HMENU)ID_KILITLE, NULL, NULL);
        CreateWindowA("BUTTON", "Ac", WS_VISIBLE | WS_CHILD,
                      200, 265, 160, 34, hwnd, (HMENU)ID_AC, NULL, NULL);
        break;

    case WM_COMMAND:
        if (LOWORD(w) == ID_KILITLE)
            kilitle();
        else if (LOWORD(w) == ID_AC)
            ac();
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProcA(hwnd, mesaj, w, l);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR args, int nShow)
{
    WNDCLASSA wc = {0};
    wc.lpfnWndProc = pencereIslem;
    wc.hInstance = hInst;
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.hCursor = LoadCursorA(NULL, IDC_ARROW);
    wc.lpszClassName = "Proje1Penceresi";
    RegisterClassA(&wc);

    HWND pencere = CreateWindowA("Proje1Penceresi", "Kilitli Not Defteri",
                      WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
                      300, 200, 400, 370, NULL, NULL, hInst, NULL);

    ShowWindow(pencere, nShow);

    MSG msg;
    while (GetMessageA(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}