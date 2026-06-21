#ifndef MOB_H
#define MOB_H

#include "Entity.h"

enum AIState        { WALKING, IDLE, FOLLOWING           };

class Mob : public Entity
{
private:
    AIType  mAIType;
    AIState mAIState;
    float mLeftBoundary;
    float mRightBoundary;

public:

    Mob(Vector2 position, AIType aiType, float leftBoundary, float rightBoundary);
    void AIActivate(Entity *target);
    void AIWander();
    void AIFollow(Entity *target);

    AIType      getAIType()                const { return mAIType;                }
    AIState     getAIState()               const { return mAIState;               }

    void setAIState(AIState newState)
        { mAIState = newState;                     }
    void setAIType(AIType newType)
        { mAIType = newType;                       }

};

#endif // MOB_H