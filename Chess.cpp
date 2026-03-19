#include<stdio.h>
#include<conio.h>
#include"graphics.h"
#include <iostream>
#include <cmath>
#include <vector>
#include <plog/Log.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 800
#define BOARD_SIZE 8
#define SQUARE_SIZE 80
#define BOARD_OFFSET_X 75
#define BOARD_OFFSET_Y 75
#define NUMBER_ROWS_OFFSET 30
#define NUMBER_COLUMNS_OFFSET 10
#define IMAGE_WIDTH 80
#define IMAGE_HEIGHT 80

// Перечисление для состояний игры
enum GameState {
   ZASTAVKA,
   MENU,
   IN_GAME,
   ABOUT_GAME,
   CHECK_AND_MATE,
   RULES,
};

// Глобальная переменная для хранения текущего состояния
GameState gameState = ZASTAVKA;

struct Button {
   std::string name;
   int x,y,w,h;
   void draw() {
      rectangle(x,y,w,h);
      outtextxy(x+2, y+2, name.c_str());
   }
   bool check(int i, int j) {
      return x <= i && i <= w && y <=j && j<=h;
   }
};

enum ButtonNames {
   INVALID =-1,
   NEW_GAME,
   ABOUT,
   GAMERULE,
   EXIT,
   BACK_RULE,
   BACK_ABOUT,
};

Button buttons[] = {
   {"Новая игра", 198,45,400,67},
   {"Об игре", 198,95,400,117},
   {"Правила",198,145,400,167},
   {"Выход", 198,225,400,247},
   {"Назад",198,745,400,767},
   {"Назад",198,155,300,177},
};

bool isWhiteTurn = true;
bool isSelected = false; // Состояние выбора фигуры

struct Move {
   int x{};
   int y{};
   bool operator!=(const Move &other) { return x!=other.x || y!=other.y;}
   bool operator==(const Move &other) { return x==other.x && y==other.y;}
};

Move selecetedPiece{-1,-1};// Координаты выбранной фигуры
Move clickedIndex;

// Прототипы функций
void initGame();
void drawBoard();
void drawZastavka();
void drawMenu();
void handleInput();
void drawSquare(int x, int y, int color);
void drawLabels();
void drawRules();

enum PieceType {
   EMPTY = 0,
   PAWN,
   KNIGHT,
   BISHOP,
   ROOK,
   QUEEN,
   KING
};


// Доска с фигурами
PieceType pieces[8][8] {};

std::vector<Move> getPossibleMoves(Move pieceIndex);
bool isValidMove(Move fromIndex, Move toIndex);

void setupPieces() {
   // Расставляем черные фигуры
   pieces[0][0] = pieces[0][7] = PieceType(-ROOK);
   pieces[0][1] = pieces[0][6] = PieceType(-KNIGHT);
   pieces[0][2] = pieces[0][5] = PieceType(-BISHOP);
   pieces[0][3] = PieceType(-QUEEN);
   pieces[0][4] = PieceType(-KING);
   for (int i = 0; i < 8; i++) {
      pieces[1][i] = PieceType(-PAWN);
   }

   // Расставляем белые фигуры
   pieces[7][0] = pieces[7][7] = PieceType(ROOK);
   pieces[7][1] = pieces[7][6] = PieceType(KNIGHT);
   pieces[7][2] = pieces[7][5] = PieceType(BISHOP);
   pieces[7][3] = PieceType(QUEEN);
   pieces[7][4] = PieceType(KING);
   for (int i = 0; i < 8; i++) {
      pieces[6][i] = PieceType(PAWN);
   }

   // Вывод состояния доски
   for (int i = 0; i < 8; i++) {
      for (int j = 0; j < 8; j++) {
         std::cout << pieces[i][j] << " ";
      }
      std::cout << std::endl;
   }
}

void Gameover();

IMAGE *figurepic[12] {};
IMAGE *menu, *background;

