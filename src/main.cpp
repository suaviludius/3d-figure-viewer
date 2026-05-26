#define UNICODE
#define _UNICODE

#include <iostream>
#include <math.h>
#include "../include/paint.h"


#define N 4 // размер столбцов матриц
#define M_box 8 // количество точек в фигуре - параллелепипед
#define M_pyramid 4 // количество точек в фигуре
#define angle 0.0174

using namespace std;

struct quadrangle // структура грани четырехугольника (параллелепипеда)
{
    point P1;
    point P2;
    point P3;
    point P4;
    double mid_z; // Среднее значение z
    COLORREF clr;
};

struct triangle // структура грани пирамиды
{
    point P1;
    point P2;
    point P3;
    double mid_z; // Среднее значение z
    COLORREF clr;
};

void matrix_box(double fig[M_box][N], double mass[N][N]); // Перевод в кабинетную проекцию
void matrix_pyramid(double fig[M_pyramid][N], double mass[N][N]); // Перевод в кабинетную проекцию
void FIGURE_box_line(quadrangle* figure, int x, COLORREF cvet); // Рисовка граней фигуры
void FIGURE_box_save(quadrangle* figure, int x); // Сохранение рисовки
void FIGURE_pyramid_line(triangle* figure, int x, COLORREF cvet); // Рисовка граней фигуры
void FIGURE_pyramid_save(triangle* figure, int x); // Сохранение рисовки
void scale(double fig[M_box][N], double);
void rotateX(double fig[M_box][N], double);
void rotateY(double fig[M_box][N], double);
void rotateZ(double fig[M_box][N], double);
void move(double fig[M_box][N], int = 0, int = 0, int = 0);
void scale_pyramid(double fig[M_pyramid][N], double);
void rotateX_pyramid(double fig[M_pyramid][N], double);
void rotateY_pyramid(double fig[M_pyramid][N], double);
void rotateZ_pyramid(double fig[M_pyramid][N], double);
void move_pyramid(double fig[M_pyramid][N], int = 0, int = 0, int = 0);

LRESULT CALLBACK WndProc(HWND hWnd, UINT messg, WPARAM wParam, LPARAM lParam); // Создаём прототип функции окна, которая будет определена ниже
wchar_t szProgName[] = L"PolyhedronViewer"; // объявляем строку-имя программы (класс окна)
double kabinet[N][N] = { {1, 0, 0, 0},
{0, 1, 0, 0},
{(sqrt(2) / 4), (sqrt(2) / 4), 0, 0},
{0, 0, 0, 1} }; // кабинетная проекция
double box[M_box][N] = { {100, 80, 200, 1}, // левый низ близ
{150, 40, 200, 1}, // левый верх близ
{250, 40, 200, 1}, // правый верх близ
{200, 80, 200, 1}, // правый низ близ
{100, 80, 300, 1}, // левый низ дал
{150, 40, 300, 1}, // левый верх дал
{250, 40, 300, 1}, // правый верх дал
{200, 80, 300, 1}
}; // правый низ дал
double pyramid[M_pyramid][N] = { {500, 100, 250, 1}, // левый низ близ
    {580, 100, 250, 1}, // правый низ близ
    {540, 100, 200, 1}, // центр низ дал
    {540, 40, 200, 1} }; // вершина
point light{ 1.0f, -1000.0f, 1.0f }; // Источник света
double COPY_box[M_box][N]; // Копия, даже лучше оригинала (хранит все значения координат)
double LILFIGURE_box[4][2]; //
quadrangle FIGURE_box[6]; // Структура для каждой из сторон фигуры
double COPY_pyramid[M_pyramid][N]; // Копия, даже лучше оригинала
double LILFIGURE_pyramid[3][2];
triangle FIGURE_pyramid[4]; // Структура для каждой из сторон фигуры
int kontur = 0; // Флаг заливки контура
int figur = 0; //
int choice = 1;

