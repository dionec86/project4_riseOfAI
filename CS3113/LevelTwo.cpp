#include "LevelTwo.h"

LevelTwo::LevelTwo()                                      : Scene{ {0.0f}, nullptr} {}
LevelTwo::LevelTwo(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode} {}

LevelTwo::~LevelTwo() { shutdown(); }

void LevelTwo::initialise()
{
    spawnPoint = {mOrigin.x + TILE_DIMENSION, mOrigin.y + 4 * TILE_DIMENSION };

    mGameState.nextSceneID = NO_SCENE;

    mGameState.bgTexture = LoadTexture("assets/spiritedAway/foodStall.png");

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

    std::map<Direction, std::vector<int>> spriteAnimationAtlas = {
        { LEFT,    {0, 1, 2, 3} },
        { RIGHT, { 4, 5, 6, 7} },
        { UP, {8, 9, 10, 11} },
        { DOWN, {0, 1, 2, 3} },
    };
    
    mGameState.protagonist = new Entity(
        { spawnPoint.x, spawnPoint.y }, // position
        { 35.0f, 40.0f },                         // scale
        "assets/spiritedAway/spriteSheet.png",                      // texture file address
        ATLAS,                                       // single image or atlas?
        { 3, 4 },                                    // atlas dimensions
        spriteAnimationAtlas,                       // actual atlas
        PLAYER                                       // entity type
    );

    // mGameState.protagonist->setJumpingPower(500.0f);
    mGameState.protagonist->setColliderDimensions(
        { mGameState.protagonist->getScale().x,
          mGameState.protagonist->getScale().y }
    );
    mGameState.protagonist->setAcceleration({ 0.0f, 0.0f });

    
}

void LevelTwo::update(float deltaTime)
{
    mGameState.protagonist->update(
        deltaTime,                  // delta time / fixed timestep
        nullptr,                    // player
        mGameState.map,             // map
        mGameState.objects,        // collidable entities
        (LEVEL_WIDTH * TILE_DIMENSION)
    );
    for (Entity* enemy : mGameState.objects) {
        enemy->update(
            deltaTime,                  // delta time / fixed timestep
            mGameState.protagonist,     // player
            nullptr,                    // map
            {},                         // collidable entities
            (LEVEL_WIDTH * TILE_DIMENSION) // screen width
        );
    }

    if (mGameState.protagonist->getPosition().x < 0)
    {
        mGameState.nextSceneID = LEVEL_ONE;
    }
    if (mGameState.protagonist->getPosition().x > GetScreenWidth())
    {
        mGameState.nextSceneID = LEVEL_THREE;
    }

}

void LevelTwo::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));

    mGameState.protagonist->render();
    for (Entity* enemy : mGameState.objects) {
        enemy->render();
    }
    // mGameState.map->render();
}

void LevelTwo::shutdown()
{
    delete mGameState.protagonist;
    mGameState.protagonist = nullptr;
    for (size_t i = 0; i < mGameState.objects.size(); i++)
    {
        delete mGameState.objects[0];
        mGameState.objects[0] = nullptr;
    }
    delete mGameState.map;
    mGameState.map = nullptr;

    UnloadSound(mGameState.shuffleSound);
    mGameState.shuffleSound = {};
    
}
