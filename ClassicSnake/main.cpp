#include <iostream>
#include <raylib.h>
#include <raymath.h>
#include <deque>

using namespace std;

//VARIABLES OF CONTROL
float velocity = 0.1;

//GLOBAL ASSETS
Color green = { 173,204,96,255 };
Color darkGreen = { 43,51,24,255 };

int cellSize = 30;
int cellCount = 30;

double lastUpdateTime = 0;

int points = 0;
int key;
int offSet = 75;

bool addSegment = false;

bool elementInDeque (Vector2 element, deque<Vector2> deque)
{
    for (unsigned int i = 0; i < deque.size(); i++)
    {
        if (Vector2Equals(deque[i], element))
        {
            return true;
        }
    }

    return false;
};

bool eventTriggered (double interval)
{
    double currentTime = GetTime();
    if (currentTime - lastUpdateTime >= interval)
    {
        lastUpdateTime = currentTime;

        return true;
    }

    return false;
}

class Snake
{
public:

    deque<Vector2> body = {Vector2{6,9}, Vector2{5,9}, Vector2{4,9}};
    Vector2 direction = {1,0};

    void Draw()
    {
        for (unsigned int i = 0; i < body.size(); i++)
        {
            float x = body[i].x;
            float y = body[i].y;
            Rectangle segment = Rectangle{offSet+x*cellSize, offSet+y*cellSize, (float)cellSize, (float)cellSize};
            DrawRectangleRounded(segment, 0.8, 6, darkGreen);
        }
    }

    void Update()
    {
        if (!addSegment)
        {
            body.pop_back();
        }
        else
        {
            addSegment = false;
        }
        body.push_front(Vector2Add(body[0], direction));
    }

    void Reset()
    {
        body = {Vector2{6,9}, Vector2{5,9}, Vector2{4,9}};
        direction = {1,0};
    }

};

class Food
{

public:
    Vector2 position = {15,15};
    Texture2D texture;

    Food(deque<Vector2> snakeBody)
    {
        Image image = LoadImage("/home/jps/Documentos/Projects_CPP/Other_SNAKE_IN_CPP/ASSETS_SNAKE/appleForSnake.png");
        ImageResizeNN(&image, cellSize, cellSize);
        texture = LoadTextureFromImage(image);
        UnloadImage(image);
        position = generatedRandomPos(snakeBody);
    }

    ~Food()
    {
        UnloadTexture(texture);
    }

    void Draw()
    {

        float visualSize = cellSize * 2; //Size of the apple
        float offSetExpand = (visualSize - cellSize) * 0.5f;

        float cellX = position.x * cellSize + offSet;
        float cellY = position.y * cellSize + offSet;

        Rectangle descRect =
        {
            cellX - offSetExpand,
            cellY - offSetExpand,
            visualSize,
            visualSize
        };

        Rectangle sourceRect =
        {
            0.0f,
            0.0f,
            (float)texture.width,
            (float)texture.height
        };

        DrawTexturePro(texture, sourceRect, descRect, Vector2{0.0f, 0.0f}, 0.0f, WHITE);
    }

    Vector2 generatedRandomCell()
    {
        float x = GetRandomValue(1, cellCount - 1);
        float y = GetRandomValue(1, cellCount - 1);
        return Vector2{x,y};
    }

    Vector2 generatedRandomPos(deque<Vector2> snakeBody)
    {
        Vector2 position = generatedRandomCell();

        while (elementInDeque(position, snakeBody))
        {
            position = generatedRandomCell();
        }
        return position;
    }
};

class Game
{

public:

    Snake snake = Snake();
    Food food = Food(snake.body);

    Sound dieSound;
    Sound dieSoundButFart;
    Sound eatSound;


    bool running = true;