int WINAPI WinMain(HINSTANCE _In_ hInstance, HINSTANCE _In_opt_ hPrevInstance,
    _In_ LPSTR lpCmdLine, _In_ int nCmdShow)
{
    HWND hWnd;
    MSG lpMsg;
    WNDCLASSEXW w; //создаём экземпляр структуры WNDCLASSEX (Unicode версия)
    // И начинаем её заполнять
    w.cbSize = sizeof(WNDCLASSEXW);
    w.lpszClassName = szProgName; //имя программы - объявлено выше
    w.hInstance = hInstance; //идентификатор текущего приложения
    w.lpfnWndProc = WndProc; //указатель на функцию окна
    w.hCursor = LoadCursor(NULL, IDC_ARROW); //загружаем курсор
    w.hIcon = 0; //иконки у нас не будет пока
    w.lpszMenuName = 0; //и меню пока не будет
    w.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH); //цвет фона окна
    w.style = CS_HREDRAW | CS_VREDRAW; //стиль - перекрывающееся по х и по у
    w.cbClsExtra = 0;
    w.cbWndExtra = 0;
    w.hIconSm = 0;
    //Если не удалось зарегистрировать класс окна - выходим
    if (!RegisterClassExW(&w))
    {
        return 0;
    }
    //Создадим окно в памяти, заполнив аргументы CreateWindow
    hWnd = CreateWindowW(szProgName, //Имя класса
        L"Курсовая работа", //Заголовок окна (Unicode)
        WS_OVERLAPPEDWINDOW, //Стиль окна - перекрывающееся
        100, //положение окна на экране по х
        100, //положение по у
        900, //ширина
        620, //высота
        (HWND)NULL, //идентификатор родительского окна
        (HMENU)NULL, //идентификатор меню
        hInstance, //идентификатор экземпляра программы
        NULL);
    ShowWindow(hWnd, nCmdShow); // Выводим окно из памяти на экран
    UpdateWindow(hWnd); // Обновим содержимое окна
    //Цикл обработки сообщений
    while (GetMessageW(&lpMsg, NULL, 0, 0)) // Получаем сообщение из очереди
    {
        TranslateMessage(&lpMsg); // Преобразует сообщения клавиш в символы
        DispatchMessageW(&lpMsg); // Передаёт сообщение соответствующей функции окна
    }
    return(lpMsg.wParam);
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT messg, WPARAM wParam, LPARAM lParam) // Функция окна
{
    HDC hdc, hCmpDC; //создаём контекст устройства
    PAINTSTRUCT ps; //создаём экземпляр структуры графического вывода
    RECT Rect; // описывает ширину, высоту и расположения прямоугольника
    //Цикл обработки сообщений
    switch (messg)
    {
    case WM_PAINT: // сообщение рисования
        GetClientRect(hWnd, &Rect); // Получает координаты клиентской области окна
        hdc = BeginPaint(hWnd, &ps);
        //....................................................................................
        // Закраска фоновым цветом
        LOGBRUSH br;
        br.lbStyle = BS_SOLID; // Сплошная линия
        br.lbColor = 0xEECCCC;
        HBRUSH brush;
        brush = CreateBrushIndirect(&br);
        FillRect(hdc, &Rect, brush);
        DeleteObject(brush);
        // Здесь рисуем на контексте hdc
        SetBkMode(hdc, TRANSPARENT); // Прозрачный фон для текста
        TextOutW(hdc, 10, 495, L"Вариант: 18", 11);
        TextOutW(hdc, 10, 510, L"Фигуры: Параллелепипед и треугольная пирамида", 45);
        TextOutW(hdc, 10, 525, L"Алгоритм закраски: заливка области с затравкой", 46);
        TextOutW(hdc, 10, 540, L"Алгоритм построения тени: построение \"на землю\" (источник света в бесконечности)", 80);
        TextOutW(hdc, 10, 555, L"Алгоритм удаления невидимых линий: алгоритм \"Художника\"", 55);
        Rectangle(hdc, 10, 10, 870, 490); //аргументы - это коордианты левого верхнего и правого нижнего углов
        //....................................................................................
        for (int i = 0; i < M_box; i++)
        {
            for (int j = 0; j < N; j++)
            {
                COPY_box[i][j] = box[i][j];
            }
        }
        for (int i = 0; i < M_pyramid; i++)
        {
            for (int j = 0; j < N; j++)
            {
                COPY_pyramid[i][j] = pyramid[i][j];
            }
        }
        matrix_box(COPY_box, kabinet);
        matrix_pyramid(COPY_pyramid, kabinet);
        // .....................................................................................
        // ................................ Параллелепипед .....................................
        // .....................................................................................
        FIGURE_box_line(&FIGURE_box[0], 3210, rgbBlue);
        FIGURE_box_line(&FIGURE_box[1], 4567, rgbYellow);
        FIGURE_box_line(&FIGURE_box[2], 4510, rgbOlive);
        FIGURE_box_line(&FIGURE_box[3], 2376, rgbRed);
        FIGURE_box_line(&FIGURE_box[4], 1265, rgbMagenta);
        FIGURE_box_line(&FIGURE_box[5], 4037, rgbCyan);
        // Алгоритм художника
        for (int q = 0; q < 6; q++)
        {
            FIGURE_box[q].mid_z = (FIGURE_box[q].P1.z + FIGURE_box[q].P2.z
                + FIGURE_box[q].P3.z + FIGURE_box[q].P4.z) / 4; // Считаем mid_z для каждой вершины
        }
        for (int q = 0; q < 5; q++) // По среднему значению вычисляем, какие стороны будут отрисованы раньше
        {
            for (int v = 0; v < 5 - q; v++)
            {
                if (FIGURE_box[v].mid_z > FIGURE_box[v + 1].mid_z)
                {
                    quadrangle TMP = FIGURE_box[v];
                    FIGURE_box[v] = FIGURE_box[v + 1];
                    FIGURE_box[v + 1] = TMP;
                }
            }
        }
        for (int q = 0; q < 6; q++) // Раскраска
        {
            LILFIGURE_box[0][0] = FIGURE_box[q].P1.x;
            LILFIGURE_box[0][1] = FIGURE_box[q].P1.y;
            LILFIGURE_box[1][0] = FIGURE_box[q].P2.x;
            LILFIGURE_box[1][1] = FIGURE_box[q].P2.y;
            LILFIGURE_box[2][0] = FIGURE_box[q].P3.x;
            LILFIGURE_box[2][1] = FIGURE_box[q].P3.y;
            LILFIGURE_box[3][0] = FIGURE_box[q].P4.x;
            LILFIGURE_box[3][1] = FIGURE_box[q].P4.y;
            if (figur == 1) // Раскрашивание сторон фигуры
            {
                Line(hdc, LILFIGURE_box[0][0], LILFIGURE_box[0][1],
                    LILFIGURE_box[1][0], LILFIGURE_box[1][1], rgbBorder);
                Line(hdc, LILFIGURE_box[1][0], LILFIGURE_box[1][1],
                    LILFIGURE_box[2][0], LILFIGURE_box[2][1], rgbBorder);
                Line(hdc, LILFIGURE_box[2][0], LILFIGURE_box[2][1],
                    LILFIGURE_box[3][0], LILFIGURE_box[3][1], rgbBorder);
                Line(hdc, LILFIGURE_box[3][0], LILFIGURE_box[3][1],
                    LILFIGURE_box[0][0], LILFIGURE_box[0][1], rgbBorder);
                if (choice == 1) // Алгоритмы закрвшивания сторон
                {
                    COLOR_box(hdc, LILFIGURE_box, FIGURE_box[q].clr);
                }
                else
                {
                    ZATRAVKA_box(hdc, LILFIGURE_box, FIGURE_box[q].clr);
                }
            }
            if (kontur == 1) // Определяем цвет выделения контура
            {
                Line(hdc, LILFIGURE_box[0][0], LILFIGURE_box[0][1],
                    LILFIGURE_box[1][0], LILFIGURE_box[1][1]);
                Line(hdc, LILFIGURE_box[1][0], LILFIGURE_box[1][1],
                    LILFIGURE_box[2][0], LILFIGURE_box[2][1]);
                Line(hdc, LILFIGURE_box[2][0], LILFIGURE_box[2][1],
                    LILFIGURE_box[3][0], LILFIGURE_box[3][1]);
                Line(hdc, LILFIGURE_box[3][0], LILFIGURE_box[3][1],
                    LILFIGURE_box[0][0], LILFIGURE_box[0][1]);
            }
            else
            {
                Line(hdc, LILFIGURE_box[0][0], LILFIGURE_box[0][1],
                    LILFIGURE_box[1][0], LILFIGURE_box[1][1], FIGURE_box[q].clr);
                Line(hdc, LILFIGURE_box[1][0], LILFIGURE_box[1][1],
                    LILFIGURE_box[2][0], LILFIGURE_box[2][1], FIGURE_box[q].clr);
                Line(hdc, LILFIGURE_box[2][0], LILFIGURE_box[2][1],
                    LILFIGURE_box[3][0], LILFIGURE_box[3][1], FIGURE_box[q].clr);
                Line(hdc, LILFIGURE_box[3][0], LILFIGURE_box[3][1],
                    LILFIGURE_box[0][0], LILFIGURE_box[0][1], FIGURE_box[q].clr);
            }
        }
        for (int i = 0; i < M_box; i++) // Отбрасываем тень
        {
            COPY_box[i][0] -= light.x * (COPY_box[i][1] / light.y);
            COPY_box[i][2] = box[i][2] - light.z * (COPY_box[i][1] / light.y);
            COPY_box[i][1] = 0.90f * 400 + COPY_box[i][2] * 0.1f;
        }
        // Сохраняем проделанный результат
        FIGURE_box_save(&FIGURE_box[0], 3210);
        FIGURE_box_save(&FIGURE_box[1], 4567);
        FIGURE_box_save(&FIGURE_box[2], 4510);
        FIGURE_box_save(&FIGURE_box[3], 2376);
        FIGURE_box_save(&FIGURE_box[4], 1265);
        FIGURE_box_save(&FIGURE_box[5], 4037);
        for (int q = 0; q < 6; q++) // Отрисовка тени
        {
            LILFIGURE_box[0][0] = FIGURE_box[q].P1.x;
            LILFIGURE_box[0][1] = FIGURE_box[q].P1.y;
            LILFIGURE_box[1][0] = FIGURE_box[q].P2.x;
            LILFIGURE_box[1][1] = FIGURE_box[q].P2.y;
            LILFIGURE_box[2][0] = FIGURE_box[q].P3.x;
            LILFIGURE_box[2][1] = FIGURE_box[q].P3.y;
            LILFIGURE_box[3][0] = FIGURE_box[q].P4.x;
            LILFIGURE_box[3][1] = FIGURE_box[q].P4.y;
            if (choice == 1)
            {
                COLOR_box(hdc, LILFIGURE_box);
            }
            else
            {
                ZATRAVKA_box(hdc, LILFIGURE_box, rgbBlack);
            }
            Line(hdc, LILFIGURE_box[0][0], LILFIGURE_box[0][1],
                LILFIGURE_box[1][0], LILFIGURE_box[1][1]);
            Line(hdc, LILFIGURE_box[1][0], LILFIGURE_box[1][1],
                LILFIGURE_box[2][0], LILFIGURE_box[2][1]);
            Line(hdc, LILFIGURE_box[2][0], LILFIGURE_box[2][1],
                LILFIGURE_box[3][0], LILFIGURE_box[3][1]);
            Line(hdc, LILFIGURE_box[3][0], LILFIGURE_box[3][1],
                LILFIGURE_box[0][0], LILFIGURE_box[0][1]);
        }
        // .....................................................................................
        // .................................... Пирамида .......................................
        // .....................................................................................
        FIGURE_pyramid_line(&FIGURE_pyramid[0], 210, rgbBlue);
        FIGURE_pyramid_line(&FIGURE_pyramid[1], 132, rgbYellow);
        FIGURE_pyramid_line(&FIGURE_pyramid[2], 230, rgbOlive);
        FIGURE_pyramid_line(&FIGURE_pyramid[3], 130, rgbRed);
        for (int q = 0; q < 4; q++) // Алгоритм художника
        {
            FIGURE_pyramid[q].mid_z = (FIGURE_pyramid[q].P1.z
                + FIGURE_pyramid[q].P2.z + FIGURE_pyramid[q].P3.z) / 3;
        }

        for (int q = 0; q < 3; q++) // По среднему значению вычисляем, какие стороны будут отрисованы раньше
        {
            for (int v = 0; v < 3 - q; v++)
            {
                if (FIGURE_pyramid[v].mid_z > FIGURE_pyramid[v + 1].mid_z)
                {
                    triangle TMP_pyramid = FIGURE_pyramid[v];
                    FIGURE_pyramid[v] = FIGURE_pyramid[v + 1];
                    FIGURE_pyramid[v + 1] = TMP_pyramid;
                }
            }
        }
        for (int q = 0; q < 4; q++)// Отрисовка фигуры
        {
            LILFIGURE_pyramid[0][0] = FIGURE_pyramid[q].P1.x;
            LILFIGURE_pyramid[0][1] = FIGURE_pyramid[q].P1.y;
            LILFIGURE_pyramid[1][0] = FIGURE_pyramid[q].P2.x;
            LILFIGURE_pyramid[1][1] = FIGURE_pyramid[q].P2.y;
            LILFIGURE_pyramid[2][0] = FIGURE_pyramid[q].P3.x;
            LILFIGURE_pyramid[2][1] = FIGURE_pyramid[q].P3.y;
            if (figur == 1)
            {
                Line(hdc, LILFIGURE_pyramid[0][0],
                    LILFIGURE_pyramid[0][1], LILFIGURE_pyramid[1][0], LILFIGURE_pyramid[1][1],
                    rgbBorder);
                Line(hdc, LILFIGURE_pyramid[1][0],
                    LILFIGURE_pyramid[1][1], LILFIGURE_pyramid[2][0], LILFIGURE_pyramid[2][1],
                    rgbBorder);
                Line(hdc, LILFIGURE_pyramid[2][0],
                    LILFIGURE_pyramid[2][1], LILFIGURE_pyramid[0][0], LILFIGURE_pyramid[0][1],
                    rgbBorder);
                if (choice == 1)
                {
                    COLOR_triangle(hdc, LILFIGURE_pyramid, FIGURE_pyramid[q].clr);
                }
                else
                {
                    ZATRAVKA_triangle(hdc, LILFIGURE_pyramid, FIGURE_pyramid[q].clr);
                }
            }
            if (kontur == 1) // Определяем цвет выделения контура
            {
                Line(hdc, LILFIGURE_pyramid[0][0],
                    LILFIGURE_pyramid[0][1], LILFIGURE_pyramid[1][0], LILFIGURE_pyramid[1][1]);
                Line(hdc, LILFIGURE_pyramid[1][0],
                    LILFIGURE_pyramid[1][1], LILFIGURE_pyramid[2][0], LILFIGURE_pyramid[2][1]);
                Line(hdc, LILFIGURE_pyramid[2][0],
                    LILFIGURE_pyramid[2][1], LILFIGURE_pyramid[0][0], LILFIGURE_pyramid[0][1]);
            }
            else
            {
                Line(hdc, LILFIGURE_pyramid[0][0],
                    LILFIGURE_pyramid[0][1], LILFIGURE_pyramid[1][0], LILFIGURE_pyramid[1][1],
                    FIGURE_pyramid[q].clr);
                Line(hdc, LILFIGURE_pyramid[1][0],
                    LILFIGURE_pyramid[1][1], LILFIGURE_pyramid[2][0], LILFIGURE_pyramid[2][1],
                    FIGURE_pyramid[q].clr);
                Line(hdc, LILFIGURE_pyramid[2][0],
                    LILFIGURE_pyramid[2][1], LILFIGURE_pyramid[0][0], LILFIGURE_pyramid[0][1],
                    FIGURE_pyramid[q].clr);
            }
        }
        for (int i = 0; i < M_pyramid; i++)
        {
            COPY_pyramid[i][0] -= light.x * (COPY_pyramid[i][1] / light.y);
            COPY_pyramid[i][2] = pyramid[i][2] - light.z * (COPY_pyramid[i][1]
                / light.y);
            COPY_pyramid[i][1] = 0.90f * 400 + COPY_pyramid[i][2] * 0.1f;
        }
        // Сохраняем проделанный результат
        FIGURE_pyramid_save(&FIGURE_pyramid[0], 210);
        FIGURE_pyramid_save(&FIGURE_pyramid[1], 132);
        FIGURE_pyramid_save(&FIGURE_pyramid[2], 230);
        FIGURE_pyramid_save(&FIGURE_pyramid[3], 130);
        for (int q = 0; q < 4; q++) // Отрисовка тени
        {
            LILFIGURE_pyramid[0][0] = FIGURE_pyramid[q].P1.x;
            LILFIGURE_pyramid[0][1] = FIGURE_pyramid[q].P1.y;
            LILFIGURE_pyramid[1][0] = FIGURE_pyramid[q].P2.x;
            LILFIGURE_pyramid[1][1] = FIGURE_pyramid[q].P2.y;
            LILFIGURE_pyramid[2][0] = FIGURE_pyramid[q].P3.x;
            LILFIGURE_pyramid[2][1] = FIGURE_pyramid[q].P3.y;
            if (choice == 1)
            {
                COLOR_triangle(hdc, LILFIGURE_pyramid);
            }
            else
            {
                ZATRAVKA_triangle(hdc, LILFIGURE_pyramid, rgbBlack);
            }
            Line(hdc, LILFIGURE_pyramid[0][0], LILFIGURE_pyramid[0][1],
                LILFIGURE_pyramid[1][0], LILFIGURE_pyramid[1][1]);
            Line(hdc, LILFIGURE_pyramid[1][0], LILFIGURE_pyramid[1][1],
                LILFIGURE_pyramid[2][0], LILFIGURE_pyramid[2][1]);
            Line(hdc, LILFIGURE_pyramid[2][0], LILFIGURE_pyramid[2][1],
                LILFIGURE_pyramid[0][0], LILFIGURE_pyramid[0][1]);
        }
        // Конец
        // Копируем изображение из теневого контекста на экран
        SetStretchBltMode(hdc, COLORONCOLOR);
        ValidateRect(hWnd, NULL); // Обновляем окно
        EndPaint(hWnd, &ps); // Заканчиваем рисовать
        break;
    case WM_KEYDOWN: // Обработка нажатия клавиши
        hdc = BeginPaint(hWnd, &ps); // начинаем рисовать
        switch (wParam)
        {
        case VK_LEFT: // Обрабатывает клавишу . (по оси x)
            move(box, -5);
            move_pyramid(pyramid, -5);
            InvalidateRect(hWnd, NULL, TRUE);
            break;
        case VK_RIGHT: // Обрабатывает клавишу →. (по оси x)
            move(box, 5);
            move_pyramid(pyramid, 5);
            InvalidateRect(hWnd, NULL, TRUE);
            break;
        case VK_UP: // Обрабатывает клавишу ↑. (по оси y)
            move(box, 0, -5);
            move_pyramid(pyramid, 0, -5);
            InvalidateRect(hWnd, NULL, TRUE);
            break;
        case VK_DOWN: // Обрабатывает клавишу ↓. (по оси y)
            move(box, 0, 5);
            move_pyramid(pyramid, 0, 5);
            InvalidateRect(hWnd, NULL, TRUE);
            break;
        case 0xbf: // Обрабатывает клавишу ?. (по оси z)
            move(box, 0, 0, 5);
            move_pyramid(pyramid, 0, 0, 5);
            scale(box, 1.005);
            scale_pyramid(pyramid, 1.005);
            InvalidateRect(hWnd, NULL, TRUE);
            break;
        case 0xde: // Обрабатывает клавишу ". (по оси z)
            move(box, 0, 0, -5);
            move_pyramid(pyramid, 0, 0, -5);
            scale(box, 0.995);
            scale_pyramid(pyramid, 0.995);
            InvalidateRect(hWnd, NULL, TRUE);
            break;
        case 0xbd: // Обрабатывает клавишу -. (уменьшение)
            scale(box, 0.9);
            scale_pyramid(pyramid, 0.9);
            InvalidateRect(hWnd, NULL, TRUE);
            break;
        case 0xbb: // Обрабатывает клавишу +. (увеличение)
            scale(box, 1.1);
            scale_pyramid(pyramid, 1.1);
            InvalidateRect(hWnd, NULL, TRUE);
            break;
        case 0x58: // Обрабатывает клавишу X. (поворот х)
            rotateX(box, angle);
            rotateX_pyramid(pyramid, angle);
            InvalidateRect(hWnd, NULL, TRUE);
            break;
        case 0x59: // Обрабатывает клавишу Y. (поворот y)
            rotateY(box, angle);
            rotateY_pyramid(pyramid, angle);
            InvalidateRect(hWnd, NULL, TRUE);
            break;
        case 0x5A: // Обрабатывает клавишу Z. (поворот z)
            rotateZ(box, angle);
            rotateZ_pyramid(pyramid, angle);
            InvalidateRect(hWnd, NULL, TRUE);
            break;
        case VK_SPACE: // Обрабатывает клавиша пробел. (цвет границ)
            if (kontur == 0)
            {
                kontur = 1;
            }
            else
            {
                kontur = 0;
            }
            InvalidateRect(hWnd, NULL, TRUE);
            break;

        case 0x50: // Обрабатывает P (paint)
            if (figur == 0)
            {
                figur = 1;
            }
            else
            {
                figur = 0;
            }
            InvalidateRect(hWnd, NULL, TRUE);
            break;
        case 0x43: // Обрабатывает C (алгоритм закраски)
            if (choice == 0)
            {
                choice = 1;
            }
            else
            {
                choice = 0;
            }
            InvalidateRect(hWnd, NULL, TRUE);
            default:
            break;
        }
        EndPaint(hWnd, &ps); // Заканчиваем рисовать
        break;
    case WM_DESTROY: // сообщение выхода - разрушение окна
        PostQuitMessage(0); // Посылаем сообщение выхода с кодом 0 - нормальное завершение
        break;
    default:
        return(DefWindowProc(hWnd, messg, wParam, lParam)); //освобождаем очередь приложения от нераспознаных
    }
    return 0;
}