void loadImages() {
   const char *pathsToImages[] = {
      "images/bK.ico", "images/bQ.ico", "images/bR.ico", "images/bB.ico", "images/bN.ico", "images/bP.ico",
      "images/wP.ico", "images/wN.ico", "images/wB.ico", "images/wR.ico", "images/wQ.ico", "images/wK.ico"
   };
   for (int i=0; i<12; i++) {
      figurepic[i] = loadBMP(pathsToImages[i]);
   }

   menu = loadBMP("images/меню.jpg");
   background = loadBMP("images/background.jpg");
}

void drawMenu() {
   putimage(0, 0, menu, COPY_PUT, 800, 800);
   settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
   buttons[NEW_GAME].draw();
   buttons[ABOUT].draw();
   buttons[GAMERULE].draw();
   buttons[EXIT].draw();
}

void drawRules() {
   settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
   outtextxy(50,50,"1)Король может ходить");
   outtextxy(100,80,"на одну клетку в любом направлении.");
   outtextxy(50,150,"2)Ферзь может ходить по вертикали,");
   outtextxy(30,180,"горизонтали и диагонали на любое");
   outtextxy(50,210,"количество клеток.");
   outtextxy(50,250,"3)Ладья ходит по вертикали или горизонтали");
   outtextxy(100,280,"на любое количество клеток.");
   outtextxy(50,350,"4)Слон ходит по диагонали");
   outtextxy(100,380,"на любое количество клеток.");
   outtextxy(50,450,"5)Конь делает 'буквой Г' - две клетки");
   outtextxy(100,480,"одном направлении и одна клетка");
   outtextxy(100,510,"в перпендикулярном направлении.");
   outtextxy(50,550,"6)Пешка ходит вперед на одну клетку,");
   outtextxy(100,580,"а при первом ходе может сделать два шага.");
   outtextxy(50,650,"7)Пешка бьет фигуры противника");
   outtextxy(100,680,"по диагонали.");
   buttons[BACK_RULE].draw();
}


void drawZastavka() {
   putimage(0, 0, background, COPY_PUT, 800, 800);

   setcolor(WHITE);
   settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);

   outtextxy(20, 700, "Нажмите левую кнопку мыши для продолжения...");
}

void initGame() {
   cleardevice();
   drawBoard();
   drawLabels();
}


void drawPiece(int x, int y, PieceType pieceType) {
   putimage(x,y,figurepic[pieceType+((pieceType>0)?5:6)], ALPHABLEND_PUT); // 0 черный король 12 - белый
}

void drawLabels() {
   char label[2];
   settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
   setbkcolor(COLOR(25, 25, 25)); // Темно-бежевый фон

   // Рисуем номера строк
   for (int i = 0; i < BOARD_SIZE; i++) {
      sprintf(label, "%d", 8 - i);
      outtextxy(BOARD_OFFSET_X - NUMBER_ROWS_OFFSET, BOARD_OFFSET_Y + i * SQUARE_SIZE + SQUARE_SIZE / 2 - textheight(label) / 2, label);
   }

   // Рисуем буквы столбцов
   for (int j = 0; j < BOARD_SIZE; j++) {
      label[0] = 'a' + j;
      label[1] = '\0';
      outtextxy(BOARD_OFFSET_X + j * SQUARE_SIZE + SQUARE_SIZE / 2 - textwidth(label) / 2, BOARD_OFFSET_Y + BOARD_SIZE * SQUARE_SIZE + NUMBER_COLUMNS_OFFSET, label);
   }
}


void drawBoard() {
   char label[2];
   settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
   setbkcolor(COLOR(25, 25, 25)); // Фон под текстом

   // Рисуем клетки шахматной доски
   for (int i = 0; i < BOARD_SIZE; i++) {
      for (int j = 0; j < BOARD_SIZE; j++) {
         int left = BOARD_OFFSET_X + j * SQUARE_SIZE;
         int top = BOARD_OFFSET_Y + i * SQUARE_SIZE;
         int color = (i + j) % 2 == 0 ? WHITE : COLOR(24, 143, 152); // Черно-белые клетки умеренных оттенков
         drawSquare(left, top, color);
      }

   }
   // Рисуем фигуры на доске
   for (int i = 0; i < 8; i++) {
      for (int j = 0; j < 8; j++) {
         if (pieces[i][j] != EMPTY) {
            int x = BOARD_OFFSET_X + (j) * SQUARE_SIZE;
            int y = BOARD_OFFSET_Y + (i) * SQUARE_SIZE;
            drawPiece(x, y, pieces[i][j]);
         }
      }
   }
}


