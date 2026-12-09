// ============================================================
//  HAMO 3D RACER — A pure C++ 3D-style console game
//  (Raycasting-style pseudo-3D rendering, no external libs)
//  Music: "Hamo El-Morshedy" via Windows PlaySound (winmm)
//  Build: Visual Studio -> Ctrl+F5  (C++ Console App project)
// ============================================================

#include <windows.h>   // console handle, PlaySound, Sleep
#include <iostream>
#include <vector>
#include <cmath>
#include <string>
#include <cstdlib>
#include <ctime>

// ---------------- CONFIG ----------------
#define SCREEN_W   120
#define SCREEN_H   40
#define FOV        3.14159f / 4.0f
#define DEPTH      16.0f
#define ROAD_WIDTH 1.0f

// Music file — put "hamo.wav" next to the .exe or give a full path
#define MUSIC_FILE TEXT("hamo.wav")

// ---------------- GLOBALS ----------------
HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
SMALL_RECT windowSize = { 0, 0, SCREEN_W - 1, SCREEN_H - 1 };
COORD bufferSize = { SCREEN_W, SCREEN_H };

wchar_t screen[SCREEN_W * SCREEN_H];
DWORD bytesWritten = 0;

// Player state
float playerX = 2.0f;
float playerY = 2.0f;
float playerA = 0.0f;   // angle
float playerSpeed = 0.0f;

// Map (simple track layout, 1 = wall/building, 0 = road)
std::wstring map;
int mapW = 16, mapH = 16;

// Music toggle
bool musicOn = true;

// ---------------- MAP INIT ----------------
void InitMap()
{
    map.assign(mapW * mapH, L'.');
    // Border walls
    for (int x = 0; x < mapW; x++) { map[x] = L'#'; map[(mapH - 1) * mapW + x] = L'#'; }
    for (int y = 0; y < mapH; y++) { map[y * mapW] = L'#'; map[y * mapW + mapW - 1] = L'#'; }
    // Inner obstacles (buildings)
    for (int i = 4; i < 8; i++) {
        map[3 * mapW + i] = L'#';
        map[11 * mapW + i] = L'#';
    }
    for (int i = 3; i < 7; i++) {
        map[i * mapW + 3] = L'#';
        map[i * mapW + 12] = L'#';
    }
    map[7 * mapW + 7] = L'#';
    map[7 * mapW + 8] = L'#';
    map[8 * mapW + 7] = L'#';
    map[8 * mapW + 8] = L'#';
}

// ---------------- RENDER RAYCAST (pseudo-3D) ----------------
void Render3D()
{
    for (int x = 0; x < SCREEN_W; x++)
    {
        float rayAngle = (playerA - FOV / 2.0f) + ((float)x / (float)SCREEN_W) * FOV;
        float distanceToWall = 0.0f;
        bool hitWall = false;

        float eyeX = sinf(rayAngle);
        float eyeY = cosf(rayAngle);

        while (!hitWall && distanceToWall < DEPTH)
        {
            distanceToWall += 0.1f;
            int testX = (int)(playerX + eyeX * distanceToWall);
            int testY = (int)(playerY + eyeY * distanceToWall);

            if (testX < 0 || testX >= mapW || testY < 0 || testY >= mapH)
            {
                hitWall = true;
                distanceToWall = DEPTH;
            }
            else if (map[testY * mapW + testX] == L'#')
            {
                hitWall = true;
            }
        }

        float ceiling = (float)(SCREEN_H / 2.0f) - SCREEN_H / ((float)distanceToWall);
        float floor = SCREEN_H - ceiling;

        wchar_t wallShade;
        if (distanceToWall <= DEPTH / 4.0f)      wallShade = 0x2588; // Full block
        else if (distanceToWall < DEPTH / 3.0f)  wallShade = 0x2593;
        else if (distanceToWall < DEPTH / 2.0f)  wallShade = 0x2592;
        else if (distanceToWall < DEPTH)         wallShade = 0x2591;
        else                                     wallShade = L' ';

        for (int y = 0; y < SCREEN_H; y++)
        {
            if (y <= ceiling) screen[y * SCREEN_W + x] = L' ';      // Sky
            else if (y > ceiling && y < floor) screen[y * SCREEN_W + x] = wallShade;
            else screen[y * SCREEN_W + x] = L'-';                    // Road
        }
    }
}