void matrix_box(double fig[M_box][N], double mass[N][N])
{
    double res[M_box][N] = { 0,0,0,0 };
    for (int k = 0; k < M_box; k++)
    {
        for (int i = 0; i < N; i++)
        {
            for (int j = 0; j < N; j++)
            {
                res[k][i] += fig[k][j] * mass[j][i];
            }
        }
    }
    for (int k = 0; k < M_box; k++)
    {
        for (int i = 0; i < N; i++)
        {
            fig[k][i] = res[k][i];
        }
    }
}

void matrix_pyramid(double fig[M_pyramid][N], double mass[N][N])
{
    double res[M_pyramid][N] = { 0,0,0,0 };
    for (int k = 0; k < M_pyramid; k++)
    {
        for (int i = 0; i < N; i++)
        {
            for (int j = 0; j < N; j++)
            {
                res[k][i] += fig[k][j] * mass[j][i];
            }
        }
    }
    for (int k = 0; k < M_pyramid; k++)
    {
        for (int i = 0; i < 3; i++)
        {
            fig[k][i] = res[k][i];
        }
    }
}

double aver_prism(double fig[M_box][N], int cnt)
{
    double average = 0;
    for (int i = 0; i < 4; i++)
    {
        average += fig[i][cnt];
    }
    return average / 4;
}

