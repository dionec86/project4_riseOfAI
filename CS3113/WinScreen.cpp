#include "WinScreen.h"

WinScreen::WinScreen()                                      : Scene{ {0.0f}, nullptr} {}
WinScreen::WinScreen(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode} {}

WinScreen::~WinScreen() { shutdown(); }

void WinScreen::initialise()
{
    mGameState.nextSceneID = NO_SCENE;

    mGameState.bgTexture = LoadTexture("assets/game/winScreen.png");

    mGameState.bgm = LoadMusicStream("assets/game/Fuzzball Parade.mp3");
    SetMusicVolume(mGameState.bgm, 1.5f);
    PlayMusicStream(mGameState.bgm);
}

void WinScreen::update(float deltaTime)
{
    UpdateMusicStream(mGameState.bgm);
}

void WinScreen::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));
}

void WinScreen::shutdown()
{
    UnloadMusicStream(mGameState.bgm);
    mGameState.bgm = {};
    UnloadSound(mGameState.jumpSound);
    mGameState.jumpSound = {};
    UnloadSound(mGameState.hitSound);
    mGameState.hitSound = {};
    UnloadSound(mGameState.keySound);
    mGameState.keySound = {};
    
}