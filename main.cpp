/**
* Author: Dione Cheung
* Assignment: Entering Spirited Away
* Date due: June 30th, 1:00pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

/*
Citation of AI Use:
I used chatGpt in the project for the below purposes:
- Fixing errors/bugs (e.g. animation and camera)
- Simplifying camera control using min(), max()
*/

#include "CS3113/StartScreen.h"

// Global Constants
constexpr int SCREEN_WIDTH = 1000, SCREEN_HEIGHT = 600, FPS = 120;

constexpr Vector2 ORIGIN = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 };

constexpr float FIXED_TIMESTEP = 1.0f / 60.0f;

// Global Variables
AppStatus gAppStatus     = RUNNING;
float     gPreviousTicks = 0.0f, gTimeAccumulator = 0.0f;

Camera2D gCamera = { 0 };
Scene                     *gCurrentScene = nullptr;
std::map<SceneID, Scene *> gLevels       = {};

Texture2D gHeartTexture;
Music bgm;

// Function Declarations
void switchToScene(Scene *scene);
void initialise();
void processInput();
void update();
void render();
void shutdown();

void renderBackground(const Texture2D *texture)
{
    Rectangle textureArea = {
        0.0f, 0.0f,
        static_cast<float>(texture->width),
        static_cast<float>(texture->height)
    };

    Rectangle destinationArea = {
        ORIGIN.x,
        ORIGIN.y,
        static_cast<float>(SCREEN_WIDTH),
        static_cast<float>(SCREEN_HEIGHT)
    };

    Vector2 originOffset = {
        static_cast<float>(SCREEN_WIDTH) / 2.0f,
        static_cast<float>(SCREEN_HEIGHT) / 2.0f
    };

    DrawTexturePro(
        *texture,
        textureArea, destinationArea, originOffset,
        0.0f, WHITE
    );
}

void renderLives(const Texture2D *texture, int lives, float size)
{
    float widthRatio = 1.2f;
    for (int i = 0; i < lives; ++i) {
        Rectangle textureArea = {
            0.0f, 0.0f,
            static_cast<float>(texture->width),
            static_cast<float>(texture->height)
        };
        Rectangle destinationArea = {
            size * widthRatio - 10.0f + i * (size * widthRatio + 10),
            size,
            size * widthRatio,
            size
        };

        Vector2 originOffset = {
            size * widthRatio / 2,
            size / 2
        };

        DrawTexturePro(
            *texture,
            textureArea, destinationArea, originOffset,
            0.0f, WHITE
        );
    }
}

void switchToScene(Scene *scene)
{
    if (gCurrentScene) gCurrentScene->shutdown();
    gCurrentScene = scene;
    gCurrentScene->initialise();
    
    printf("current scene: %d\n", (int) gCurrentScene->getState().nextSceneID);

    if (gCurrentScene->getState().protagonist != nullptr) 
        gCamera.target = gCurrentScene->getState().protagonist->getPosition();
    else gCamera.target = ORIGIN;

}

void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Entering Spirited Away");
    InitAudioDevice();

    gHeartTexture = LoadTexture("assets/game/heart.png");

    bgm = LoadMusicStream("assets/audio/bgm.mp3");
    SetMusicVolume(bgm, 1.5f);
    PlayMusicStream(bgm);

    gLevels[START] = new StartScreen(ORIGIN, "#faff6c");
    gLevels[WIN] = new WinScreen(ORIGIN, "#43f952");
    gLevels[LEVEL_ONE] = new LevelOne(ORIGIN, "#011627");
    gLevels[LEVEL_TWO] = new LevelTwo(ORIGIN, "#ff0004");
    gLevels[LEVEL_THREE] = new LevelThree(ORIGIN, "#3bffeb");
 
    switchToScene(gLevels[START]);

    gCamera.offset   = ORIGIN;
    gCamera.rotation = 0.0f;
    gCamera.zoom     = 1.0f;

    SetTargetFPS(FPS);
}

