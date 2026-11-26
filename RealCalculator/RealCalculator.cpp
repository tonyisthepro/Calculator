#include <windows.h>
#include <string>
#include <sstream>

#define ID_DISPLAY   100
#define ID_BTN_0     200
#define ID_BTN_1     201
#define ID_BTN_2     202
#define ID_BTN_3     203
#define ID_BTN_4     204
#define ID_BTN_5     205
#define ID_BTN_6     206
#define ID_BTN_7     207
#define ID_BTN_8     208
#define ID_BTN_9     209
#define ID_BTN_PLUS  210
#define ID_BTN_MINUS 211
#define ID_BTN_MUL   212
#define ID_BTN_DIV   213
#define ID_BTN_EQ    214
#define ID_BTN_CLEAR 215
#define ID_BTN_DOT   216

HWND hDisplay;
std::string current = "0";
std::string previous;
char operation = 0;
bool newNumber = true;

void UpdateDisplay() {
    SetWindowTextA(hDisplay, current.c_str());
}

void AppendDigit(char digit) {
    if (newNumber) {
        current = digit;
        newNumber = false;
    }
    else {
        if (current == "0") current = digit;
        else current += digit;
    }
    UpdateDisplay();
}

void SetOperation(char op) {
    previous = current;
    operation = op;
    newNumber = true;
}

void Calculate() {
    if (operation == 0) return;

    double a = std::stod(previous);
    double b = std::stod(current);
    double result = 0;

    switch (operation) {
    case '+': result = a + b; break;
    case '-': result = a - b; break;
    case '*': result = a * b; break;
    case '/':
        if (b == 0) {
            current = "Error";
            UpdateDisplay();
            operation = 0;
            newNumber = true;
            return;
        }
        result = a / b;
        break;
    }

    std::ostringstream oss;
    oss << result;
    current = oss.str();
    UpdateDisplay();
    operation = 0;
    newNumber = true;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        // the window
        hDisplay = CreateWindowA("EDIT", "0",
            WS_CHILD | WS_VISIBLE | ES_RIGHT | ES_READONLY,
            20, 20, 260, 40, hwnd, (HMENU)ID_DISPLAY, NULL, NULL);

        // buttons
        CreateWindowA("BUTTON", "7", WS_CHILD | WS_VISIBLE, 20, 80, 60, 50, hwnd, (HMENU)ID_BTN_7, NULL, NULL);
        CreateWindowA("BUTTON", "8", WS_CHILD | WS_VISIBLE, 90, 80, 60, 50, hwnd, (HMENU)ID_BTN_8, NULL, NULL);
        CreateWindowA("BUTTON", "9", WS_CHILD | WS_VISIBLE, 160, 80, 60, 50, hwnd, (HMENU)ID_BTN_9, NULL, NULL);
        CreateWindowA("BUTTON", "/", WS_CHILD | WS_VISIBLE, 230, 80, 50, 50, hwnd, (HMENU)ID_BTN_DIV, NULL, NULL);

        CreateWindowA("BUTTON", "4", WS_CHILD | WS_VISIBLE, 20, 140, 60, 50, hwnd, (HMENU)ID_BTN_4, NULL, NULL);
        CreateWindowA("BUTTON", "5", WS_CHILD | WS_VISIBLE, 90, 140, 60, 50, hwnd, (HMENU)ID_BTN_5, NULL, NULL);
        CreateWindowA("BUTTON", "6", WS_CHILD | WS_VISIBLE, 160, 140, 60, 50, hwnd, (HMENU)ID_BTN_6, NULL, NULL);
        CreateWindowA("BUTTON", "*", WS_CHILD | WS_VISIBLE, 230, 140, 50, 50, hwnd, (HMENU)ID_BTN_MUL, NULL, NULL);

        CreateWindowA("BUTTON", "1", WS_CHILD | WS_VISIBLE, 20, 200, 60, 50, hwnd, (HMENU)ID_BTN_1, NULL, NULL);
        CreateWindowA("BUTTON", "2", WS_CHILD | WS_VISIBLE, 90, 200, 60, 50, hwnd, (HMENU)ID_BTN_2, NULL, NULL);
        CreateWindowA("BUTTON", "3", WS_CHILD | WS_VISIBLE, 160, 200, 60, 50, hwnd, (HMENU)ID_BTN_3, NULL, NULL);
        CreateWindowA("BUTTON", "-", WS_CHILD | WS_VISIBLE, 230, 200, 50, 50, hwnd, (HMENU)ID_BTN_MINUS, NULL, NULL);

        CreateWindowA("BUTTON", "0", WS_CHILD | WS_VISIBLE, 20, 260, 60, 50, hwnd, (HMENU)ID_BTN_0, NULL, NULL);
        CreateWindowA("BUTTON", ".", WS_CHILD | WS_VISIBLE, 90, 260, 60, 50, hwnd, (HMENU)ID_BTN_DOT, NULL, NULL);
        CreateWindowA("BUTTON", "=", WS_CHILD | WS_VISIBLE, 160, 260, 60, 50, hwnd, (HMENU)ID_BTN_EQ, NULL, NULL);
        CreateWindowA("BUTTON", "+", WS_CHILD | WS_VISIBLE, 230, 260, 50, 50, hwnd, (HMENU)ID_BTN_PLUS, NULL, NULL);

        CreateWindowA("BUTTON", "C", WS_CHILD | WS_VISIBLE, 20, 320, 260, 40, hwnd, (HMENU)ID_BTN_CLEAR, NULL, NULL);
        break;
    }

    case WM_COMMAND: {
        int id = LOWORD(wParam);

        if (id >= ID_BTN_0 && id <= ID_BTN_9) {
            AppendDigit('0' + (id - ID_BTN_0));
        }
        else if (id == ID_BTN_DOT) {
            if (newNumber) {
                current = "0.";
                newNumber = false;
            }
            else if (current.find('.') == std::string::npos) {
                current += ".";
            }
            UpdateDisplay();
        }
        else if (id == ID_BTN_PLUS)  SetOperation('+');
        else if (id == ID_BTN_MINUS) SetOperation('-');
        else if (id == ID_BTN_MUL)   SetOperation('*');
        else if (id == ID_BTN_DIV)   SetOperation('/');
        else if (id == ID_BTN_EQ)    Calculate();
        else if (id == ID_BTN_CLEAR) {
            current = "0";
            previous.clear();
            operation = 0;
            newNumber = true;
            UpdateDisplay();
        }
        break;
    }

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

int WINAPI WinMain(
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPSTR lpCmdLine,
    _In_ int nCmdShow)
{
    WNDCLASSA wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "CalcClass";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA("CalcClass", "Calculator",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 310, 420,
        NULL, NULL, hInstance, NULL);

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}