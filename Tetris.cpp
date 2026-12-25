#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <windows.h>
#include <conio.h>

#define WIDTH 10
#define HEIGHT 20

class Shape {
public:
    std::vector<std::vector<int>> forms;

    Shape(std::vector<std::vector<int>> f) : forms(f) {}
    virtual ~Shape() {}

    std::vector<int> getRotation(int rotation) {
        return forms[rotation % forms.size()];
    }
};

class Tetromino : public Shape {
public:
    Tetromino(std::vector<std::vector<int>> f) : Shape(f) {}
};

class GameField {
private:
    int field[HEIGHT][WIDTH];

public:
    GameField() {
        for (int y = 0; y < HEIGHT; ++y)
            for (int x = 0; x < WIDTH; ++x)
                field[y][x] = 0;
    }

    bool checkCollision(int posX, int posY, Tetromino &tetromino, int rotation) {
        auto shape = tetromino.getRotation(rotation);
        for (int x = 0; x < 4; ++x) {
            for (int y = 0; y < 4; ++y) {
                if (shape[y * 4 + x] && (posX + x < 0 || posX + x >= WIDTH || posY + y >= HEIGHT || field[posY + y][posX + x])) {
                    return false;
                }
            }
        }
        return true;
    }

    void placePiece(int posX, int posY, Tetromino &tetromino, int rotation) {
        auto shape = tetromino.getRotation(rotation);
        for (int x = 0; x < 4; ++x) {
            for (int y = 0; y < 4; ++y) {
                if (shape[y * 4 + x]) {
                    field[posY + y][posX + x] = 1;
                }
            }
        }
    }

    void clearLines() {
        for (int y = 0; y < HEIGHT; ++y) {
            bool lineFull = true;
            for (int x = 0; x < WIDTH; ++x) {
                if (!field[y][x]) {
                    lineFull = false;
                    break;
                }
            }
            if (lineFull) {
                for (int row = y; row > 0; --row) {
                    for (int x = 0; x < WIDTH; ++x) {
                        field[row][x] = field[row - 1][x];
                    }
                }
                for (int x = 0; x < WIDTH; ++x) {
                    field[0][x] = 0;
                }
            }
        }
    }

    void draw() {
        system("cls"); // Limpiar la pantalla en Windows
        for (int y = 0; y < HEIGHT; ++y) {
            for (int x = 0; x < WIDTH; ++x) {
                if (field[y][x]) {
                    std::cout << "#";
                } else {
                    std::cout << " ";
                }
            }
            std::cout << std::endl;
        }
        Sleep(100); // Retardo para la animación en milisegundos
    }
};

class Game {
private:
    GameField field;
    std::vector<Tetromino> tetrominos;
    int posX, posY, rotation, currentPiece, speed, tick;

public:
    Game() : tetrominos({
            Tetromino({{0x0F00, 0x4444, 0x0F00, 0x4444}}),
            Tetromino({{0x0E40, 0x4C40, 0x4E00, 0x4640}}),
            Tetromino({{0x0C60, 0x4C80, 0x0C60, 0x2640}}),
            Tetromino({{0x0C80, 0x4C40, 0x0C80, 0x4C40}}),
            Tetromino({{0x0E80, 0xC440, 0x0E80, 0xC440}}),
            Tetromino({{0x0E20, 0x44C0, 0x0E20, 0x8C40}}),
            Tetromino({{0x0660, 0x0660, 0x0660, 0x0660}})
        }),
        posX(WIDTH / 2 - 2), posY(0), rotation(0), currentPiece(0), speed(500000), tick(0) {
        srand(time(0));
        currentPiece = rand() % tetrominos.size();
    }

    void run() {
        while (true) {
            tick++;
            if (tick % (speed / 100000) == 0) {
                if (!field.checkCollision(posX, posY + 1, tetrominos[currentPiece], rotation)) {
                    field.placePiece(posX, posY, tetrominos[currentPiece], rotation);
                    field.clearLines();
                    posX = WIDTH / 2 - 2;
                    posY = 0;
                    rotation = 0;
                    currentPiece = rand() % tetrominos.size();
                    if (!field.checkCollision(posX, posY, tetrominos[currentPiece], rotation)) {
                        break; // Game over
                    }
                } else {
                    posY++;
                }
            }

            // Entrada del usuario
            if (_kbhit()) {
                char ch = _getch();
                if (ch == 'a' && field.checkCollision(posX - 1, posY, tetrominos[currentPiece], rotation)) posX--;
                if (ch == 'd' && field.checkCollision(posX + 1, posY, tetrominos[currentPiece], rotation)) posX++;
                if (ch == 's' && field.checkCollision(posX, posY + 1, tetrominos[currentPiece], rotation)) posY++;
                if (ch == ' ' && field.checkCollision(posX, posY, tetrominos[currentPiece], (rotation + 1) % 4)) rotation = (rotation + 1) % 4;
            }

            field.draw();
        }
    }
};

int main() {
    Game game;
    game.run();
    return 0;
}