double aver_pyramid(double fig[M_pyramid][N], int cnt)
{
    double average = 0;
    for (int i = 0; i < 3; i++)
    {
        average += fig[i][cnt];
    }
    return average / 3;
}

void move(double fig[M_box][N], int dx, int dy, int dz)
{
    double mover[N][N] = { {1, 0, 0, 0},
        {0, 1, 0, 0},
        {0, 0, 1, 0},
        {dx, dy, dz, 1} };
    matrix_box(fig, mover);
}

void move_pyramid(double fig[M_pyramid][N], int dx, int dy, int dz)
{
    double mover[N][N] = { {1, 0, 0, 0},
        {0, 1, 0, 0},
        {0, 0, 1, 0},
        {dx, dy, dz, 1} };
    matrix_pyramid(fig, mover);
}

void rotateX(double fig[M_box][N], double angl)
{
    double y = 0, z = 0;
    y = aver_prism(fig, 1);
    z = aver_prism(fig, 2);
    double Angle[N][N] = { {1, 0, 0, 0},
        {0, cos(angl), sin(angl), 0},
        {0, -sin(angl), cos(angl), 0},
        {0, y * (1 - cos(angl)) + z * sin(angl), z * (1 - cos(angl)) - y * sin(angl), 1} };
    matrix_box(fig, Angle);
}

