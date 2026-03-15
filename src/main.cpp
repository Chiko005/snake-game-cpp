#include <ncurses.h>
#include <cstdlib>
#include <ctime>
#include <unistd.h>

int width = 20, height = 20;

int snakeX, snakeY;
int fruitX, fruitY;
int score;

enum Direction {STOP=0, LEFT, RIGHT, UP, DOWN};
Direction dir;

void setup() {
    snakeX = width / 2;
    snakeY = height / 2;

    srand(time(0));
    fruitX = rand() % width;
    fruitY = rand() % height;

    score = 0;
    dir = STOP;
}

void draw() {
    clear();

    for(int i=0;i<width+2;i++) printw("#");
    printw("\n");

    for(int y=0;y<height;y++) {

        for(int x=0;x<width;x++) {

            if(x==0) printw("#");

            if(x==snakeX && y==snakeY)
                printw("O");
            else if(x==fruitX && y==fruitY)
                printw("F");
            else
                printw(" ");

            if(x==width-1) printw("#");
        }

        printw("\n");
    }

    for(int i=0;i<width+2;i++) printw("#");

    printw("\nScore: %d\n",score);

    refresh();
}

void input() {

    int ch = getch();

    switch(ch) {

        case 'a':
            dir = LEFT;
            break;

        case 'd':
            dir = RIGHT;
            break;

        case 'w':
            dir = UP;
            break;

        case 's':
            dir = DOWN;
            break;

        case 'x':
            endwin();
            exit(0);
    }
}

void logic() {

    switch(dir) {

        case LEFT:
            snakeX--;
            break;

        case RIGHT:
            snakeX++;
            break;

        case UP:
            snakeY--;
            break;

        case DOWN:
            snakeY++;
            break;

        default:
            break;
    }

    if(snakeX == fruitX && snakeY == fruitY) {

        score += 10;

        fruitX = rand() % width;
        fruitY = rand() % height;
    }
}

int main() {

    initscr();
    noecho();
    curs_set(0);

    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);

    setup();

    while(true) {

        draw();
        input();
        logic();

        usleep(120000);
    }

    endwin();
}
