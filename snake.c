#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

#define max_scores 15
#define rows 18
#define cols 18
#define snake_lenght 256

char board[ rows *  cols];
int game_over=0;
int player_won=0;

void gotoXY(int x, int y) {
    COORD pos;
    pos.X = x;
    pos.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

void clearScreen(){
    #ifdef _WIN32
        system("cls");
    #else 
        system("clear");
    #endif
}

void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void fill_board(){
    int x,y;
    for (y=0; y<rows; y++){
        for (x=0; x<cols; x++){
            if (x==0||y==0||x==cols-1||y==rows-1){
             board[y*cols+x]= '#';
            }
            else{
            	board[y*cols+x]= ' ';
			}
        }

    }

}

void print_board(){
    int x,y,i;
    for (y=0; y<rows; y++){
        for (x=0; x<cols; x++){
            putch(board[y*cols+x]);
        }
        putch('\n');
    }
    
}
int snakeX=5;
int snakeY=5;

struct snake_part{
	int x;
	int y;
};
struct snake {
	int length;
	
struct snake_part part [snake_lenght];
};
struct snake s;

struct food{
	int x,y;
};
struct food food;

void draw_food (){

	board[food.y*cols+food.x]='O';
}
void spawn_food(){
	int i,stop;
	
	do{
			stop=1;
		food.x=(rand()%(cols-2))+1;
		food.y=(rand()%(cols-2))+1;
		
		for (i=0;i<s.length;i++){
		if (food.x == s.part[0].x &&
			food.y == s.part[0].y ){
				stop=1;
			}
		}
	}while(!stop);	
}

void snake_setup(){
	s.length=1;
	s.part[0].x=(rand()%(cols-2))+1;
	s.part[0].y=(rand()%(rows-2))+1;
}


void draw_snake(){
int i;
for (i=s.length-1;i>0;i--){
	board[s.part[i].y*cols+s.part[i].x]='*';
	}
	
board[s.part[0].y*cols+s.part[0].x]='@';
}
int speed=150;
void game_rule(){
	int i;
		if (food.x == s.part[0].x &&
			food.y == s.part[0].y ){
				s.length++;
				spawn_food();
				if (speed>50){
				speed-=5;}
			}
			
	if (s.part[0].x==0||s.part[0].x ==cols-1||
		s.part[0].y==0||s.part[0].y ==rows-1){
			game_over=1;
			
		}
	for(i=1;i<s.length;i++){
	if (s.part[0].x==s.part[i].x &&
		s.part[0].y==s.part[i].y){
			game_over=1;
		}
}
//void color(){
	
//}
}
enum direction{UP,DOWN,RIGHT,LEFT
};
enum direction dir=LEFT;


void move_snake(){
int i;
	for (i=s.length-1;i>0;i--){
		s.part[i]=s.part[i-1];
	}
	
	if (dir==UP){
		s.part[0].y--;
	}
	if (dir==DOWN){
		s.part[0].y++;
	}
	if (dir==LEFT){
		s.part[0].x--;
	}
	if (dir==RIGHT){
		s.part[0].x++;
	}			
}
void menu(){
	setColor(2);
	printf("\n---Welcome to Snake Game---\n");
	setColor(7);
	printf("1.Start Game\n");
	printf("2.Instructions\n");
	printf("3.High Score\n");
	printf("4.Quit Game\n");
}
int game_started=0;
void key_input(char ch){
	if (ch=='w'&& dir!=DOWN){
		dir=UP;
	}
	if (ch=='s'&& dir!=UP){
		dir=DOWN;
	}
	if (ch=='a'&& dir!=RIGHT){
		dir=LEFT;
	}
	if (ch=='d'&& dir!=LEFT){
		dir=RIGHT;
	}
	if (dir==UP||dir==DOWN||dir==RIGHT||dir==LEFT){
		game_started=1;
	}
}
void game_ovr(){

	if (s.length== (rows-2)*(cols-2)) {
	player_won=1;
	game_over=1;
	}
	
}
int read_highscore(int score[]){
	FILE *file=fopen("highscore.txt","r");
	if (!file)
	return 0;
	
	int count=0;
	
	while (fscanf(file,"%d",&score[count])==1){
		count++;
		if (count>=max_scores) break;
	}
	fclose(file);
	return count;
   }
   
void sort_scores(int score[],int count){
	int i,j,temp;
	
	for (i=0;i<count;i++){
		for (j=0;j<count-i-1;j++){
			if (score[j]<score[j+1]){
				temp=score[j];
				score[j]=score[j+1];
				score[j+1]=temp;
			}
		}
	}
}

void display_highscore(){
	int score[max_scores],i;
	int count=read_highscore(score);
	
	if (count==0){
		printf("No High Scores yet\n");
		printf("Press any key to return to main menu\n");
		getch();
		clearScreen();
		return;
	}
	
	
	sort_scores(score,count);
	
	printf("\n---HIGH SCORES---\n");
	
	for (i=0;i<count && i<10;i++){
		printf("%d. %d\n",i+1,score[i]);
	}		
	printf("Press any key to return to main menu\n");
	getch();
	clearScreen();
	menu();
	}
	
void save_highscores(int score[],int count){
	FILE *file=fopen("highscore.txt","w");
	if (!file)return;
	int i;
	for(i=0;i<count;i++){
		fprintf(file,"%d\n",score[i]);
	}
	fclose(file);
}	
	
void play_game(){
	
srand(time(NULL));
snake_setup();
spawn_food();

while(!game_over){
gotoXY(0, 0);
if (kbhit()){
char ch=getch();
key_input(ch);}
if (game_started){
move_snake();}
fill_board();
draw_snake();
draw_food();
game_rule();
game_ovr();
printf("\nGame Score :%d\n",s.length*100);
print_board();
Sleep(speed);
}
if (player_won){
	printf(" You Won\n Final Score: %d\n",s.length*100);
}
else {printf(" Game Over\n Final Score: %d \n",s.length*100);
}
int score=s.length*100;

int score_array[max_scores];
int count=read_highscore(score_array);

score_array[count]=score;
count++;
sort_scores(score_array,count);
save_highscores(score_array,count);
printf("Press any key to return to main menu");
getch();
clearScreen();
menu();
Sleep(2);
}
void instructions(){
	printf("\n");
	printf(" W -> Move up\n");
 	printf(" S -> Move down\n");
 	printf(" A -> Move left\n");
 	printf(" D -> Move right\n");
 	
 	printf("\n--Gameplay Rules---\n");
 	printf("1.The snake moves automatically in the current direction.\n");
 	printf("2.Eating food increases the snake’s length and score.\n");
 	printf("3.Each time food is eaten, new food appears at a random location.\n");
 	printf("4.Game will be considered over if snake hits the wall or snake collides with its own body.\n");
 	printf("5.The player wins when the snake fills all playable cells of the board.\n");
 	printf("\nPress any key to return to main menu\n");
	getch();
	clearScreen();
	menu();
 }
void reset_game() {
    game_over = 0;          
    game_started = 0;      
    s.length = 1;           
    s.part[0].x =(rand()%(cols-2))+1;  
    s.part[0].y =(rand()%(rows-2))+1;

    dir=LEFT;             
    speed=150;           

    draw_food();            
    fill_board();           
}

int main(){
int choice;
	menu();
while(1){
	scanf("%d",&choice);
	clearScreen();
	
if (choice==1){
	reset_game();
	play_game();
 }
 
 else if (choice==2){
 	instructions();
 }
 else if (choice==3){
 	display_highscore();
 }
 
 else if (choice==4){
 	printf("Exiting game...\n");
 	break;
 }
 }
return 0;
}