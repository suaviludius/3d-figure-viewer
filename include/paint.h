#include <Windows.h>

#define Nn 2 // размер столбцов матриц
#define Mm 4 // количество точек в фигуре
#define Mm_pyr 3 // количество точек в фигуре

// Color constants.
const COLORREF rgbRed = 0x000000FF; // 1
const COLORREF rgbGreen = 0x0000FF00; // 2
const COLORREF rgbBlue = 0x00FF0000; // 3
const COLORREF rgbCyan = 0xFFFF00; // 4
const COLORREF rgbYellow = 0x00FFFF; // 5
const COLORREF rgbMagenta = 0xFF00FF; // 6
const COLORREF rgbOlive = 0x808000; // 7
const COLORREF rgbBlack = 0x00000000;
const COLORREF rgbWhite = 0x00FFFFFF;
const COLORREF rgbBorder = 0x323232;
void Line(HDC, int, int, int, int, COLORREF = rgbBlack);

struct point // структура точки
{
    double x = 0;
    double y = 0;
    double z = 0;
};

typedef struct EDGE // структура ребра
{
    double xIntersect;
    double dx, ymax;
    EDGE* next;
} AET, NET; // активные ребра / новая таблица ребер

void ZATRAVKA_box(HDC hdc, double hexagon[Mm][Nn], COLORREF clr = rgbBlack)
{
    point zatr{ 0,0 };
    float xc = 0;
    float yc = 0;
    for (int i = 0; i < Mm; i++)
    {
        xc += hexagon[i][0];
        yc += hexagon[i][1];
    }
    xc = xc / Mm;
    yc = yc / Mm;
    int y = 0;
    float left;
    float right;
    float up;
    float down;
    long int n = 1; // Счетчик кол-ва пикселей для хода в одну сторону
    int xc_left = n;
    int xc_right = 0;
    int yc_up = 0;
    int yc_down = n;
    // Змейка вокруг точки описывает квадрат
    // каждый счет ведется по схеме, вниз и влево - нечетное число квадратиков,
    // вверх и вправо - четное. Получается проверка точек по спирали от центра.
    int min_max = 0;
    int min_x_flag = 0;
    int min_y_flag = 0;
    int max_x_flag = 0;
    int max_y_flag = 0;
    float min_x = hexagon[0][0];
    float min_y = hexagon[0][1];
    float max_x = hexagon[0][0];
    float max_y = hexagon[0][1];
    for (int i = 1; i < Mm; i++)
    {
        if (min_x >= hexagon[i][0]) min_x = hexagon[i][0];
        if (min_y >= hexagon[i][1]) min_y = hexagon[i][1];
        if (max_x <= hexagon[i][0]) max_x = hexagon[i][0];
        if (max_y <= hexagon[i][1]) max_y = hexagon[i][1];
    }
    while (min_max < 4)
    {
        if ((xc < min_x) && (min_x_flag == 0)) {
            min_max++; min_x_flag++;
        }
        if ((yc < min_y) && (min_y_flag == 0)) {
            min_max++; min_y_flag++;
        }
        if ((xc > max_x) && (max_x_flag == 0)) {
            min_max++; max_x_flag++;
        }
        if ((yc > max_y) && (max_y_flag == 0)) {
            min_max++; max_y_flag++;
        }
        left = xc - 1;
        right = xc + 1;
        up = yc + 1;
        down = yc - 1;
        if (yc_down != 0) {
            yc = down; yc_down--;
        }
        else if (xc_left != 0) {
            xc = left; xc_left--;
        }
        else if (yc_up != 0) {
            yc = up; yc_up--;
        }
        else if (xc_right != 0) {
            xc = right; xc_right--;
        }
        if (yc_down == 0 && xc_left == 0 && yc_up == 0 && xc_right == 0 && (n % 2 == 1))
        {
            n = n + 1;
            yc_up = n;
            xc_right = n;
        }
        else if (yc_down == 0 && xc_left == 0 && yc_up == 0 && xc_right == 0 && (n % 2 == 0))
        {
            n = n + 1;
            yc_down = n;
            xc_left = n;
        }
        int a = (hexagon[0][0] - xc) * (hexagon[1][1] - hexagon[0][1]) - (hexagon[1][0] -
            hexagon[0][0]) * (hexagon[0][1] - yc);
        int b = (hexagon[1][0] - xc) * (hexagon[2][1] - hexagon[1][1]) - (hexagon[2][0] -
            hexagon[1][0]) * (hexagon[1][1] - yc);
        int c = (hexagon[2][0] - xc) * (hexagon[3][1] - hexagon[2][1]) - (hexagon[3][0] -
            hexagon[2][0]) * (hexagon[2][1] - yc);
        int d = (hexagon[3][0] - xc) * (hexagon[0][1] - hexagon[3][1]) - (hexagon[0][0] -
            hexagon[3][0]) * (hexagon[3][1] - yc);
        if ((a >= 0 && b >= 0 && c >= 0 && d >= 0) || (a <= 0 && b <= 0 && c <= 0 && d <= 0))
            // Границы под размер геометрической фигуры (треугольник)
            if (yc < 800 && yc > 0 && xc < 520 && xc > 0) // Границы под размер нарисованного прямоугольника (ректангл)
                SetPixel(hdc, xc, yc, clr);
    }
}

