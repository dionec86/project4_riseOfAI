#include "StartScreen.h"

StartScreen::StartScreen()                                      : Scene{ {0.0f}, nullptr} {}
StartScreen::StartScreen(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode} {}

StartScreen::~StartScreen() { shutdown(); }

void StartScreen::initialise()
{
    mGameState.nextSceneID = NO_SCENE;

    mGameState.bgTexture = LoadTexture("assets/spiritedAway/poster.png");

}

void StartScreen::update(float deltaTime)
{
}

void StartScreen::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));
}

void StartScreen::shutdown()
{
    
}