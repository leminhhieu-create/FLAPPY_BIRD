#include <graphics.h>
#include <conio.h>
#include <fstream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <mmsystem.h>
using namespace std;

int f = 500;
class Bird {
private:
    int x, y, velocity; 
    int gravity;
    int jumpStrength; 
public:
    Bird(int startX, int startY) {
        x = startX;
        y = startY;
        velocity = 0;
        gravity = 1;
        jumpStrength = -10;
    }
	
	void reset(int startX, int startY) {
	    x = startX;
	    y = startY;
	    velocity = 0;
	}
	
    void update() {
        velocity += gravity; 
        y += velocity; 
    }

    void jump() {
        velocity = jumpStrength; 
    }

    void draw() {
        FILE* test = fopen("chim.bmp", "r"); 
        if (test) {
            fclose(test);
            readimagefile("chim.bmp", x, y, x + 20, y + 20);
        } else {
        	setcolor(YELLOW);
	        setfillstyle(SOLID_FILL, YELLOW);
	        bar(x, y, x + 20, y + 20);
        }
    }
    int getX() const { return x; }
    int getY() const { return y; }
};

class Pipe {
private:
    int x, width, gapY, gapHeight;
    bool passed;

public:
    Pipe(int startX) {
        x = startX;
        width = 30;
        gapHeight = 180;
        gapY = rand() % 200 + 100;
        passed = false;
    }

    void update() {
        x -= 3;
    }

    void draw() {
        setcolor(BLUE);
        setfillstyle(SOLID_FILL, BLUE);
        bar(x, 0, x + width, gapY);
        bar(x, gapY + gapHeight, x + width, getmaxy());
    }

    bool isCollision(int birdX, int birdY) const {
        if (birdX + 20 > x && birdX < x + width) {
            if (birdY < gapY || birdY + 20 > gapY + gapHeight) {
                return true;
            }
        }
        return false;
    }

    bool hasPassed() const { return passed; }
    void setPassed(bool p) { passed = p; }
    int getX() const { return x; }
    int getWidth() const { return width; } 
};

class Game {
private:
    Bird bird;
    vector<Pipe> pipes;
    int score;
    int highScore;

public: 
    Game() : bird(100, 200), score(0), highScore(0) {
        pipes.push_back(Pipe(500));
        loadHighScore();
    }

    void loadHighScore() {
        ifstream file("highscore.txt");
        if (file.is_open()) {
            file >> highScore;
            file.close();
        } else {
            highScore = 0;
        }
    }

    void saveHighScore() {
        if (score > highScore) {
            ofstream file("highscore.txt");
            highScore = score;
            file << score;
            file.close();
        }
    }

    void drawScore() {
    	settextstyle(TRIPLEX_FONT, HORIZ_DIR, 1);
    	setbkcolor(LIGHTBLUE);
        setcolor(WHITE);
        char buffer[50];
        sprintf(buffer, "Score: %d  High Score: %d", score, highScore);
        outtextxy(10, 10, buffer);
    }

    void drawBackground() {
        FILE* test = fopen("background.bmp", "r");
        if (test) {
            fclose(test);
            readimagefile("background.bmp", 0, 0, getmaxx(), getmaxy());
        } else {
            setcolor(LIGHTBLUE);
	        setfillstyle(SOLID_FILL, LIGHTBLUE);
	        bar(0, 0, getmaxx(), getmaxy());
        }
    }
	
	void restart() {
    	bird.reset(100, 200);
	    pipes.clear();        
	    pipes.push_back(Pipe(500)); 
	    score = 0;            
	    run();                 
	}
	
