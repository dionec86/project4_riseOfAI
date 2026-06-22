#ifndef START_SCREEN
#define START_SCREEN

#include "LevelThree.h"
#include "LoseScreen.h"
#include "WinScreen.h"


class StartScreen : public Scene
{
private:

public:
    StartScreen();
    StartScreen(Vector2 origin, const char *bgHexCode);
    ~StartScreen();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
};

#endif // START_SCREEN