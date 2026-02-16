#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define HEIGHT 20
#define WIDTH 40

int dificultad=100000;

int snakeTailX[100], snakeTailY[100];
int snakeTailLen=0;
int gameover, key, score;
int x,y,fruitx,fruity;


//funcion especial para detectar teclas presionadas, exclusivo en UNIX/Linux

int kbhit(void)
{
struct termios oldt, newt;
int ch;
int oldf;

if(tcgetattr(STDIN_FILENO, &oldt)==-1) return 0;
newt = oldt;
newt.c_lflag &= ~(ICANON | ECHO);
tcsetattr(STDIN_FILENO, TCSANOW, &newt);

oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

ch = getchar();

tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
fcntl(STDIN_FILENO, F_SETFL, oldf);

if(ch !=EOF)
	{
	ungetc(ch, stdin);
	return 1;
	}
	return 0;
}

// funcion getch()
int getch(void)
{
struct termios oldt, newt;	
int ch;
	tcgetattr(STDIN_FILENO,&oldt);
	newt=oldt;
	newt.c_lflag &= ~(ICANON | ECHO);
	tcsetattr(STDIN_FILENO, TCSANOW, &newt);
	ch = getchar();
	tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
	return ch;	
}

void setup()
{
gameover=0;
x= WIDTH /2;
y= HEIGHT/2;

fruitx= rand() % WIDTH;
fruity= rand() % HEIGHT;
score = 0;
key=0;
snakeTailLen=0;
}


void draw()
{
	
printf("\033[H"); //alternativa ANSI mas rapida que system("clear");

	for(int i = 0; i < WIDTH + 2; i++) printf("-");
	printf("\n");



	for (int i=0; i < HEIGHT; i++)
	{
	for (int j=0; j<= WIDTH; j++)
	{
	if(j == 0 || j == WIDTH) printf("#");
	if (i == y && j == x ) printf("o");
	else if (i == fruity && j == fruitx) printf("*");
	else
	{
	int prTail=0;
	for(int k = 0; k < snakeTailLen; k++)
	{
	if(snakeTailX[k] == j && snakeTailY[k] == i)
	{
	printf("o");
	prTail=1;
	}
	}
	
	if(!prTail)printf(" ");
	}	
	}
	printf("\n");
}



for(int i=0; i< WIDTH + 2; i++)printf("-");
printf("\nScore: %d | Controles: WSAD (Q salir)\n 2026 github.com/nerdemma ", score);
}


void input()
{
	if(kbhit())
	{
	switch (tolower(getch()))
	{
		case 'a': if(key !=2) key=1; break;
		case 'd': if(key!=1) key=2; break;
		case 'w': if(key!=4) key=3; break;
		case 's': if(key!=3) key=4; break;
		case 'q': gameover=1; break;
	}
	}

}


void logic()
{
int PrevX = snakeTailX[0];	
int PrevY = snakeTailY[0];
int Prev2X, Prev2Y;

	snakeTailX[0]=x;
	snakeTailY[0]=y;


for(int i=1; i < snakeTailLen; i++)
{
	Prev2X = snakeTailX[i];
	Prev2Y = snakeTailY[i];
	snakeTailX[i] = PrevX;
	snakeTailY[i] = PrevY;
	PrevX = Prev2X;
	PrevY = Prev2Y;
}

switch (key) {
	case 1: x--; break;
	case 2: x++; break;
	case 3: y--; break;
	case 4: y++; break;
}

//colision con bordes
if(x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
gameover=1;

//colision con el propio cuerpo
for(int i =0; i < snakeTailLen; i++)
	if(snakeTailX[i] == x && snakeTailY[i] == y){
		gameover=1;
		}



// Posicion de la Fruta
if(x == fruitx && y == fruity)
{
	score+=10;
	fruitx = rand() % WIDTH;
	fruity = rand() % HEIGHT;
	snakeTailLen++;
	
}
}


int main()
{
setup();
printf("\033[2J");


while(!gameover){
draw();
input();
logic();
usleep(dificultad);
}
printf("GAME OVER\n");
return 0;

}
