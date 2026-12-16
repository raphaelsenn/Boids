# Boids

![Game of Life demo](assets/gameoflife.gif)

#### Read more here: [https://en.wikipedia.org/wiki/Boids](https://en.wikipedia.org/wiki/Boids)

## Dependencies

- C compiler (i.e. clang, or everything that compiles C code)
- Ncurses libary (retro 1990's C libary for terminal plotting)
- Make

### Install ncurses

#### Linux (i.e. debian based)

```concole
sudo apt update
sudo apt install libncurses-dev
```

#### MacOS (apple sillicon)

```bash
brew install ncurses
```

## Usage

### Using Makefile:

```bash
make
make run
```

### Compiling and linking by hand:

```bash
# Compile
clang -c ./src/game.c ./src/boid.c ./src/boids.c ./src/terminal.c ./src/main.c

# Link
clang -o main game.o boid.o boids.o terminal.o main.o -lncurses

# Execute :D
./main
```

### Commands in the Game

* Press 'q' to quit
* Press 'SPACE' to pause the game
* Press 'r' to create random cells
* Press 'i' to increase game speed
* Press 'd' to decrease game speed