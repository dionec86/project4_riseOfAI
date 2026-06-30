#include "WinScreen.h"

WinScreen::WinScreen()                                      : Scene{ {0.0f}, nullptr} {}
WinScreen::WinScreen(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode} {}

WinScreen::~WinScreen() { shutdown(); }

void WinScreen::initialise()
{
    mGameState.nextSceneID = NO_SCENE;

    mGameState.bgTexture = LoadTexture("assets/spiritedAway/finale.png");

}

void WinScreen::update(float deltaTime)
{
}

void WinScreen::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));
}

void WinScreen::shutdown()
{
}