    void gameOver() {
    	saveHighScore();
    	FILE *test = fopen("gameover.bmp", "r");
    	if(test){
    		fclose(test);
    		readimagefile("gameover.bmp", 0, 0, getmaxx(), getmaxy());
    		char buffer[50];
    		sprintf(buffer, "%d", score);
    		settextstyle(TRIPLEX_FONT, HORIZ_DIR, 3);
    		setcolor(BLACK);
    		setbkcolor(LIGHTGRAY);
    		outtextxy(445, 410, buffer);
    		char buffer1[50];
    		sprintf(buffer1, "%d", highScore);
    		settextstyle(TRIPLEX_FONT, HORIZ_DIR, 3);
    		setbkcolor(YELLOW);
    		setcolor(BLACK);
    		outtextxy(615, 410, buffer1);
		} else{
	        setcolor(WHITE);
	        settextstyle(BOLD_FONT, HORIZ_DIR, 5);
	        setbkcolor(LIGHTBLUE);
	        outtextxy(getmaxx() / 2 - 140, getmaxy() / 2 - 40, (char*)"Game Over");
	        char buffer[100];
	        sprintf(buffer, "Score: %d  High Score: %d", score, highScore);
	        settextstyle(TRIPLEX_FONT, HORIZ_DIR, 2);
	        outtextxy(getmaxx() / 2 - 175, getmaxy() / 2 + 20, buffer);
	        outtextxy(getmaxx() / 2 - 175, getmaxy() / 2 + 50, (char*)"Press SPACE to play again");
	        outtextxy(getmaxx() / 2 - 175, getmaxy() / 2 + 80, (char*)"Press ESC to exit the game");
	    }
        setvisualpage(getactivepage());
        char ch = getch(); 
        if (ch == ' ') {
        	restart();
	    } 
		else if (ch == 27) {
			closegraph();
	        exit(0);
	    }
    }
    void menu(){
	    cleardevice();
	    FILE* test = fopen("menu.bmp", "r");
	    if (test) {
	        fclose(test);
	        readimagefile("menu.bmp", 0, 0, getmaxx(), getmaxy());
	        setbkcolor(WHITE);
	        char buffer[50];
		    sprintf(buffer, "%d", highScore);
		    settextstyle(TRIPLEX_FONT, HORIZ_DIR, 3);
		    setcolor(BLACK);
		    outtextxy(getmaxx() / 2 - 105, 430, buffer);
	    } else {
	        setfillstyle(SOLID_FILL, LIGHTBLUE);
	        bar(0, 0, getmaxx(), getmaxy());
	        settextstyle(BOLD_FONT, HORIZ_DIR, 5);
	        setbkcolor(LIGHTBLUE);
	        setcolor(YELLOW);
	        outtextxy(getmaxx()/2 - 150, 120, (char*)"FLAPPY BIRD");
	        settextstyle(TRIPLEX_FONT, HORIZ_DIR, 2);
		    setcolor(WHITE);
		    outtextxy(getmaxx()/2 - 200, 300, (char*)"Press SPACE to start");
		    outtextxy(getmaxx()/2 - 170, 330, (char*)"Press ESC to exit");
		    char buffer[50];
		    sprintf(buffer, "High Score: %d", highScore);
		    settextstyle(TRIPLEX_FONT, HORIZ_DIR, 3);
		    setcolor(WHITE);
		    outtextxy(getmaxx() / 2 - 120, 400, buffer);
	    }
	    
	    while (true) {
	        char ch = getch();
	        if (ch == ' ') break;
	        else if (ch == 27) { closegraph(); exit(0); }
	    }
	}

    void run() {
    	int active = 0, visual = 1;
        while (true) {
        	setactivepage(active); 
			setvisualpage(visual);
	        cleardevice();
            drawBackground();
            bird.update();
            bird.draw();

            for (int i = 0; i < (int)pipes.size(); i++) {
                pipes[i].update();
                pipes[i].draw();

                if (pipes[i].getX() + pipes[i].getWidth() < 0) {
                    pipes.erase(pipes.begin() + i);
                    i--;
                    continue;
                }

                if (!pipes[i].hasPassed() && pipes[i].getX() + pipes[i].getWidth() < bird.getX()) {
                    pipes[i].setPassed(true);
                    score++;
                }

                if (pipes[i].isCollision(bird.getX(), bird.getY())) {
                	f = 500;
                    gameOver();
                    return;
                }
            }

            if (pipes.back().getX() < f) {
                pipes.push_back(Pipe(getmaxx()));
            }

            drawScore();

            if (bird.getY() > getmaxy() || bird.getY() < 0) {
            	f = 500;
                gameOver();
                return;
            }

            if(score <= 1) { delay(30); }
            else if(score <= 2) { delay(25); f = 600; }
            else { delay(20); f = 700; }
 
            if (kbhit()) {
                char ch = getch();
                if (ch == ' ') {
                    bird.jump();
                }
            }
            active = 1 - active; visual = 1 - visual;
        }
    }
};

int main() { 
    initwindow(800, 500, "Flappy Bird", 350, 100);
    PlaySound(TEXT("nhacnen.wav"), NULL, SND_ASYNC | SND_LOOP);
    srand(time(0));
    Game game;
    game.menu();
    game.run();
    PlaySound(NULL, NULL, 0);
    closegraph();
    return 0;
}


