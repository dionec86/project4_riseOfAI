#include "LevelOne.h"

LevelOne::LevelOne()                                      : Scene{ {0.0f}, nullptr} {}
LevelOne::LevelOne(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode} {}

LevelOne::~LevelOne() { shutdown(); }

void LevelOne::initialise()
{
    spawnPoint = {mOrigin.x, mOrigin.y + 50.0f};

    mGameState.nextSceneID = NO_SCENE;

    mGameState.bgTexture = LoadTexture("assets/spiritedAway/bridge.png");

    mGameState.bgm = LoadMusicStream("assets/audio/bgm.wav");
    SetMusicVolume(mGameState.bgm, 1.5f);
    PlayMusicStream(mGameState.bgm);

    /*
        ----------- MAP -----------
    */
    mGameState.map = new Map(
        LEVEL_WIDTH, LEVEL_HEIGHT,   // map grid cols & rows
        (unsigned int *) mLevelData, // grid data
        "assets/game/levelOne/blocks.png",   // texture filepath
        TILE_DIMENSION,              // tile size
        3, 1,                        // texture cols & rows
        mOrigin                      // in-game origin
    );

    /*
        ----------- PROTAGONIST -----------
    */

    std::map<AnimationState, std::vector<int>> basketAnimationAtlas = {
        { IDLEA,    { 4, 5} },
        { MOVING, { 0, 1, 2, 3} },
        { JUMPING, { 0 } },
        { HIT,     { 6, 7 } },
    };

    
    // mGameState.protagonist = new Entity(
    //     { spawnPoint.x, spawnPoint.y }, // position
    //     { 45.0f, 45.0f },                         // scale
    //     "assets/game/basketSheet.png",                      // texture file address
    //     ATLAS,                                       // single image or atlas?
    //     { 2, 4 },                                    // atlas dimensions
    //     basketAnimationAtlas,                       // actual atlas
    //     PLAYER                                       // entity type
    // );

     mGameState.protagonist = new Entity(
        { spawnPoint.x, spawnPoint.y }, // position
        { 30.0f, 30.0f },                         // scale
        "assets/spiritedAway/sprite.png",                      // texture file address
        PLAYER                                       // entity type
    );

    mGameState.protagonist->setJumpingPower(500.0f);
    mGameState.protagonist->setColliderDimensions(
        { mGameState.protagonist->getScale().x,
          mGameState.protagonist->getScale().y }
    );
    mGameState.protagonist->setAcceleration({ 0.0f, 0.0f });

}

void LevelOne::update(float deltaTime)
{
    UpdateMusicStream(mGameState.bgm);

    mGameState.protagonist->update(
        deltaTime,                  // delta time / fixed timestep
        nullptr,                    // player
        mGameState.map,             // map
        mGameState.enemies,        // collidable entities
        (LEVEL_WIDTH * TILE_DIMENSION)
    );

    if (mGameState.protagonist->getPosition().y > END_GAME_THRESHOLD)
    {
        --lives;
        mGameState.protagonist->setPosition(spawnPoint);
        PlaySound(mGameState.hitSound);
    }

    if (mGameState.protagonist->getPosition().y > GetScreenHeight())
    {
        // PlaySound(mGameState.keySound);
        mGameState.nextSceneID = LEVEL_TWO;
    }
}

void LevelOne::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));

    mGameState.protagonist->render();
    for (Entity* enemy : mGameState.enemies) {
        enemy->render();
    }
    mGameState.map->render();
}

void LevelOne::shutdown()
{
    delete mGameState.protagonist;
    mGameState.protagonist = nullptr;

    for (size_t i = 0; i < mGameState.enemies.size(); i++)
    {
        delete mGameState.enemies[0];
        mGameState.enemies[0] = nullptr;
    }
    
    delete mGameState.map;
    mGameState.map = nullptr;

    UnloadMusicStream(mGameState.bgm);
    mGameState.bgm = {};
    UnloadSound(mGameState.jumpSound);
    mGameState.jumpSound = {};
    UnloadSound(mGameState.hitSound);
    mGameState.hitSound = {};
    UnloadSound(mGameState.keySound);
    mGameState.keySound = {};
    
}