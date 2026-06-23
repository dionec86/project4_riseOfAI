#include "LevelOne.h"

LevelOne::LevelOne()                                      : Scene{ {0.0f}, nullptr} {}
LevelOne::LevelOne(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode} {}

LevelOne::~LevelOne() { shutdown(); }

void LevelOne::initialise()
{
    spawnPoint = mOrigin;

    mGameState.nextSceneID = NO_SCENE;

    mGameState.bgTexture = LoadTexture("assets/game/levelOne/background.png");

    mGameState.bgm = LoadMusicStream("assets/game/Fuzzball Parade.mp3");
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

    // Assets from @see https://sscary.itch.io/the-adventurer-female
    mGameState.protagonist = new Entity(
        { spawnPoint.x, spawnPoint.y }, // position
        { 45.0f, 45.0f },                         // scale
        "assets/game/basketSheet.png",                      // texture file address
        ATLAS,                                       // single image or atlas?
        { 2, 4 },                                    // atlas dimensions
        basketAnimationAtlas,                       // actual atlas
        PLAYER                                       // entity type
    );

    mGameState.protagonist->setJumpingPower(500.0f);
    mGameState.protagonist->setColliderDimensions(
        { mGameState.protagonist->getScale().x,
          mGameState.protagonist->getScale().y }
    );
    mGameState.protagonist->setAcceleration({ 0.0f, ACCELERATION_OF_GRAVITY });

    /*
        ----------- MOBS -----------
    */

    float cockroachWidth = 70.0f;
    float cockroachHeightRatio = 0.6f;


    mGameState.enemies.push_back(new Entity(
        { mOrigin.x - 8.5f * TILE_DIMENSION, 
            mOrigin.y - 2.3f * TILE_DIMENSION},                     // position
        { cockroachWidth, cockroachWidth * cockroachHeightRatio },  // scale
        "assets/game/cockroachR.png",                                // texture file address
        MOB                                                         // entity type
    ) );
    mGameState.enemies[0]->setAIType(PATROLLER);
    mGameState.enemies[0]->setLeftBoundary( mOrigin.x - 9.2f * TILE_DIMENSION);
    mGameState.enemies[0]->setRightBoundary( mOrigin.x - 7.5f * TILE_DIMENSION);
    mGameState.enemies[0]->moveRight();

    mGameState.enemies.push_back(new Entity(
        { mOrigin.x + 8.0f * TILE_DIMENSION, 
            mOrigin.y - 2.3f * TILE_DIMENSION},                     // position
        { cockroachWidth, cockroachWidth * cockroachHeightRatio },  // scale
        "assets/game/cockroachL.png",                                // texture file address
        MOB                                                         // entity type
    ) );
    mGameState.enemies[1]->setAIType(PATROLLER);
    mGameState.enemies[1]->setLeftBoundary( mOrigin.x + 6.5f * TILE_DIMENSION);
    mGameState.enemies[1]->setRightBoundary( mOrigin.x + 9.0f * TILE_DIMENSION);
    mGameState.enemies[1]->moveLeft();

    for (Entity* enemy : mGameState.enemies) {
        enemy->setColliderDimensions({cockroachWidth / 2, 
                                        cockroachWidth / 4 * cockroachHeightRatio});
        enemy->setSpeed(70.0f);
    }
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

    if (mGameState.protagonist->getPosition().y < 0)
    {
        PlaySound(mGameState.keySound);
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