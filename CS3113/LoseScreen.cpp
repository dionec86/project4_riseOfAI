#include "LoseScreen.h"

LoseScreen::LoseScreen()                                      : Scene{ {0.0f}, nullptr} {}
LoseScreen::LoseScreen(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode} {}

LoseScreen::~LoseScreen() { shutdown(); }

void LoseScreen::initialise()
{
    mGameState.nextSceneID = NO_SCENE;

    mGameState.bgTexture = LoadTexture("assets/game/loseScreen.png");

    mGameState.bgm = LoadMusicStream("assets/game/Fuzzball Parade.mp3");
    SetMusicVolume(mGameState.bgm, 1.5f);
    PlayMusicStream(mGameState.bgm);
}

void LoseScreen::update(float deltaTime)
{
    UpdateMusicStream(mGameState.bgm);
}

void LoseScreen::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));
}

void LoseScreen::shutdown()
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