// ---------------- HUD / MINIMAP ----------------
void RenderHUD()
{
    // Minimap (top-right)
    for (int mx = 0; mx < mapW; mx++)
        for (int my = 0; my < mapH; my++)
            screen[(my + 1) * SCREEN_W + SCREEN_W - mapW - 2 + mx] = map[my * mapW + mx];

    // Player dot on minimap
    screen[((int)playerY + 1) * SCREEN_W + SCREEN_W - mapW - 2 + (int)playerX] = L'P';

    // Status bar
    std::wstring status = L" HAMO 3D RACER  |  [W/S] Speed  [A/D] Turn  [M] Music  [ESC] Quit  |  Music: ";
    status += (musicOn ? L"ON " : L"OFF");
    for (size_t i = 0; i < status.size() && i < (size_t)SCREEN_W; i++)
        screen[(SCREEN_H - 1) * SCREEN_W + i] = status[i];
}

// ---------------- INPUT ----------------
void HandleInput()
{
    if (GetAsyncKeyState(VK_UP) & 0x8000 || GetAsyncKeyState('W') & 0x8000) playerSpeed = 4.0f;
    else if (GetAsyncKeyState(VK_DOWN) & 0x8000 || GetAsyncKeyState('S') & 0x8000) playerSpeed = -4.0f;
    else playerSpeed = 0.0f;

    if (GetAsyncKeyState(VK_LEFT) & 0x8000 || GetAsyncKeyState('A') & 0x8000) playerA -= 0.08f;
    if (GetAsyncKeyState(VK_RIGHT) & 0x8000 || GetAsyncKeyState('D') & 0x8000) playerA += 0.08f;

    if (GetAsyncKeyState('M') & 0x8000)
    {
        musicOn = !musicOn;
        if (musicOn) PlaySound(MUSIC_FILE, NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
        else PlaySound(NULL, NULL, 0);
        Sleep(200);
    }
    if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) exit(0);
}

// ---------------- MOVEMENT ----------------
void UpdatePlayer(float dt)
{
    float newX = playerX + sinf(playerA) * playerSpeed * dt;
    float newY = playerY + cosf(playerA) * playerSpeed * dt;

    if (map[(int)newY * mapW + (int)newX] != L'#')
    {
        playerX = newX;
        playerY = newY;
    }
}

// ---------------- MAIN ----------------
int main()
{
    // Setup console
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleTitleW(L"HAMO 3D RACER");
    SetConsoleWindowInfo(hConsole, TRUE, &windowSize);
    SetConsoleScreenBufferSize(hConsole, bufferSize);

    // Hide cursor
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hConsole, &cursorInfo);

    InitMap();
    srand((unsigned)time(0));

    // Try to start background music (hamo.wav)
    if (!PlaySound(MUSIC_FILE, NULL, SND_FILENAME | SND_ASYNC | SND_LOOP))
    {
        // File not found - game still works, just no music
        musicOn = false;
    }

    // Title screen
    std::wcout << L"\n\n  ==========================================\n";
    std::wcout << L"       HAMO 3D RACER - by Elshe\n";
    std::wcout << L"  ==========================================\n";
    std::wcout << L"   Controls: W/S = move, A/D = turn\n";
    std::wcout << L"             M = music on/off, ESC = quit\n";
    std::wcout << L"   Music file: hamo.wav (place next to exe)\n";
    std::wcout << L"\n   Press any key to start...";
    std::wcin.get();

    auto tp1 = std::chrono::system_clock::now();
    auto tp2 = tp1;

    // Game loop
    while (true)
    {
        tp2 = std::chrono::system_clock::now();
        std::chrono::duration<float> elapsedTime = tp2 - tp1;
        tp1 = tp2;
        float dt = elapsedTime.count();

        HandleInput();
        UpdatePlayer(dt);
        Render3D();
        RenderHUD();

        // Draw frame
        screen[SCREEN_W * SCREEN_H - 1] = L'\0';
        SetConsoleCursorPosition(hConsole, { 0, 0 });
        WriteConsoleOutputCharacterW(hConsole, screen, SCREEN_W * SCREEN_H, { 0,0 }, &bytesWritten);
    }

    return 0;
}
