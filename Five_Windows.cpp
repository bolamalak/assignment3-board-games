#define NOMINMAX
#include <windows.h>
#include "BoardGame_Framework.h"
#include "Five_Game.h"

HWND g_cells[5][5];
HWND g_statusText;
HFONT g_bigFont;
unique_ptr<bgf::GameEngine<char>> g_game;

void UpdateScreen(HWND hwnd) {
    const auto board = g_game->get_board().get_display_matrix();
    bool isOver = (g_game->get_status() != bgf::GameStatus::IN_PROGRESS);

    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            char label[2] = { board[r][c], '\0' };
            SetWindowTextA(g_cells[r][c], label);
            EnableWindow(g_cells[r][c], !isOver);
        }
    }

    string score = "X: " + to_string(FiveBoard::count_sequences(board, 'X')) +
                   "   O: " + to_string(FiveBoard::count_sequences(board, 'O'));

    if (isOver) {
        string msg = g_game->get_status_message() + "\n" + score;
        SetWindowTextA(g_statusText, msg.c_str());
        MessageBoxA(hwnd, msg.c_str(), "Game Over", MB_OK);
    }
    else {
        const bgf::Player<char>& p = g_game->get_current_player();
        string turn = "Turn: " + p.get_name() + " (" + p.get_symbol() + ")  |  " + score;
        SetWindowTextA(g_statusText, turn.c_str());
    }
}

void StartGame(HWND hwnd, bool vsAI) {
    auto board = make_shared<FiveBoard>();
    auto p1 = make_shared<bgf::Player<char>>("Player X", 'X', bgf::PlayerType::HUMAN);

    shared_ptr<bgf::Player<char>> p2;
    if (vsAI)
        p2 = make_shared<FiveMinimaxPlayer>("Smart AI", 'O');
    else
        p2 = make_shared<bgf::Player<char>>("Player O", 'O', bgf::PlayerType::HUMAN);

    g_game = make_unique<bgf::GameEngine<char>>(board, array{ p1, p2 }, nullptr);
    UpdateScreen(hwnd);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_CREATE) {

        CreateWindowA("BUTTON", "New: Human vs AI", WS_VISIBLE | WS_CHILD,
            20, 15, 180, 35, hwnd, (HMENU)1, nullptr, nullptr);
        CreateWindowA("BUTTON", "New: 2 Players", WS_VISIBLE | WS_CHILD,
            220, 15, 180, 35, hwnd, (HMENU)2, nullptr, nullptr);

        g_statusText = CreateWindowA("STATIC", "", WS_VISIBLE | WS_CHILD | SS_CENTER,
            20, 60, 380, 25, hwnd, nullptr, nullptr, nullptr);

        g_bigFont = CreateFontA(36, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");

        for (int r = 0; r < 5; ++r) {
            for (int c = 0; c < 5; ++c) {
                int id = 100 + (r * 5 + c);
                g_cells[r][c] = CreateWindowA("BUTTON", " ", WS_VISIBLE | WS_CHILD,
                    20 + c * 76, 95 + r * 76, 72, 72,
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

        if (id >= 100 && id <= 124) {
            int row = (id - 100) / 5;
            int col = (id - 100) % 5;
            char sym = g_game->get_current_player().get_symbol();   

            if (g_game->submit_move(bgf::Move<char>(row, col, sym))) {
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
    wc.lpszClassName = "FiveWindow";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA("FiveWindow", "5x5 Tic-Tac-Toe",
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 440, 540,
        nullptr, nullptr, hInstance, nullptr);

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessageA(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}
