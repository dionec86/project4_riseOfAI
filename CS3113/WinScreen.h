#ifndef WIN_SCREEN
#define WIN_SCREEN

#include "LevelTwo.h"


class WinScreen : public Scene
{
private:

public:
    WinScreen();
    WinScreen(Vector2 origin, const char *bgHexCode);
    ~WinScreen();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
};

#endif // WIN_SCREEN