void rotateX_pyramid(double fig[M_pyramid][N], double angl)
{
    double y = 0, z = 0;
    y = aver_pyramid(fig, 1);
    z = aver_pyramid(fig, 2);
    double Angle[N][N] = { {1, 0, 0, 0},
        {0, cos(angl), sin(angl), 0},
        {0, -sin(angl), cos(angl), 0},
        {0, y * (1 - cos(angl)) + z * sin(angl), z * (1 - cos(angl)) - y * sin(angl), 1} };
    matrix_pyramid(fig, Angle);
}

void rotateY(double fig[M_box][N], double angl)
{
    double x = 0, z = 0;
    x = aver_prism(fig, 0);
    z = aver_prism(fig, 2);
    double Angle[N][N] = { {cos(angl), 0, -sin(angl), 0},
        {0, 1, 0, 0},
        {sin(angl), 0, cos(angl), 0},
        {x * (1 - cos(angl)) - z * sin(angl), 0, z * (1 - cos(angl)) + x * sin(angl), 1} };
    matrix_box(fig, Angle);
}

void rotateY_pyramid(double fig[M_pyramid][N], double angl)
{
    double x = 0, z = 0;
    x = aver_pyramid(fig, 0);
    z = aver_pyramid(fig, 2);
    double Angle[N][N] = { {cos(angl), 0, -sin(angl), 0},
        {0, 1, 0, 0},
        {sin(angl), 0, cos(angl), 0},
        {x * (1 - cos(angl)) - z * sin(angl), 0, z * (1 - cos(angl)) + x * sin(angl), 1} };
    matrix_pyramid(fig, Angle);
}

