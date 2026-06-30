#include "LevelThree.h"

LevelThree::LevelThree()                                      : Scene{ {0.0f}, nullptr} {}
LevelThree::LevelThree(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode} {}

LevelThree::~LevelThree() { shutdown(); }

void LevelThree::initialise()
{
    spawnPoint = {mOrigin.x, mOrigin.y + 3 * TILE_DIMENSION};

    mGameState.nextSceneID = NO_SCENE;

    mGameState.bgTexture = LoadTexture("assets/spiritedAway/basement.png");

    /*
        ----------- MAP -----------
    */
    mGameState.map = new Map(
        LEVEL_WIDTH, LEVEL_HEIGHT,   // map grid cols & rows
        (unsigned int *) mLevelData, // grid data
        "assets/game/levelThree/blocks3.png",   // texture filepath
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

    /*
        ----------- OBJECTS -----------
    */

    float cockroachWidth = 70.0f;
    float cockroachHeightRatio = 0.6f;

    // Top left
    mGameState.objects.push_back(new Entity(
        { mOrigin.x - 8.5f * TILE_DIMENSION, 
            mOrigin.y - 2.3f * TILE_DIMENSION},                     // position
        { cockroachWidth, cockroachWidth * cockroachHeightRatio },  // scale
        "assets/game/cockroachR.png",                                // texture file address
        MOB                                                         // entity type
    ) );
    mGameState.objects[0]->setAIType(PATROLLER);
    mGameState.objects[0]->setLeftBoundary( mOrigin.x - 9.2f * TILE_DIMENSION);
    mGameState.objects[0]->setRightBoundary( mOrigin.x - 8.3f * TILE_DIMENSION);
    mGameState.objects[0]->moveRight();
    mGameState.objects[0]->setSpeed(40.0f);

    // Bottom right
    mGameState.objects.push_back(new Entity(
        { mOrigin.x + 8.0f * TILE_DIMENSION, 
            mOrigin.y + 3.7f * TILE_DIMENSION},                     // position
        { cockroachWidth, cockroachWidth * cockroachHeightRatio },  // scale
        "assets/game/cockroachL.png",                                // texture file address
        MOB                                                         // entity type
    ) );
    mGameState.objects[1]->setAIType(PATROLLER);
    mGameState.objects[1]->setLeftBoundary( mOrigin.x + 6.5f * TILE_DIMENSION);
    mGameState.objects[1]->setRightBoundary( mOrigin.x + 9.2f * TILE_DIMENSION);
    mGameState.objects[1]->moveRight();
    mGameState.objects[1]->setSpeed(60.0f);

    // Bottom left
    mGameState.objects.push_back(new Entity(
        { mOrigin.x - 8.5f * TILE_DIMENSION, 
            mOrigin.y + 3.7f * TILE_DIMENSION},                     // position
        { cockroachWidth, cockroachWidth * cockroachHeightRatio },  // scale
        "assets/game/cockroachR.png",                                // texture file address
        MOB                                                         // entity type
    ) );
    mGameState.objects[2]->setAIType(CHARGER);
    mGameState.objects[2]->setLeftBoundary( mOrigin.x - 9.2f * TILE_DIMENSION);
    mGameState.objects[2]->setRightBoundary( mOrigin.x - 4.5f * TILE_DIMENSION);
    mGameState.objects[2]->moveRight();
    mGameState.objects[2]->setSpeed(60.0f);

    // Top center
    mGameState.objects.push_back(new Entity(
        { mOrigin.x + 1 * TILE_DIMENSION, 
            mOrigin.y - 3.3f * TILE_DIMENSION},                     // position
        { cockroachWidth, cockroachWidth * cockroachHeightRatio },  // scale
        "assets/game/cockroachR.png",                                // texture file address
        MOB                                                         // entity type
    ) );
    mGameState.objects[3]->setAIType(LERPER);
    mGameState.objects[3]->setLeftBoundary( mOrigin.x - 1.5f * TILE_DIMENSION);
    mGameState.objects[3]->setRightBoundary( mOrigin.x + 2.5f * TILE_DIMENSION);
    // mGameState.objects[3]->moveRight();

    for (Entity* enemy : mGameState.objects) {
        enemy->setColliderDimensions({cockroachWidth / 2, 
                                        cockroachWidth / 4 * cockroachHeightRatio});
    }
}

void LevelThree::update(float deltaTime)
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

    // if (mGameState.protagonist->getPosition().y < 0)
    // {
    //     PlaySound(mGameState.keySound);
    //     mGameState.nextSceneID = WIN;
    // }
}

void LevelThree::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));

    mGameState.protagonist->render();
    for (Entity* object : mGameState.objects) {
        object->render();
    }
    mGameState.map->render();
}

void LevelThree::shutdown()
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