void drawSquare(int x, int y, int color) {
   setfillstyle(SOLID_FILL, color);
   bar(x, y, x + SQUARE_SIZE, y + SQUARE_SIZE);
}

void redrawBoardAndPieces() {
   cleardevice();
   drawBoard();

   if (isSelected) {
      int x = BOARD_OFFSET_X + (selecetedPiece.x) * SQUARE_SIZE;
      int y = BOARD_OFFSET_Y + (selecetedPiece.y) * SQUARE_SIZE;

      setcolor(YELLOW);
      setlinestyle(SOLID_LINE, 0, 3);
      rectangle(x, y, x + SQUARE_SIZE, y + SQUARE_SIZE);

      // Отображение возможных ходов
      auto moves = getPossibleMoves(selecetedPiece);
      setcolor(COLOR(82,255,102));
      for (const auto &move : moves) {
         int moveX = BOARD_OFFSET_X + move.x * SQUARE_SIZE;
         int moveY = BOARD_OFFSET_Y + move.y * SQUARE_SIZE;
         rectangle(moveX, moveY, moveX + SQUARE_SIZE, moveY + SQUARE_SIZE);
      }
      setcolor(WHITE);
      setlinestyle(SOLID_LINE, 0, 1);
   }

   drawLabels();
}



void findKingIndex(bool isWhite, int &x, int &y) {
   x = y = -1;
   PieceType kingType = isWhite ? KING : static_cast<PieceType>(-KING); // Определение типа короля в зависимости от цвета
   for (int i = 0; i < 8; i++) {
      for (int j = 0; j < 8; j++) {
         if (pieces[i][j] == kingType) {
            x= j;
            y = i;
            return; // Возвращаем индекс короля на доске
         }
      }
   }
   return; // Возвращаем -1, если король не найден (что в обычной игре не должно произойти)
}