void rotateZ(double fig[M_box][N], double angl)
{
    double x = 0, y = 0;
    x = aver_prism(fig, 0);
    y = aver_prism(fig, 1);
    double Angle[N][N] = { {cos(angl), sin(angl), 0, 0},
        {-sin(angl), cos(angl), 0, 0},
        {0, 0, 1, 0},
        {x * (1 - cos(angl)) + y * sin(angl), y * (1 - cos(angl)) - x * sin(angl), 0, 1} };
    matrix_box(fig, Angle);
}

void rotateZ_pyramid(double fig[M_pyramid][N], double angl)
{
    double x = 0, y = 0;
    x = aver_pyramid(fig, 0);
    y = aver_pyramid(fig, 1);
    double Angle[N][N] = { {cos(angl), sin(angl), 0, 0},
        {-sin(angl), cos(angl), 0, 0},
        {0, 0, 1, 0},
        {x * (1 - cos(angl)) + y * sin(angl), y * (1 - cos(angl)) - x * sin(angl), 0, 1} };
    matrix_pyramid(fig, Angle);
}

void scale(double fig[M_box][N], double S)
{
    double x = 0, y = 0, z = 0;
    x = aver_prism(fig, 0);
    y = aver_prism(fig, 1);
    z = aver_prism(fig, 2);
    double Sx_Sy[N][N] = { {S,0,0,0},
        {0,S,0,0},
        {0,0,S,0},
        {x * (1 - S),y * (1 - S),z * (1 - S),1} };
    matrix_box(fig, Sx_Sy);
}

