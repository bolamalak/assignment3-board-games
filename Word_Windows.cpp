#define NOMINMAX
#include <windows.h>         
#include <cctype>
#include "BoardGame_Framework.h"
#include "Word_Game.h"

// عناصر الواجهة
HWND g_cells[3][3];
HWND g_statusText;
HWND g_letterBox;          
HFONT g_bigFont;
HFONT g_midFont;
unique_ptr<bgf::GameEngine<char>> g_game;

void UpdateScreen(HWND hwnd) {
    if (!g_game) return;
    const auto board = g_game->get_board().get_display_matrix();
    bool isOver = (g_game->get_status() != bgf::GameStatus::IN_PROGRESS);

    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            char label[2] = { board[r][c], '\0' };
            SetWindowTextA(g_cells[r][c], label);
            EnableWindow(g_cells[r][c], !isOver);
        }
    }

    if (isOver) {
        string msg = g_game->get_status_message();
        SetWindowTextA(g_statusText, msg.c_str());
        MessageBoxA(hwnd, msg.c_str(), "Game Over", MB_OK);
    }
    else {
        string turn = "Turn: " + g_game->get_current_player().get_name() + "  (type a letter, then click a cell)";
        SetWindowTextA(g_statusText, turn.c_str());
    }
}

void StartGame(HWND hwnd, bool vsAI) {
    auto board = make_shared<WordBoard>("dic.txt");
    if (!board->dictionary_loaded()) {
        g_game.reset();
        MessageBoxA(hwnd, "Could not open dic.txt.\nPut dic.txt next to the program and start a new game.",
                    "Dictionary missing", MB_OK);
        SetWindowTextA(g_statusText, "dic.txt not found");
        return;
    }

    auto p1 = make_shared<bgf::Player<char>>("Player 1", '1', bgf::PlayerType::HUMAN);

    shared_ptr<bgf::Player<char>> p2;
    if (vsAI)
        p2 = make_shared<WordSmartPlayer>("Smart AI", '2');
    else
        p2 = make_shared<bgf::Player<char>>("Player 2", '2', bgf::PlayerType::HUMAN);

    g_game = make_unique<bgf::GameEngine<char>>(board, array{ p1, p2 }, nullptr);
    UpdateScreen(hwnd);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_CREATE) {
        CreateWindowA("BUTTON", "New: Human vs AI", WS_VISIBLE | WS_CHILD,
            20, 15, 150, 35, hwnd, (HMENU)1, nullptr, nullptr);
        CreateWindowA("BUTTON", "New: 2 Players", WS_VISIBLE | WS_CHILD,
            180, 15, 150, 35, hwnd, (HMENU)2, nullptr, nullptr);

        g_statusText = CreateWindowA("STATIC", "", WS_VISIBLE | WS_CHILD | SS_CENTER,
            20, 60, 310, 40, hwnd, nullptr, nullptr, nullptr);

        g_bigFont = CreateFontA(56, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        g_midFont = CreateFontA(24, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");

        CreateWindowA("STATIC", "Letter:", WS_VISIBLE | WS_CHILD,
            100, 110, 70, 28, hwnd, nullptr, nullptr, nullptr);
        g_letterBox = CreateWindowA("EDIT", "A", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_CENTER | ES_UPPERCASE,
            175, 105, 50, 34, hwnd, (HMENU)50, nullptr, nullptr);
        SendMessageA(g_letterBox, EM_SETLIMITTEXT, 1, 0);
        SendMessageA(g_letterBox, WM_SETFONT, (WPARAM)g_midFont, TRUE);

        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                int id = 100 + (r * 3 + c);
                g_cells[r][c] = CreateWindowA("BUTTON", " ", WS_VISIBLE | WS_CHILD,
                    20 + c * 105, 150 + r * 105, 100, 100,
                    hwnd, (HMENU)(INT_PTR)id, nullptr, nullptr);
                SendMessageA(g_cells[r][c], WM_SETFONT, (WPARAM)g_bigFont, TRUE);
            }
        }

        StartGame(hwnd, true);
        return 0;
    }

    if (msg == WM_COMMAND) {
        int id = LOWORD(wParam);

        if (id == 1) StartGame(hwnd, true);
        if (id == 2) StartGame(hwnd, false);

        if (id >= 100 && id <= 108 && g_game) {
            int row = (id - 100) / 3;
            int col = (id - 100) % 3;

            char buf[4] = { 0 };
            GetWindowTextA(g_letterBox, buf, 4);
            if (!isalpha(static_cast<unsigned char>(buf[0]))) {
                SetWindowTextA(g_statusText, "Type a letter (A-Z) in the Letter box first");
                return 0;
            }

            if (g_game->submit_move(bgf::Move<char>(row, col, buf[0]))) {
                g_game->step_ai();
                UpdateScreen(hwnd);
            }
        }
        return 0;
    }

    if (msg == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    WNDCLASSA wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "WordWindow";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA("WordWindow", "Word Tic-Tac-Toe",
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 365, 520,
        nullptr, nullptr, hInstance, nullptr);

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessageA(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}
