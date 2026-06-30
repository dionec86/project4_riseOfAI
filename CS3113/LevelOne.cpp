#include "LevelOne.h"

LevelOne::LevelOne()                                      : Scene{ {0.0f}, nullptr} {}
LevelOne::LevelOne(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode} {}

LevelOne::~LevelOne() { shutdown(); }

void LevelOne::initialise()
{
    spawnPoint = {mOrigin.x, mOrigin.y + 50.0f};

    mGameState.nextSceneID = NO_SCENE;

    mGameState.bgTexture = LoadTexture("assets/spiritedAway/bridge.png");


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

void LevelOne::update(float deltaTime)
{
//     UpdateMusicStream(mGameState.bgm);

    mGameState.protagonist->update(
        deltaTime,                  // delta time / fixed timestep
        nullptr,                    // player
        mGameState.map,             // map
        mGameState.objects,        // collidable entities
        (LEVEL_WIDTH * TILE_DIMENSION)
    );

    // if (mGameState.protagonist->getPosition().y > END_GAME_THRESHOLD)
    // {
    //     --lives;
    //     mGameState.protagonist->setPosition(spawnPoint);
    //     PlaySound(mGameState.hitSound);
    // }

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
    for (Entity* object : mGameState.objects) {
        object->render();
    }
    // mGameState.map->render();
}

void LevelOne::shutdown()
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
    // UnloadMusicStream(mGameState.bgm);
    // mGameState.bgm = {};
    // UnloadSound(mGameState.jumpSound);
    // mGameState.jumpSound = {};
    // UnloadSound(mGameState.hitSound);
    // mGameState.hitSound = {};
    // UnloadSound(mGameState.keySound);
    // mGameState.keySound = {};
    
}