void scale_pyramid(double fig[M_pyramid][N], double S)
{
    double x = 0, y = 0, z = 0;
    x = aver_pyramid(fig, 0);
    y = aver_pyramid(fig, 1);
    z = aver_pyramid(fig, 2);
    double Sx_Sy[N][N] = { {S,0,0,0},
        {0,S,0,0},
        {0,0,S,0},
        {x * (1 - S),y * (1 - S),z * (1 - S),1} };
    matrix_pyramid(fig, Sx_Sy);
}

void FIGURE_box_line(quadrangle *figure, int x, COLORREF cvet)
{
    int number = 0;
    for (; x > 0; x = (x / 10)) {
        int i = x % 10;
        switch (number++) {
        case 0:
            figure->P1.x = COPY_box[i][0];
            figure->P1.y = COPY_box[i][1];
            figure->P1.z = box[i][2];
            break;
        case 1:
            figure->P2.x = COPY_box[i][0];
            figure->P2.y = COPY_box[i][1];
            figure->P2.z = box[i][2];
            break;
        case 2:
            figure->P3.x = COPY_box[i][0];
            figure->P3.y = COPY_box[i][1];
            figure->P3.z = box[i][2];
            break;
        case 3:
            figure->P4.x = COPY_box[i][0];
            figure->P4.y = COPY_box[i][1];
            figure->P4.z = box[i][2];
            break;
        default:
            break;
        }
    }
    figure->clr = cvet;
}

