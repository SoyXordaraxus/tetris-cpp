# Tetris en C++

Juego de Tetris para la consola de Windows, escrito en C++.

## Qué hace

- Tablero clásico de 10 × 20.
- Tetrominós con rotación, detección de colisiones y fijado de piezas al caer.
- Control por teclado en tiempo real (lectura sin bloquear con `_kbhit()` / `_getch()` de `conio.h`) y redibujo de la consola con `system("cls")` y `Sleep()`.

## Tecnologías

- C++ (consola), con `vector` de la STL y herencia (`Shape` → `Tetromino`, `GameField` para el tablero).
- API de Windows: `windows.h` y `conio.h`.
- Proyecto creado con Dev-Cpp (TDM-GCC); se incluye el `Makefile.win` generado por el IDE, que también referencia SFML 2.4.2 (las DLL de SFML no se incluyen; el código fuente actual no incluye cabeceras de SFML).

## Cómo compilar y ejecutar

En Windows, con MinGW (por ejemplo el de Dev-Cpp):

```bat
g++ Tetris.cpp -o Tetris.exe
Tetris.exe
```

## Qué se excluyó de este repositorio

- Binarios y librerías: `Tetris.exe`, `Tetris.o` y las DLL de SFML/OpenAL (`sfml-*.dll`, `openal32.dll`).
- La carpeta `images/` con recursos gráficos.
- Archivos del IDE: `Tetris.dev`, `Tetris.layout`.