bool isCheck(int y, int x, bool isWhite) {
  PieceType king = pieces[y][x];

  // Проверка угрозы от пешек
  int pawnDirection = isWhite ? -1 : 1;  
  int pawnPositions[2][2] = { {x - 1, y + pawnDirection}, {x + 1, y + pawnDirection} };
  for (int i = 0; i < 2; i++) {
    int px = pawnPositions[i][0];
    int py = pawnPositions[i][1];
    if (px >= 0 && px < 8 && py >= 0 && py < 8) {
      if ((isWhite && pieces[py][px] == -PAWN) || (!isWhite && pieces[py][px] == PAWN)) {
        return true; // Шах от пешки
      }
    }
  }

  // Проверка от всех фигур, используя isValidMove
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      if (pieces[i][j] != EMPTY && pieces[i][j] * king < 0) { // Фигура противоположного цвета
        Move fromIndex = {j, i};
        Move toIndex = {x, y};
        if (isValidMove(fromIndex, toIndex)) { // Проверяем, может ли фигура атаковать короля
          return true; // Шах
        }
      }
    }
  }

  return false;
}


   bool canMoveRemoveCheck(Move fromIndex, Move toIndex, bool isWhite) {
      if (!isValidMove(fromIndex, toIndex)) {
         //std::cout << "Недопустимый ход: от " << fromIndex << " до " << toIndex << std::endl;
         return false; // Если ход недопустим, нет смысла даже пытаться его совершить
      }

      PieceType backupFrom = pieces[fromIndex.y][fromIndex.x];
      PieceType backupTo = pieces[toIndex.y][toIndex.x];

      // Симулируем ход
      pieces[toIndex.y][toIndex.x] = pieces[fromIndex.y][fromIndex.x];
      pieces[fromIndex.y][fromIndex.x]= EMPTY;

      // Находим индекс короля после хода
      int kingX = -1;
      int kingY = -1;
      findKingIndex(isWhite, kingX, kingY);

      // Проверяем, снимает ли ход шах
      bool stillInCheck = isCheck(kingY, kingX, isWhite);


      // Восстанавливаем состояние доски
      pieces[fromIndex.y][fromIndex.x]= backupFrom;
      pieces[toIndex.y][toIndex.x] = backupTo;

      return !stillInCheck;
   }

   bool isCheckmate(bool isWhite) {
      // Находим индекс короля
      int kingX = -1;
      int kingY = -1;
      findKingIndex(isWhite, kingX, kingY);

      // Проверяем возможные ходы для короля
      int directions[8][2] = { {1, 0}, {-1, 0}, {0, 1}, {0, -1}, {1, 1}, {-1, -1}, {1, -1}, {-1, 1} };
      for (int i = 0; i < 8; i++) {
         int nx = kingX + directions[i][0];
         int ny = kingY + directions[i][1];
         if (nx >= 0 && nx < 8 && ny >= 0 && ny < 8) {
            if ((pieces[ny][nx] == EMPTY) || (pieces[ny][nx] * pieces[kingY][kingX] < 0)) {
               Move fromIndex = {kingX, kingY};
               Move toIndex = {nx, ny};
               PieceType backupFrom = pieces[fromIndex.y][fromIndex.x];
               PieceType backupTo = pieces[toIndex.y][toIndex.x];
               pieces[toIndex.y][toIndex.x] = pieces[fromIndex.y][fromIndex.x];
               pieces[fromIndex.y][fromIndex.x] = EMPTY;
               if (!isCheck(ny, nx, isWhite)) {
                  pieces[fromIndex.y][fromIndex.x] = backupFrom;
                  pieces[toIndex.y][toIndex.x] = backupTo;
                  return false; // Король может уйти от шаха
               }
               pieces[fromIndex.y][fromIndex.x] = backupFrom;
               pieces[toIndex.y][toIndex.x] = backupTo;
            }
         }
      }

      // Проверяем, может ли любая другая фигура снять шах
      for (int i = 0; i < 8; i++) {
         for (int ii = 0; ii < 8; ii++) {
            if (pieces[i][ii] != EMPTY && (isWhite == (pieces[i][ii] > 0))) {
               for (int j = 0; j < 8; j++) {
                  for (int jj = 0; jj < 8; jj++) {
                     if (canMoveRemoveCheck({i, ii}, {j, jj}, isWhite)) {
                        return false; // Найден ход, который может снять шах
                     }
                  }
               }
            }
         }
      }

      return true; // Нет ходов, спасающих короля от шахмата, значит шах и мат
   }

   void movePiece(Move fromIndex, Move toIndex) {
      if (fromIndex != Move{-1,-1} && toIndex != Move{-1,-1} && fromIndex != toIndex) {
         // Проверяем, что фигуры разных цветов или целевая клетка пуста
         if (pieces[toIndex.y][toIndex.x] == EMPTY || (pieces[fromIndex.y][fromIndex.x] * pieces[toIndex.y][toIndex.x] < 0)) {
            pieces[toIndex.y][toIndex.x] = pieces[fromIndex.y][fromIndex.x] ;  // Перемещаем фигуру
            pieces[fromIndex.y][fromIndex.x]  = EMPTY;  // Очищаем исходную клетку
         }
      }
   }



   bool isPathClear(Move fromIndex, Move toIndex) {
      int fromX = fromIndex.x;
      int fromY = fromIndex.y;
      int toX = toIndex.x;
      int toY = toIndex.y;
      int stepX = (toX > fromX) ? 1 : ((toX < fromX) ? -1 : 0);
      int stepY = (toY > fromY) ? 1 : ((toY < fromY) ? -1 : 0);
      int currentX = fromX + stepX;
      int currentY = fromY + stepY;

      while (currentX != toX || currentY != toY) {
         if (pieces[currentY][currentX] != EMPTY) {
            return false; // Путь заблокирован
         }
         currentX += stepX;
         currentY += stepY;
      }
      return true; // Путь свободен
   }



   bool isValidMove(Move fromIndex, Move toIndex) {
      if (fromIndex == toIndex) return false; // Ход на ту же клетку не возможен

      PieceType movingPiece = pieces[fromIndex.y][fromIndex.x];
      PieceType targetPiece = pieces[toIndex.y][toIndex.x];
      int fromX = fromIndex.x, fromY = fromIndex.y;
      int toX = toIndex.x, toY = toIndex.y;
      int dx = toX - fromX;
      int dy = toY - fromY;
      int absDx = abs(dx), absDy = abs(dy);

      switch (abs(movingPiece)) {
      case PAWN: {
            int direction = (movingPiece == PAWN) ? -1 : 1;
            // Обычный ход вперед
            if (dx == 0 && dy == direction && targetPiece == EMPTY) return true;
            // Ход на две клетки из начальной позиции
            if (dx == 0 && dy == 2 * direction && (fromY == 1 || fromY == 6) && pieces[fromIndex.y+direction][fromIndex.x] == EMPTY && targetPiece == EMPTY) return true;
            // Атака
            if (absDx == 1 && dy == direction && targetPiece != EMPTY && targetPiece * movingPiece < 0) return true;
            break;
         }
      case KNIGHT:
         // Ходы коня
         if (((absDx == 1 && absDy == 2) || (absDx == 2 && absDy == 1)) && (targetPiece == EMPTY || targetPiece * movingPiece < 0)) return true;
         break;
      case BISHOP:
         // Ходы слона
         if ((absDx == absDy && isPathClear(fromIndex, toIndex)) && (targetPiece == EMPTY || targetPiece * movingPiece < 0)) return true;
         break;
      case ROOK:
         // Ходы ладьи
         if (((dx == 0 || dy == 0) && isPathClear(fromIndex, toIndex)) && (targetPiece == EMPTY || targetPiece * movingPiece < 0)) return true;
         break;
      case QUEEN:
         // Ходы королевы
         if (((absDx == absDy || dx == 0 || dy == 0) && isPathClear(fromIndex, toIndex)) && (targetPiece == EMPTY || targetPiece * movingPiece < 0)) return true;
         break;
      case KING:
         // Ходы короля
         if (absDx <= 1 && absDy <= 1) {
            // Перемещаем короля для проверки на шах после хода
            PieceType backupFrom = pieces[fromIndex.y][fromIndex.x];
            PieceType backupTo = pieces[toIndex.y][toIndex.x];

            // Симулируем ход
            pieces[toIndex.y][toIndex.x] = pieces[fromIndex.y][fromIndex.x];
            pieces[fromIndex.y][fromIndex.x]= EMPTY;

            bool inCheckAfterMove = isCheck(toIndex.y, toIndex.x, isWhiteTurn);

            // Восстанавливаем доску
            pieces[fromIndex.y][fromIndex.x]= backupFrom;
            pieces[toIndex.y][toIndex.x] = backupTo;


            if (!inCheckAfterMove && (targetPiece == EMPTY || targetPiece * movingPiece < 0)) return true; // Разрешаем ход только если король не окажется под шахом
         }
         break;
      default:
         return false;
      }
      return false;
   }


   std::vector<Move> getPossibleMoves(Move pieceIndex) {
      std::vector<Move> moves;
      for (int y = 0; y < BOARD_SIZE; y++) {
         for (int x = 0; x < BOARD_SIZE; x++) {
            if (isValidMove(pieceIndex, {x, y})) {
               moves.push_back({ x, y });
            }
         }
      }
      return moves;
   }

   void drawAboutGame() {
      outtextxy(100, 100, "Гревцова Екатерина, ЕТ-112, 2024");
      buttons[BACK_ABOUT].draw();
   }

