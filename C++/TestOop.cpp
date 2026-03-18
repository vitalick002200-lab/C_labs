#include <windows.h>

#include <conio.h>

#include <math.h>

 

enum fstyle { SOLID_FILL, X_FILL,      O_FILL,

              LIGHT_FILL, MEDIUM_FILL, DARK_FILL };

 

enum color {

      cBLACK=0,     cDARK_BLUE=1,    cDARK_GREEN=2, cDARK_CYAN=3,

      cDARK_RED=4,  cDARK_MAGENTA=5, cBROWN=6,      cLIGHT_GRAY=7,

      cDARK_GRAY=8, cBLUE=9,         cGREEN=10,     cCYAN=11,

      cRED=12,      cMAGENTA=13,     cYELLOW=14,    cWHITE=15 };

 

void init_graphics();

void clear_screen();

void set_cursor_pos(int x, int y);

void set_color(color fg, color bg = cBLACK);

void set_fill_style(fstyle);

void draw_circle(int x, int y, int rad);

 

HANDLE hConsole;         //дескриптор консолі

char fill_char;          //символ заповнення

 

///////////////////////////////////////////////////////////

 

void init_graphics()

{

      COORD console_size = {80, 25};

      //відкрити канал введення/виведення на консоль

      hConsole = CreateFile(TEXT("CONOUT$"), GENERIC_WRITE | GENERIC_READ,

                   FILE_SHARE_READ | FILE_SHARE_WRITE,

                   0L, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0L);

      //задати розмір екрану 80x25

      SetConsoleScreenBufferSize(hConsole, console_size);

      //текст білим по чорному

      SetConsoleTextAttribute( hConsole, (WORD)((0 << 4) | 15) );

     

      fill_char = '\xDB';  //символ заповнення за замовчуванням

      clear_screen();

}

//---------------------------------------------------------

void clear_screen()

{

      set_cursor_pos(1, 25);

      for(int j=0; j<25; j++)

            _putch('\n');

      set_cursor_pos(1, 1);

}

//---------------------------------------------------------

void set_cursor_pos(int x, int y)

{

      COORD cursor_pos;            // початок у верхньому лівому куті

      cursor_pos.X = x - 1;        // Windows починає з (0, 0)

      cursor_pos.Y = y - 1;        // ми почнемо з (1, 1)

      SetConsoleCursorPosition(hConsole, cursor_pos);

}

//---------------------------------------------------------

void set_color(color foreground, color background)

{

      SetConsoleTextAttribute( hConsole, (WORD)((background << 4) | foreground) );

}

//---------------------------------------------------------

void set_fill_style(fstyle fs)

{

      switch(fs)

      {

            case SOLID_FILL:  fill_char = '\xDB'; break;

            case DARK_FILL:   fill_char = '\xB0'; break;

            case MEDIUM_FILL: fill_char = '\xB1'; break;

            case LIGHT_FILL:  fill_char = '\xB2'; break;

            case X_FILL:      fill_char = 'X';    break;

            case O_FILL:      fill_char = 'O';    break;

      }

}

//---------------------------------------------------------

void draw_circle(int xC, int yC, int radius)

{

      double theta, increment, xF, pi=3.14159;

      int x, xN, yN;

 

      increment = 0.8 / static_cast<double>(radius);

      for(theta=0;theta<=pi/2;theta+=increment)

      {

            xF = radius * cos(theta);

            xN = static_cast<int>(xF * 2 / 1);

            yN = static_cast<int>(radius * sin(theta) + 0.5);

            x = xC-xN;

            while(x <= xC+xN)

            {

                  set_cursor_pos(x, yC-yN); _putch(fill_char); //верхня лінія

                  set_cursor_pos(x++,yC+yN); _putch(fill_char); //нижня лінія

            }

      }

}

 

 

 

///////////////////////////////////////////////////////////

 

class shape // базовий класс

{

      protected:

            int xCo, yCo;     // координати фігури

            color fillcolor;  // колір

            fstyle fillstyle; // стиль

      public:

    // конструктор без параметрів

    shape () : xCo(0), yCo(0), fillcolor(cWHITE), fillstyle(SOLID_FILL)

    { }

    // конструктор з параметрами

    shape (int x, int y, color fc, fstyle fs) : xCo(x), yCo(y), fillcolor(fc), fillstyle(fs)

    { }

      // деструктор

      ~shape ()

      { }

    // функция задання кольору і стилю

    const void draw()

      {

            set_color (fillcolor);

            set_fill_style( fillstyle );

      }

};

///////////////////////////////////////////////////////////

class circle : public shape

{

      private:

            int radius; // радіус, а xCo і yCo будуть координатами центру

      public:

    // конструктор без параметрів

    circle() : shape()

      { }

    // конструктор з параметрами

    circle (int x, int y, int r, color fc, fstyle fs) : shape (x,y,fc,fs), radius(r)

      { }

      // деструктор

      ~circle ()

      { }

    // функція малювання кола

    const void draw()

      {

            shape::draw();

            draw_circle (xCo, yCo, radius);

      }

};

int main ()

{

      init_graphics (); // ініціалізуємо систему відображення графіки

      circle cir (40, 12, 5, cGREEN, X_FILL);      // створюємо коло

     

      cir.draw (); // малюємо

 

      set_cursor_pos(1, 25); // переводимо курсор у низ екрану

      set_color (cLIGHT_GRAY);

      return 0;

}