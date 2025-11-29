#include "raylib.h"
#include "math.h"

typedef enum {
    BUTTON_NONE = -1,
    BUTTON_UP,
    BUTTON_LEFT,
    BUTTON_RIGHT,
    BUTTON_DOWN,
    BUTTON_MAX
} PadButton;

int main(void) {

    //Dimensoes da tela
    const int screenWidth = 800;
    const int screenHeight = 450;
    //Iniciarlizar a tela
    InitWindow(screenWidth, screenHeight, "Controle");
    
    Texture2D catUp = LoadTexture("assets/cat_up.png");
    Texture2D catDown = LoadTexture("assets/cat_down.png");
    Texture2D catLeft = LoadTexture("assets/cat_left.png");
    Texture2D catRight = LoadTexture("assets/cat_right.png");
   
    Texture2D cat = {0};

    Vector2 padPosition = { 100, 350 };
    float buttonRadius = 30;

    Vector2 buttonPositions[BUTTON_MAX] = {
        { padPosition.x,padPosition.y - buttonRadius*1.5f },  // Up
        { padPosition.x - buttonRadius*1.5f, padPosition.y }, // Left
        { padPosition.x + buttonRadius*1.5f, padPosition.y }, // Right
        { padPosition.x, padPosition.y + buttonRadius*1.5f }  // Down
    };


    const char *buttonLabels[BUTTON_MAX] = {
        "W", // UP
        "A", // LEFT
        "D", // RIGHT
        "S"  // DOWN
    };


    Color buttonLabelColors[BUTTON_MAX] = {
        YELLOW, // UP
        BLUE,   // LEFT
        RED,    // RIGHT
        GREEN,  // DOWN
    };

    int pressedButton = BUTTON_NONE;
    Vector2 inputPosition = { 0, 0 };

    Vector2 playerPosition = { (float)screenWidth/2, (float)screenHeight/2 };
    float playerSpeed = 200;

    SetTargetFPS(60);

    //Caso apertar ESC a tela fecha !!
    while (!WindowShouldClose())    
    {
   
        if ((GetTouchPointCount() > 0)) inputPosition = GetTouchPosition(0); // Use touch position
        else inputPosition = GetMousePosition(); // Use mouse position
    
        pressedButton = BUTTON_NONE;

     
        //PARA CLICAR COM O MOUSE
        // if ((GetTouchPointCount() > 0) ||
        //     ((GetTouchPointCount() == 0) && IsKeyPressed(KEY_A)))
        // {
               // Find nearest D-Pad button to the input position
            // for (int i = 0; i < BUTTON_MAX; i++)
            // {
            //     float distX = fabsf(buttonPositions[i].x - inputPosition.x);
            //     float distY = fabsf(buttonPositions[i].y - inputPosition.y);

            //     if ((distX + distY < buttonRadius))
            //     {
            //         pressedButton = i;
            //         break;
            //     }
            // }               
        // }      
        
        
        //PARA CLICAR COM AS TECLAS
        if ((GetTouchPointCount() > 0) ||
            ((GetTouchPointCount() == 0) && (IsKeyDown(KEY_A)) || IsKeyDown(KEY_LEFT)))
        {
            pressedButton = BUTTON_LEFT;  
            cat = catLeft;
        }
          if ((GetTouchPointCount() > 0) ||
            ((GetTouchPointCount() == 0) && (IsKeyDown(KEY_D)) || IsKeyDown(KEY_RIGHT)))
        {
            pressedButton = BUTTON_RIGHT;  
            cat = catRight;
        }
          if ((GetTouchPointCount() > 0) ||
            ((GetTouchPointCount() == 0) && (IsKeyDown(KEY_W)) || IsKeyDown(KEY_UP)))
        {
            pressedButton = BUTTON_UP;  
            cat = catUp;
        }
          if ((GetTouchPointCount() > 0) ||
            ((GetTouchPointCount() == 0) && (IsKeyDown(KEY_S)) || IsKeyDown(KEY_DOWN)))
        {
            pressedButton = BUTTON_DOWN;  
            cat = catDown;
        }
        //IsKeyDown -> apertar e segurar a tecla para mover (nao preciso fazer um || com o IsKeyPressed)
        //IsKeyPressed -> eu vou clicando para mover
        //IsKeyUp -> Ja abre o jogo com ela pressionada 


        // Movimentacao
        switch (pressedButton)
        {
            case BUTTON_UP: playerPosition.y -= playerSpeed*GetFrameTime(); break;
            case BUTTON_LEFT: playerPosition.x -= playerSpeed*GetFrameTime(); break;
            case BUTTON_RIGHT: playerPosition.x += playerSpeed*GetFrameTime(); break;
            case BUTTON_DOWN: playerPosition.y += playerSpeed*GetFrameTime(); break;
            default: break;
        };
        
        BeginDrawing();

            ClearBackground(RAYWHITE); //COR DE FUNDO

            // Draw world
            //DrawCircleV(playerPosition, 20, BLUE); //TAMANHO DO BONECO NA TELA
             DrawTexturePro(
                cat,
                (Rectangle){0, 0, cat.width, cat.height},
                (Rectangle){playerPosition.x, playerPosition.y, cat.width, cat.height},
                (Vector2){cat.width/2.0f, cat.height/2.0f},
                0,
                WHITE
            );

            // Draw GUI
            for (int i = 0; i < BUTTON_MAX; i++)
            {
                DrawCircleV(buttonPositions[i], buttonRadius, (i == pressedButton)? DARKGRAY : BLACK); //Quando a tecla nao estiver pressionada sera preta quando estiver pressionada sera cinza

                DrawText(buttonLabels[i],
                    (int)buttonPositions[i].x - 7, (int)buttonPositions[i].y - 8,
                    20, buttonLabelColors[i]);
            }

            DrawText("Aperte as teclas W-S-D-A para mover o GATOFU", 10, 10, 20, DARKGRAY);

        EndDrawing();    
    }
    UnloadTexture(cat); //Libera memoria 
    CloseWindow();  //Fecha a janela

    return 0;
}