    Game()
    {
        InitAudioDevice();

        eatSound = LoadSound("/home/jps/Documentos/Projects_CPP/Other_SNAKE_IN_CPP/ASSETS_SNAKE/eatSound.mp3");
        dieSound = LoadSound("/home/jps/Documentos/Projects_CPP/Other_SNAKE_IN_CPP/ASSETS_SNAKE/dieSound.mp3");
        dieSoundButFart = LoadSound("/home/jps/Documentos/Projects_CPP/Other_SNAKE_IN_CPP/ASSETS_SNAKE/dieSoundButFart.mp3");

    }

    ~Game()
    {
        UnloadSound(dieSound);
        UnloadSound(eatSound);
        CloseAudioDevice();
    }

    void Draw()
    {
        food.Draw();
        snake.Draw();
        loadApple();
        DrawText(TextFormat("x %d",points),140,15,45,darkGreen);
    }

    void Update()
    {
        if (running)
        {
            if (eventTriggered(velocity))
            {
                snake.Update();
                CheckCollision();
                CheckCOllisionsWithEdge();
                CheckCollisionWithTail();

            }
        }
    }

    void loadApple(){

        Vector2 position = {40,-20};
        Texture2D texture;

        Image image = LoadImage("/home/jps/Documentos/Projects_CPP/Other_SNAKE_IN_CPP/ASSETS_SNAKE/appleForSnake.png");
        ImageResizeNN(&image, cellSize, cellSize);
        texture = LoadTextureFromImage(image);
        UnloadImage(image);

        DrawTextureEx(texture, position, 0.0f, 3.5, WHITE);

    }


    void CheckCollision()
    {
        if (Vector2Equals(snake.body[0], food.position))
        {
            food.position = food.generatedRandomPos(snake.body);
            addSegment = true;
            points++;
            PlaySound(eatSound);
        }
    }

    void CheckCOllisionsWithEdge()
    {
        if (snake.body[0].x == cellCount || snake.body[0].x == -1)
        {
            GameOver();
        }
        if (snake.body[0].y == cellCount || snake.body[0].y == -1)
        {
            GameOver();

        }
    }

    void CheckCollisionWithTail()
    {
        deque<Vector2> headlessBody = snake.body;
        headlessBody.pop_front();
        if (elementInDeque(snake.body[0], headlessBody))
        {
            GameOver();

        }
    }

    void GameOver()
    {
        cout << "GAME OVER" << endl;
        snake.Reset();
        food.position = food.generatedRandomPos(snake.body);
        points = 0;
        running = false;
        if (GetRandomValue(0, 99) < 5)
        {
            PlaySound(dieSoundButFart);
        }
        else
        {
            PlaySound(dieSound);
        }
    }

    void ControlTheSnake(int key)
    {
        running = true;
        switch (key)
        {
        case KEY_UP:
            if (snake.direction.y != 1)
            {
                snake.direction = {0,-1};
                break;
            }break;

        case KEY_DOWN:
            if (snake.direction.y != -1)
            {
                snake.direction = {0,1};
                 break;
            }break;

        case KEY_LEFT:
            if (snake.direction.x != 1)
            {
                snake.direction = {-1,0};
                break;
            }break;

        case KEY_RIGHT:
            if (snake.direction.x != -1)
            {
                snake.direction = {1,0};
                break;
            }break;
        }
    }

};

int main()
{
    cout << "Starting Snake Game..." << endl;
    InitWindow(2*offSet + cellSize * cellCount, 2*offSet + cellSize * cellCount,"SNAKE GAME!!!");
    SetTargetFPS(60);

    //Instance the game
    Game game = Game();

    while (!WindowShouldClose())
    {
        BeginDrawing();

        //Draw the background
        ClearBackground(green);
        DrawRectangleLinesEx(Rectangle{(float)offSet-5, (float)offSet-5, (float)cellSize*cellCount+10, (float)cellSize*cellCount+10}, 5, darkGreen);

        game.Draw();
        game.Update();
        game.ControlTheSnake(GetKeyPressed());

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
