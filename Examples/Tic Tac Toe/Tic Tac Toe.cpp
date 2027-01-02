#include <stdio.h>

// so that it gets only 4 bits of memory 
typedef unsigned char uint4bit;

uint4bit GameState[8];
uint4bit LastGameState[8];

int GameStateCheck()
{
    
    for (size_t i = 0; i < 9; i++)
    {
        switch (GameState[i])
            {
            case 0:
                if (!LastGameState[i] == 0)
                {
                    GameState[i] = LastGameState[i];
                    printf("Cheating Detected\n");
                }
                break;
            case 1:
                if (!LastGameState[i] == 1 || LastGameState[i] == 0)
                {
                    GameState[i] = LastGameState[i];
                    printf("Cheating Detected\n");
                }
                break;
            case 2:
                if (!LastGameState[i] == 2 || LastGameState[i] == 0)
                {
                    GameState[i] = LastGameState[i];
                    printf("Cheating Detected\n");
                }
                break;
                
            default:
                break;
            }
    }

    for (size_t i = 0; i < 9; i++)
    {
        LastGameState[i] = GameState[i];
    }
    return 0;
}

int main()
{
    // 0 = blank, 1 = x, 2 = o
    
    for (size_t i = 0; i < 9; i++)
    {
        GameState[i] = 0;
        printf("%i\n", GameState[i]);
    }

    //while loop for rendering here

    // before this change the sate ok BEFORE IT
    GameStateCheck();

    return 0;
}