void FIGURE_box_save(quadrangle* figure, int x) {
    int number = 0;
    for (; x > 0; x = (x / 10)) {
        int i = x % 10;
        switch (number++) {
        case 0:
            figure->P1.x = COPY_box[i][0];
            figure->P1.y = COPY_box[i][1];
            break;
        case 1:
            figure->P2.x = COPY_box[i][0];
            figure->P2.y = COPY_box[i][1];
            break;
        case 2:
            figure->P3.x = COPY_box[i][0];
            figure->P3.y = COPY_box[i][1];
            break;
        case 3:
            figure->P4.x = COPY_box[i][0];
            figure->P4.y = COPY_box[i][1];
            break;
        default:
            break;
        }
    }
}

void FIGURE_pyramid_line(triangle* figure, int x, COLORREF cvet) {
    int number = 0;
    for (; x > 0; x = (x / 10)) {
        int i = x % 10;
        switch (number++) {
        case 0:
            figure->P1.x = COPY_pyramid[i][0];
            figure->P1.y = COPY_pyramid[i][1];
            figure->P1.z = pyramid[i][2];
            break;
        case 1:
            figure->P2.x = COPY_pyramid[i][0];
            figure->P2.y = COPY_pyramid[i][1];
            figure->P2.z = pyramid[i][2];
            break;
        case 2:
            figure->P3.x = COPY_pyramid[i][0];
            figure->P3.y = COPY_pyramid[i][1];
            figure->P3.z = pyramid[i][2];
            break;
        default:
            break;
        }
    }
    figure->clr = cvet;
}

void FIGURE_pyramid_save(triangle* figure, int x) {
    int number = 0;
    for (; x > 0; x = (x / 10)) {
        int i = x % 10;
        switch (number++) {
        case 0:
            figure->P1.x = COPY_pyramid[i][0];
            figure->P1.y = COPY_pyramid[i][1];
            break;
        case 1:
            figure->P2.x = COPY_pyramid[i][0];
            figure->P2.y = COPY_pyramid[i][1];
            break;
        case 2:
            figure->P3.x = COPY_pyramid[i][0];
            figure->P3.y = COPY_pyramid[i][1];
            break;
        default:
            break;
        }
    }
}
