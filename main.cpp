#include <iostream>
#include <raylib.h>

using namespace std;

Color Green = Color{38, 185, 154, 255};
Color Dark_Green = Color{20, 160, 133, 255};
Color Light_Green = Color{129, 204, 184, 255};
Color Yellow = Color{243, 213, 91, 255};

int playerScore{};
int cpuScore{};

class Ball {
public:
    float x, y;
    int speedX, speedY;
    int radius;

    void Draw() 
    {
        DrawCircle(x, y, radius, Yellow);
    }

    void update () 
    {
        x += speedX;
        y += speedY;

        if(y + radius >= GetScreenHeight() || y - radius <= 0) 
        {
            speedY *= -1;
        }

        if(x + radius >= GetScreenWidth())  //Cpu wins
        {
            cpuScore++;
            resetBall();
        }
        
        if (x - radius <= 0) 
        {
            playerScore++;
            resetBall();
        }
    }

    void resetBall()
    {
       x = GetScreenWidth()/2;
       y = GetScreenHeight()/2;

       int speedChoices[2] = {-1, 1};
       speedX *= speedChoices[GetRandomValue(0,1)];
       speedY *= speedChoices[GetRandomValue(0,1)];
    }
};

class Paddle {
protected:
    void limitMovement()
    {
        if (y <= 0)
            {
            y = 0; 
            }

            if (y + height >= GetScreenHeight())
            {
                y = GetScreenHeight() - height;
            }
    }

public:
    float x, y;
    float width, height;
    int speed;

    void Draw() 
    {
        DrawRectangleRounded(Rectangle{x, y, width, height}, 0.8, 0, WHITE);
    }

    void update() 
    {
        if (IsKeyDown(KEY_UP)) 
        {
            y -= speed;
        }
       
        if (IsKeyDown(KEY_DOWN)) 
        {
            y += speed;
        }

        limitMovement();
    }
};

class CPUPaddle : public Paddle 
{
public:
    void update(int ballY)
    {
      if (y + height/2 > ballY)
      {
        y -= speed;
      }

      if (y + height/2 <= ballY)
      {
        y += speed;
      }
      limitMovement();
    }
};

Ball ball;
Paddle player;
CPUPaddle cpu;

int main () 
{
    
    cout << "Creating the game" << endl;
    const int screenwidth{1280};
    const int screenheight{720};
    InitWindow (screenwidth, screenheight, "The Pong Game");
    SetTargetFPS(60);

    ball.radius = 20;
    ball.x = screenwidth/2;
    ball.y = screenheight/2;
    ball.speedX = 7;
    ball.speedY = 7;

    player.width = 25;
    player.height = 120;
    player.x = screenwidth - player.width - 10;
    player.y = (screenheight - player.height)/2;
    player.speed = 6;

    cpu.width = 25;
    cpu.height = 120;
    cpu.x = 10;
    cpu.y = (screenheight - cpu.height)/2;
    cpu.speed = 6;


    while(WindowShouldClose() == false) 
    {
        BeginDrawing();

        //Updating
        ball.update();
        player.update();
        cpu.update(ball.y);

        //Checking for collision
        if (CheckCollisionCircleRec(Vector2{ball.x, ball.y}, ball.radius, Rectangle{player.x, player.y, player.width, player.height}))
        {
            ball.speedX *= -1;
        }

        if (CheckCollisionCircleRec(Vector2{ball.x, ball.y}, ball.radius, Rectangle{cpu.x, cpu.y, cpu.width, cpu.height}))
        {
            ball.speedX *= -1;
        }

        //Drawing
        ClearBackground(Dark_Green);
        DrawRectangle(screenwidth/2, 0, screenwidth/2, screenheight, Green);
        DrawCircle(screenwidth/2, screenheight/2, 150, Light_Green);
        DrawLine((screenwidth/2), 0, (screenwidth/2), screenheight, WHITE);
        ball.Draw();
        cpu.Draw();
        //DrawCircle(screenwidth/2, screenheight/2, 25, WHITE);
        //DrawRectangle(10, (screenheight - 120)/2, 25, 120, WHITE);
        //DrawRectangle((screenwidth - 35), (screenheight - 120)/2, 25, 120, WHITE);
        player.Draw();
        DrawText(TextFormat("%i", cpuScore), screenwidth/4 - 20, 20, 80, WHITE);
        DrawText(TextFormat("%i", playerScore), 3 * screenwidth / 4 - 20, 20, 80, WHITE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}