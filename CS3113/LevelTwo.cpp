#include "LevelTwo.h"

LevelTwo::LevelTwo()                                      : Scene{ {0.0f}, nullptr} {}
LevelTwo::LevelTwo(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode} {}

LevelTwo::~LevelTwo() { shutdown(); }

void LevelTwo::initialise()
{
    spawnPoint = {mOrigin.x + TILE_DIMENSION, mOrigin.y + 4 * TILE_DIMENSION };

    mGameState.nextSceneID = NO_SCENE;

    mGameState.bgTexture = LoadTexture("assets/spiritedAway/foodStall.png");

    mGameState.bgm = LoadMusicStream("assets/game/Fuzzball Parade.mp3");
    SetMusicVolume(mGameState.bgm, 1.5f);
    PlayMusicStream(mGameState.bgm);

    /*
        ----------- MAP -----------
    */
    mGameState.map = new Map(
        LEVEL_WIDTH, LEVEL_HEIGHT,   // map grid cols & rows
        (unsigned int *) mLevelData, // grid data
        "assets/game/levelTwo/blocks2.png",   // texture filepath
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

    // Assets from @see https://sscary.itch.io/the-adventurer-female
    mGameState.protagonist = new Entity(
        { spawnPoint.x, spawnPoint.y}, // position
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

void LevelTwo::update(float deltaTime)
{
    UpdateMusicStream(mGameState.bgm);

    mGameState.protagonist->update(
        deltaTime,                  // delta time / fixed timestep
        nullptr,                    // player
        mGameState.map,             // map
        mGameState.enemies,        // collidable entities
        (LEVEL_WIDTH * TILE_DIMENSION)
    );
    for (Entity* enemy : mGameState.enemies) {
        enemy->update(
            deltaTime,                  // delta time / fixed timestep
            mGameState.protagonist,     // player
            nullptr,                    // map
            {},                         // collidable entities
            (LEVEL_WIDTH * TILE_DIMENSION) // screen width
        );
    }

    if (mGameState.protagonist->getPosition().y > END_GAME_THRESHOLD)
    {
        --lives;
        mGameState.protagonist->setPosition(spawnPoint);
        PlaySound(mGameState.hitSound);
    }
    // if (mGameState.protagonist->getPosition().y < 0)
    // {
    //     PlaySound(mGameState.keySound);
    //     mGameState.nextSceneID = LEVEL_THREE;
    // }
}

void LevelTwo::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));

    mGameState.protagonist->render();
    for (Entity* enemy : mGameState.enemies) {
        enemy->render();
    }
    // mGameState.map->render();
}

void LevelTwo::shutdown()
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
