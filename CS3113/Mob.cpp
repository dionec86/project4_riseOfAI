#include "Mob.h"

Mob::Mob(Vector2 position, AIType aiType, float leftBoundary, float rightBoundary ) : 
mAIType{aiType}, mLeftBoundary{leftBoundary}, mRightBoundary{rightBoundary}
{
  Entity::setPosition(position); 
}



void Mob::AIWander() { moveLeft(); }

void Mob::AIFollow(Entity *target)
{
    switch (mAIState)
    {
    case IDLE:
        if (Vector2Distance(mPosition, target->getPosition()) < 250.0f)
            mAIState = WALKING;
        break;

    case WALKING:
        // Depending on where the player is in respect to their x-position
        // Change direction of the enemy
        if (mPosition.x > target->getPosition().x)
            moveLeft();
        else
            moveRight();

    default:
        break;
    }
}

void Mob::AIActivate(Entity *target)
{
    switch (mAIType)
    {
    // case WANDERER:
    //     AIWander();
    //     break;

    case FOLLOWER:
        AIFollow(target);
        break;

    default:
        break;
    }
}