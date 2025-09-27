/**
* Author: Christina Jiang
* Assignment: Simple 2D Scene
* Date due: 2025-09-27, 11:59pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include <math.h>
#include "cs3113.h"


// Global Constants
constexpr int   SCREEN_WIDTH  = 1300,
                SCREEN_HEIGHT = 800,
                FPS           = 60,
                SIZE          = 200,
                FRAME_LIMIT   = 100;

constexpr float RADIUS          = 100.0f, // radius of the orbit
                ORBIT_SPEED     = 0.05f,  // the speed at which the triangle will travel its orbit
                PULSE_SPEED     = 25.0f, // how fast the triangle is going to be "pulsing"
                PULSE_INCREMENT = 10.0f;  // the current value we're scaling by

constexpr Vector2 ORIGIN = { SCREEN_WIDTH  / 2, SCREEN_HEIGHT / 2};
constexpr Vector2 BASE_SIZE   = { (float) SIZE, (float) SIZE };
float gRotation = 0.0f;
float gPreviousTicks = 0.0f;
Vector2 KoopaPos = { 0.0f, 0.0f };

//background
int BgState = 0;
float BgTime = 0.0f;

//Textures
constexpr char Mario[] = "mario.jpeg";
constexpr char Coin[] = "coin.jpeg";
constexpr char Koopa[] = "koopa.jpeg";

Texture2D mario;
Texture2D coin;
Texture2D koopa;

// Global Variables
AppStatus gAppStatus = RUNNING;

Vector2 gScale       = BASE_SIZE;
float gAngle         = 0.0f,
      gPulseTime     = 0.0f,
      gKoopaTime     = 0.0f;
Vector2 gPosition    = ORIGIN;


// Function Declarations
Color ColorFromHex(const char *hex);
void initialise();
void processInput();
void update();
void render();
void shutdown();

#include <stdio.h>
#include <stdlib.h>



void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Simple 2D Scene");

    mario = LoadTexture(Mario);
    coin = LoadTexture(Coin);
    koopa = LoadTexture(Koopa);

    SetTargetFPS(FPS);
}

void processInput() 
{
    if (WindowShouldClose()) gAppStatus = TERMINATED;
}

void update() 
{
    //Mario
    /**
     * HEARTBEAT EFFECT
     */
    float ticks = (float) GetTime();
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks = ticks;
    gPulseTime += PULSE_SPEED * deltaTime;

    gScale = {
    BASE_SIZE.x + (sin(gPulseTime) * PULSE_INCREMENT),
    BASE_SIZE.y + (sin(gPulseTime) * PULSE_INCREMENT)
    };

    /**
     * ORBIT EFFECT
     */
    gAngle += ORBIT_SPEED;
    gRotation += 90.0f * deltaTime;
    gPosition.x = ORIGIN.x + cos(gAngle)*RADIUS;
    gPosition.y = ORIGIN.y + sin(gAngle)*RADIUS;

    //Koopa
    float SideLength = 600.0f;  
    float KSpeed = 100.0f;     
    float circumference = SideLength * 4.0f; 

    gKoopaTime += KSpeed * deltaTime;
    if (gKoopaTime > circumference) {
        gKoopaTime -= circumference;
    }

    if (gKoopaTime < SideLength) { //right
        KoopaPos = { ORIGIN.x - SideLength /2 + gKoopaTime, ORIGIN.y - SideLength /2 };
    }
    else if (gKoopaTime < SideLength * 2.0f) { //down
        float progress = gKoopaTime - SideLength;
        KoopaPos = { ORIGIN.x + SideLength/2, ORIGIN.y - SideLength/2 + progress };
    }
    else if (gKoopaTime < SideLength * 3.0f) { //left
        float progress = gKoopaTime - SideLength * 2.0f;
        KoopaPos = { ORIGIN.x + SideLength/2 - progress, ORIGIN.y + SideLength/2 };
    }
    else { //up
        float progress = gKoopaTime - SideLength * 3.0f;
        KoopaPos = { ORIGIN.x - SideLength/2, ORIGIN.y + SideLength/2 - progress };
    }

    //Background color change
    BgTime += deltaTime;
    if (BgTime > 1.0f) {
        BgState = 1 - BgState;
        BgTime = 0.0f;
    }

}

void render()
{
    BeginDrawing();
    
    //Mario
    Rectangle MarioTextureArea = {
        0.0f, 0.0f,
        static_cast<float>(mario.width),
        static_cast<float>(mario.height)
    };

    Rectangle MarioDestinationArea = {
        gPosition.x,
        gPosition.y,
        static_cast<float>(gScale.x),
        static_cast<float>(gScale.y)
    };

    Vector2 MarioOrigin = {
        static_cast<float>(gScale.x) / 2.0f,
        static_cast<float>(gScale.y) / 2.0f
    };

    DrawTexturePro(
        mario,
        MarioTextureArea,
        MarioDestinationArea,
        MarioOrigin,
        gRotation,
        WHITE
    );

    //Coin
    Vector2 coinPos = { gPosition.x + cos(gAngle) * 200, gPosition.y + cos(gAngle) * 200 };

    Rectangle CnTextureArea = {
        0.0f, 0.0f,
        static_cast<float>(coin.width),
        static_cast<float>(coin.height)
    };

    Rectangle CnDestinationArea = {
        coinPos.x,
        coinPos.y,
        75.0f,
        42.0f
    };


    DrawTexturePro(
        coin,
        CnTextureArea,
        CnDestinationArea,
        {0,0},
        0.0f,
        WHITE
    );

    //Koopa
    Rectangle KoopaTextureArea = {
        0.0f, 0.0f,
        static_cast<float>(koopa.width),
        static_cast<float>(koopa.height)
    };

    Rectangle KoopaDestinationArea = {
        KoopaPos.x,
        KoopaPos.y,
        120.0f,
        120.0f
    };

    DrawTexturePro(
        koopa,
        KoopaTextureArea,
        KoopaDestinationArea,
        {0,0},
        0.0f,
        WHITE
    );


    //update bg color
    Color BgColor;
    if (BgState == 1) {
        BgColor = ColorFromHex("#DFC5FE");
    } else {
        BgColor = ColorFromHex("#FFB6C1");
    }

    ClearBackground(BgColor);

    EndDrawing();
}

void shutdown() 
{ 
    CloseWindow();
}

int main(void)
{
    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        update();
        render();
    }

    shutdown();

    return 0;
}