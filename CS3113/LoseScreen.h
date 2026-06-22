#ifndef LOSE_SCREEN
#define LOSE_SCREEN

#include "LevelTwo.h"


class LoseScreen : public Scene
{
private:

public:
    LoseScreen();
    LoseScreen(Vector2 origin, const char *bgHexCode);
    ~LoseScreen();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
};

#endif // LOSE_SCREEN