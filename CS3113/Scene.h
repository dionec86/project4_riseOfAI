#ifndef SCENE_H
#define SCENE_H

#include "Entity.h"

struct GameState
{
    Entity* protagonist = nullptr;
    Entity* key;
    std::vector<Entity*> objects;
    Map    *map;
    Texture2D bgTexture;

    Sound shuffleSound = LoadSound("assets/audio/shuffle.mp3");

    SceneID nextSceneID;
};

class Scene
{
protected:
    GameState   mGameState;
    Vector2     mOrigin;
    const char *mBGColourHexCode = "#000000";

public:
    Scene();
    Scene(Vector2 origin, const char *bgHexCode);

    virtual void initialise() = 0;
    virtual void update(float deltaTime) = 0;
    virtual void render() = 0;
    virtual void shutdown() = 0;
    virtual ~Scene() = default;

    // GameState   getState()           const { return mGameState;        }
    GameState&   getState()            { return mGameState;        }
    Vector2     getOrigin()          const { return mOrigin;           }
    const char *getBGColourHexCode() const { return mBGColourHexCode; }
};

#endif // SCENE_H