void ZATRAVKA_triangle(HDC hdc, double hexagon[Mm_pyr][Nn], COLORREF clr = rgbBlack)
{
    point zatr{ 0,0 };
    float xc = 0;
    float yc = 0;
    for (int i = 0; i < Mm_pyr; i++)
    {
        xc += hexagon[i][0];
        yc += hexagon[i][1];
    }
    xc = xc / Mm_pyr;
    yc = yc / Mm_pyr;
    int y = 0;
    float left;
    float right;
    float up;
    float down;
    long int n = 1; // Счетчик кол-ва пикселей для хода в одну сторону
    int xc_left = n;
    int xc_right = 0;
    int yc_up = 0;
    int yc_down = n;
    // Змейка вокруг точки описывает квадрат
    // каждый счет ведется по схеме, вниз и влево - нечетное число квадратиков,
    // вверх и вправо - четное. Получается проверка точек по спирали от центра.
    int min_max = 0;
    int min_x_flag = 0;
    int min_y_flag = 0;
    int max_x_flag = 0;
    int max_y_flag = 0;
    float min_x = hexagon[0][0];
    float min_y = hexagon[0][1];
    float max_x = hexagon[0][0];
    float max_y = hexagon[0][1];
    for (int i = 1; i < Mm_pyr; i++)
    {
        if (min_x >= hexagon[i][0]) min_x = hexagon[i][0];
        if (min_y >= hexagon[i][1]) min_y = hexagon[i][1];
        if (max_x <= hexagon[i][0]) max_x = hexagon[i][0];
        if (max_y <= hexagon[i][1]) max_y = hexagon[i][1];
    }
    while (min_max < 4)
    {
        if ((xc < min_x) && (min_x_flag == 0)) {
            min_max++; min_x_flag++;
        }
        if ((yc < min_y) && (min_y_flag == 0)) {
            min_max++; min_y_flag++;
        }
        if ((xc > max_x) && (max_x_flag == 0)) {
            min_max++; max_x_flag++;
        }
        if ((yc > max_y) && (max_y_flag == 0)) {
            min_max++; max_y_flag++;
        }
        left = xc - 1;
        right = xc + 1;
        up = yc + 1;
        down = yc - 1;
        if (yc_down != 0) {
            yc = down; yc_down--;
        }
        else if (xc_left != 0) {
            xc = left; xc_left--;
        }
        else if (yc_up != 0) {
            yc = up; yc_up--;
        }
        else if (xc_right != 0) {
            xc = right; xc_right--;
        }
        if (yc_down == 0 && xc_left == 0 && yc_up == 0 && xc_right == 0 && (n % 2 == 1))
        {
            n = n + 1;
            yc_up = n;
            xc_right = n;
        }
        else if (yc_down == 0 && xc_left == 0 && yc_up == 0 && xc_right == 0 && (n % 2 == 0))
        {
            n = n + 1;
            yc_down = n;
            xc_left = n;
        }
        int a = (hexagon[0][0] - xc) * (hexagon[1][1] - hexagon[0][1]) - (hexagon[1][0] -
            hexagon[0][0]) * (hexagon[0][1] - yc);
        int b = (hexagon[1][0] - xc) * (hexagon[2][1] - hexagon[1][1]) - (hexagon[2][0] -
            hexagon[1][0]) * (hexagon[1][1] - yc);
        int c = (hexagon[2][0] - xc) * (hexagon[0][1] - hexagon[2][1]) - (hexagon[0][0] -
            hexagon[2][0]) * (hexagon[2][1] - yc);
        if ((a >= 0 && b >= 0 && c >= 0) || (a <= 0 && b <= 0 && c <= 0)) // Границы под размер геометрической фигуры (треугольник)
            if (yc < 900 && yc > 0 && xc < 800 && xc > 0) // Границы под размер нарисованного прямоугольника (ректангл)
                SetPixel(hdc, xc, yc, clr);
    }
}

void Line(HDC hdc, int x1, int y1, int x2, int y2, COLORREF clr) // обычная линия
{
    HPEN hPen; //Объявляется кисть
    hPen = CreatePen(PS_SOLID, 1, clr); //Создаётся объект
    SelectObject(hdc, hPen); //Объект делается текущим
    MoveToEx(hdc, x1, y1, NULL); //сделать текущими координаты x1, y1
    LineTo(hdc, x2, y2);
    DeleteObject(hPen);
}

void COLOR_box(HDC hdc, double hexagon[Mm_pyr][Nn], COLORREF clr = rgbBlack) // Заливка сторон встроенными функциями
{
    POINT poly[4];
    for (int i = 0; i < 4; i++)
    {
        poly[i].x = hexagon[i][0];
        poly[i].y = hexagon[i][1];
    }
    HBRUSH hBrush = CreateSolidBrush(clr);
    HBRUSH old = (HBRUSH)SelectObject(hdc, hBrush);
    Polygon(hdc, poly, 4);
    DeleteObject(SelectObject(hdc, old));
}

void COLOR_triangle(HDC hdc, double hexagon[Mm][Nn], COLORREF clr = rgbBlack) // Заливка сторон встроенными функциями
{
    POINT poly[3];
    for (int i = 0; i < 3; i++)
    {
        poly[i].x = hexagon[i][0];
        poly[i].y = hexagon[i][1];
    }
    HBRUSH hBrush = CreateSolidBrush(clr);
    HBRUSH old = (HBRUSH)SelectObject(hdc, hBrush);
    Polygon(hdc, poly, 3);
    DeleteObject(SelectObject(hdc, old));
}