void processInput()
{
    /*
        ----------- SCENE-SWITCHING -----------
    */

    // Going to levels by numbers
    if (IsKeyDown(KEY_ZERO) && gCurrentScene != gLevels[START])
        switchToScene(gLevels[START]);
    else if (IsKeyDown(KEY_ONE) && gCurrentScene != gLevels[LEVEL_ONE])
        switchToScene(gLevels[LEVEL_ONE]);
    else if (IsKeyDown(KEY_TWO) && gCurrentScene != gLevels[LEVEL_TWO])
        switchToScene(gLevels[LEVEL_TWO]);
    else if (IsKeyDown(KEY_THREE) && gCurrentScene != gLevels[LEVEL_THREE])
        switchToScene(gLevels[LEVEL_THREE]);
    else if (IsKeyDown(KEY_FOUR) && gCurrentScene != gLevels[LOSE])
        switchToScene(gLevels[LOSE]);
    else if (IsKeyDown(KEY_FIVE) && gCurrentScene != gLevels[WIN])
        switchToScene(gLevels[WIN]);

    if (IsKeyDown(KEY_ENTER) && gCurrentScene == gLevels[START])
        switchToScene(gLevels[LEVEL_ONE]);


    /*
        ----------- MOVEMENT CONTROLS -----------
    */
    if (gCurrentScene->getState().protagonist != nullptr) {
        gCurrentScene->getState().protagonist->resetMovement();
        if (IsKeyDown(KEY_A)){
            gCurrentScene->getState().protagonist->moveLeft(); 
            PlaySound(gCurrentScene->getState().shuffleSound);
        }
        else if (IsKeyDown(KEY_D)){
            gCurrentScene->getState().protagonist->moveRight();
            PlaySound(gCurrentScene->getState().shuffleSound);
        }
        // else 
        if (IsKeyDown(KEY_W))
            gCurrentScene->getState().protagonist->moveUp();
        else if (IsKeyDown(KEY_S))
            gCurrentScene->getState().protagonist->moveDown();

        // if (IsKeyPressed(KEY_W)
            // gCurrentScene->getState().protagonist->isCollidingBottom())
        // {
        //     gCurrentScene->getState().protagonist->jump();
        //     PlaySound(gCurrentScene->getState().jumpSound);
        // }

        if (GetLength(gCurrentScene->getState().protagonist->getMovement()) > 1.0f){
            gCurrentScene->getState().protagonist->normaliseMovement();}
    }

    if (IsKeyPressed(KEY_Q) || WindowShouldClose()) gAppStatus = TERMINATED;
}

void update()
{
    float ticks     = (float) GetTime();
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks  = ticks;

    deltaTime += gTimeAccumulator;

    if (deltaTime < FIXED_TIMESTEP)
    {
        gTimeAccumulator = deltaTime;
        return;
    }

    while (deltaTime >= FIXED_TIMESTEP)
    {
        UpdateMusicStream(bgm);
        gCurrentScene->update(FIXED_TIMESTEP);
        deltaTime -= FIXED_TIMESTEP;

        // Scene logic
        // if (gCurrentScene == gLevels[START]) lives = maxLives;
        // if (lives <= 0 && gCurrentScene != gLevels[LOSE])
        // { 
        //     switchToScene(gLevels[LOSE]);
        // }


        /* –––––––––CAMERA CONTROL––––––––– */

        gCamera.zoom     = 1.0f;
        /* The below algorithm is adapted from ChatGPT */
        if (gCurrentScene == gLevels[LEVEL_ONE] || 
            gCurrentScene == gLevels[LEVEL_TWO] ||
            gCurrentScene == gLevels[LEVEL_THREE]) 
            {
                gCamera.zoom     = 1.3f;
                float halfCameraWidth  = (GetScreenWidth()  / gCamera.zoom) / 2.0f;
                float halfCameraHeight = (GetScreenHeight() / gCamera.zoom) / 2.0f;
                Vector2 cameraTarget = { 
                std::max(gCurrentScene->getState().map->getLeftBoundary() + halfCameraWidth,
                    std::min(gCurrentScene->getState().protagonist->getPosition().x, 
                    gCurrentScene->getState().map->getRightBoundary() - halfCameraWidth)), 
                std::max(
                    gCurrentScene->getState().map->getTopBoundary() + halfCameraHeight,
                    std::min(gCurrentScene->getState().protagonist->getPosition().y, 
                    (gCurrentScene->getState().map->getBottomBoundary() - halfCameraHeight)))
                };
                panCamera(&gCamera, &cameraTarget);
            }
    }
}

void render()
{
    BeginDrawing();
    BeginMode2D(gCamera);

    renderBackground(&gCurrentScene->getState().bgTexture); 
    gCurrentScene->render();
    EndMode2D();

    // if (gCurrentScene == gLevels[LEVEL_ONE] || 
    //     gCurrentScene == gLevels[LEVEL_TWO] ||
    //     gCurrentScene == gLevels[LEVEL_THREE]) {
    //         renderLives(&gHeartTexture, lives, 40.0f);
    //     }

    EndDrawing();
}

void shutdown()
{
    UnloadMusicStream(bgm);
    for (std::pair<const SceneID, Scene *> &entry : gLevels)
        delete entry.second;
    gLevels.clear();

    CloseAudioDevice();
    CloseWindow();
}

int main(void)
{
        initialise();

    while (gAppStatus == RUNNING)
    {
        // LOG("start of running looop");
        processInput();
        // LOG("Herew1");
        update();
        // LOG("BLAFO");
        if (gCurrentScene->getState().nextSceneID != NO_SCENE)
        {
            LOG("get out!");
            SceneID id = gCurrentScene->getState().nextSceneID;
            LOG("next scene id:");
            LOG(id);
            switchToScene(gLevels[id]);
        }

        render();
    }

    shutdown();

    return 0;
}