void Gameover() { 
    if (isWhiteTurn) {  
        settextstyle(0, 0, 4); //устанавливаем размер шрифта
        setbkcolor(RED); // Устанавливаем красный фон  
        setcolor(WHITE); // Устанавливаем белый цвет шрифта  
        outtextxy(200, 200, "Белые проиграли");  
    } else {  
        settextstyle(0, 0, 3); 
        setbkcolor(RED);  
        setcolor(WHITE);  
        outtextxy(200, 200, "Черные проиграли");  
    }  
    buttons[EXIT].draw();  
}
   void handleInput() {
      int x, y;
      if (ismouseclick(WM_LBUTTONDOWN)) {
         getmouseclick(WM_LBUTTONDOWN, x, y);
         clearmouseclick(WM_LBUTTONDOWN); // Очищаем событие клика сразу после его обработки

         if (gameState == MENU) {
            // Обработка кликов в меню
            // Например, если координаты кнопки "Начать игру" от 200 до 400 по x и от 50 до 100 по y
            if (buttons[NEW_GAME].check(x,y)) {
               gameState = IN_GAME; // Переходим в режим игры
               initGame();
            }
            else if (buttons[EXIT].check(x,y)) {
               exit(0); // Выход из программы
            }
            else if (buttons[ABOUT].check(x,y)) {
               gameState = ABOUT_GAME;
               cleardevice();
               drawAboutGame();
            }
            else if (buttons[GAMERULE].check(x,y)) {
               gameState = RULES;
               cleardevice();
               drawRules();
            }
            return;
         } else if (gameState == ABOUT_GAME) {
            if (buttons[BACK_ABOUT].check(x,y)) {
               cleardevice();
               gameState = MENU;
               drawMenu();
            }
         } else if (gameState == ZASTAVKA) {
            if (x>=0 && x<= 800 && y>=0 && y<= 800) {
               cleardevice();
               gameState = MENU;
               drawMenu();
            }
         }
         else if (gameState == CHECK_AND_MATE) {
            if (buttons[EXIT].check(x,y))
               exit(0);
         }
         else if (gameState == RULES) {
            if (buttons[BACK_RULE].check(x,y)) {
               cleardevice();
               gameState = MENU;
               drawMenu();
            }
         }

         if (gameState != IN_GAME) return; // Если мы не в игровом режиме, не обрабатываем дальше

         int col = (x - BOARD_OFFSET_X) / SQUARE_SIZE;
         int row = (y - BOARD_OFFSET_Y) / SQUARE_SIZE;

         if (col < 0 ||  col >= BOARD_SIZE && row < 0 || row >= BOARD_SIZE) return; // Выход, если клик вне доски

         if (isSelected && ((selecetedPiece.x == col && selecetedPiece.y == row) || pieces[row][col] * pieces[selecetedPiece.y][selecetedPiece.x] > 0)) {
            // Сброс выбора, если кликнули по уже выбранной фигуре или по фигуре того же цвета
            isSelected = false;
            selecetedPiece = {-1, -1};
         }
         else if (isSelected) {
            // Попытка хода
            //int kingIndex = findKingIndex(isWhiteTurn);
            if (isValidMove(selecetedPiece, {col, row}) &&  canMoveRemoveCheck(selecetedPiece, {col, row}, isWhiteTurn)) {
               movePiece(selecetedPiece, {col, row});
               isWhiteTurn = !isWhiteTurn; // Смена хода
               int kingX{}, kingY{};
               findKingIndex(isWhiteTurn, kingX, kingY);
               if (isCheck(kingY, kingX, isWhiteTurn)) {
               }
               if (isCheckmate(isWhiteTurn)) {
                  cleardevice();
                  gameState = CHECK_AND_MATE;
                  //Gameover();
               }


            }
            isSelected = false;
            selecetedPiece = {-1,-1};
         }
         else if (pieces[row][col] != EMPTY && (isWhiteTurn == (pieces[row][col] > 0))) {
            // Выбор фигуры для хода
            isSelected = true;
            selecetedPiece = {col, row};
         }

         redrawBoardAndPieces();
      }
   }


   int main() {


      initwindow(WINDOW_WIDTH, WINDOW_HEIGHT);
      loadImages();
      setbkcolor(COLOR(25, 25, 25));
      cleardevice();

      setupPieces();
      drawZastavka();

      while (true) {
         if (_kbhit()) {
            char ch = _getch();
            if (ch == 27) { // ESC клавиша
               break;
            }
         }
         if (gameState == CHECK_AND_MATE) {
            Gameover();
         }

         handleInput();
         delay(100);
      }

      closegraph();
      return 0;
   }

