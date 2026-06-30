#include "StartScreen.h"

StartScreen::StartScreen()                                      : Scene{ {0.0f}, nullptr} {}
StartScreen::StartScreen(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode} {}

StartScreen::~StartScreen() { shutdown(); }

void StartScreen::initialise()
{
    mGameState.nextSceneID = NO_SCENE;

    mGameState.bgTexture = LoadTexture("assets/spiritedAway/poster.png");

    mGameState.bgm = LoadMusicStream("assets/game/Fuzzball Parade.mp3");
    SetMusicVolume(mGameState.bgm, 1.5f);
    PlayMusicStream(mGameState.bgm);
}

void StartScreen::update(float deltaTime)
{
    UpdateMusicStream(mGameState.bgm);
}

void StartScreen::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));
}

void StartScreen::shutdown()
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