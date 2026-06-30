#include "Entity.h"

Entity::Entity()
    : mPosition{ 0.0f, 0.0f }, mMovement{ 0.0f, 0.0f },
      mVelocity{ 0.0f, 0.0f }, mAcceleration{ 0.0f, 0.0f },
      mScale{ DEFAULT_SIZE, DEFAULT_SIZE },
      mColliderDimensions{ DEFAULT_SIZE, DEFAULT_SIZE },
      mTexture{}, mTextureType{ SINGLE }, mAngle{ 0.0f },
      mSpriteSheetDimensions{}, mDirection{ RIGHT }, mAnimationState{ IDLEA }, 
      mDirectionAtlas{ {} }, mAnimationAtlas{ {} }, mAnimationIndices{}, mFrameSpeed{ 0 },
      mEntityType{ NONE }
{}

Entity::Entity(
    Vector2     position,
    Vector2     scale,
    const char *textureFilepath,
    EntityType  entityType
)
    : mPosition{ position }, mVelocity{ 0.0f, 0.0f },
      mAcceleration{ 0.0f, 0.0f }, mScale{ scale }, mMovement{ 0.0f, 0.0f },
      mColliderDimensions{ scale }, mTexture{ LoadTexture(textureFilepath) },
      mTextureType{ SINGLE }, mDirection{ RIGHT }, mAnimationState{ IDLEA }, 
      mDirectionAtlas{ {} }, mAnimationAtlas{ {} },
      mAnimationIndices{}, mFrameSpeed{ 0 }, mSpeed{ DEFAULT_SPEED },
      mAngle{ 0.0f }, mEntityType{ entityType }
{}

Entity::Entity(
    Vector2                               position,
    Vector2                               scale,
    const char                           *textureFilepath,
    TextureType                           textureType,
    Vector2                               spriteSheetDimensions,
    std::map<Direction, std::vector<int>> directionAtlas,
    EntityType                            entityType
)
    : mPosition{ position }, mVelocity{ 0.0f, 0.0f },
      mAcceleration{ 0.0f, 0.0f }, mMovement{ 0.0f, 0.0f }, mScale{ scale },
      mColliderDimensions{ scale }, mTexture{ LoadTexture(textureFilepath) },
      mTextureType{ ATLAS }, mSpriteSheetDimensions{ spriteSheetDimensions },
      mDirectionAtlas{ directionAtlas }, mAnimationAtlas{ {} },
      mDirection{ LEFT }, mAnimationState{ IDLEA }, 
      mAnimationIndices{ directionAtlas.at(LEFT) },
      mFrameSpeed{ DEFAULT_FRAME_SPEED }, mAngle{ 0.0f },
      mSpeed{ DEFAULT_SPEED }, mEntityType{ entityType }
{}

Entity::Entity(
    Vector2                               position,
    Vector2                               scale,
    const char                           *textureFilepath,
    TextureType                           textureType,
    Vector2                               spriteSheetDimensions,
    std::map<AnimationState, std::vector<int>> animationAtlas,
    EntityType                            entityType
)
    : mPosition{ position }, mVelocity{ 0.0f, 0.0f },
      mAcceleration{ 0.0f, 0.0f }, mMovement{ 0.0f, 0.0f }, mScale{ scale },
      mColliderDimensions{ scale }, mTexture{ LoadTexture(textureFilepath) },
      mTextureType{ ATLAS }, mSpriteSheetDimensions{ spriteSheetDimensions },
      mAnimationAtlas{ animationAtlas }, mDirection{ LEFT }, mAnimationState{ IDLEA }, 
      mAnimationIndices{ animationAtlas.at(IDLEA) },
      mFrameSpeed{ DEFAULT_FRAME_SPEED }, mAngle{ 0.0f },
      mSpeed{ DEFAULT_SPEED }, mEntityType{ entityType }
{}


Entity::~Entity()
{
    UnloadTexture(mTexture);
}

// –––––––– ENTITY COLLISIONS ––––––––

void Entity::checkCollisionY(const std::vector<Entity*>& collidableEntities)
{
    for (Entity* collidableEntity : collidableEntities) {
        if (isColliding(collidableEntity))
        {
            float yDistance = fabs(mPosition.y - collidableEntity->mPosition.y);
            float yOverlap  = fabs(
                yDistance - (mColliderDimensions.y / 2.0f) -
                (collidableEntity->mColliderDimensions.y / 2.0f)
            );

            if (yOverlap > 0) { collidableEntity->deactivate(); }

            if (mVelocity.y > 0){
                mPosition.y        -= yOverlap;
                mVelocity.y         = 0;
                mIsCollidingBottom  = true;
            }
            else if (mVelocity.y < 0){
                mPosition.y     += yOverlap;
                mVelocity.y      = 0;
                mIsCollidingTop  = true;
            }
        }
    }
}

void Entity::checkCollisionX(const std::vector<Entity*>& collidableEntities)
{
    for (Entity* collidableEntity : collidableEntities) {
        if (isColliding(collidableEntity))
        {
            float yDistance = fabs(mPosition.y - collidableEntity->mPosition.y);
            float yOverlap  = fabs(yDistance - (mColliderDimensions.y / 2.0f) - (collidableEntity->mColliderDimensions.y / 2.0f));

            if (yOverlap < Y_COLLISION_THRESHOLD) continue;

            float xDistance = fabs(mPosition.x - collidableEntity->mPosition.x);
            float xOverlap  = fabs(xDistance - (mColliderDimensions.x / 2.0f) - (collidableEntity->mColliderDimensions.x / 2.0f));

            if (xOverlap > 0) { --lives; mAnimationState = HIT;}

            if (mVelocity.x > 0) {
                mPosition.x     -= xOverlap + collidableEntity->mPushback;
                mVelocity.x      = 0;
                mIsCollidingRight = true;
            } else if (mVelocity.x < 0) {
                mPosition.x    += xOverlap + collidableEntity->mPushback;
                mVelocity.x     = 0;
                mIsCollidingLeft = true;
            }
        }
    }
}


// –––––––– MAP COLLISIONS ––––––––

void Entity::checkCollisionY(Map *map)
{
    if (map == nullptr) return;

    Vector2 topCentreProbe = { mPosition.x,
                               mPosition.y - (mColliderDimensions.y / 2.0f) };
    Vector2 topLeftProbe   = { mPosition.x - (mColliderDimensions.x / 2.0f),
                               mPosition.y - (mColliderDimensions.y / 2.0f) };
    Vector2 topRightProbe  = { mPosition.x + (mColliderDimensions.x / 2.0f),
                               mPosition.y - (mColliderDimensions.y / 2.0f) };

    Vector2 bottomCentreProbe = {
        mPosition.x, mPosition.y + (mColliderDimensions.y / 2.0f)
    };
    Vector2 bottomLeftProbe  = { mPosition.x - (mColliderDimensions.x / 2.0f),
                                 mPosition.y + (mColliderDimensions.y / 2.0f) };
    Vector2 bottomRightProbe = { mPosition.x + (mColliderDimensions.x / 2.0f),
                                 mPosition.y + (mColliderDimensions.y / 2.0f) };

    float xOverlap = 0.0f;
    float yOverlap = 0.0f;

    // COLLISION ABOVE (jumping upward)
    if ((map->isSolidTileAt(topCentreProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(topLeftProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(topRightProbe, &xOverlap, &yOverlap)) &&
        mVelocity.y < 0.0f)
    {
        mPosition.y     += yOverlap; // push down
        mVelocity.y      = 0.0f;
        mIsCollidingTop  = true;
    }

    // COLLISION BELOW (falling downward)
    if ((map->isSolidTileAt(bottomCentreProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(bottomLeftProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(bottomRightProbe, &xOverlap, &yOverlap)) &&
        mVelocity.y > 0.0f)
    {
        mPosition.y        -= yOverlap; // push up
        mVelocity.y         = 0.0f;
        mIsCollidingBottom  = true;
    }
}

void Entity::checkCollisionX(Map *map)
{
    if (map == nullptr) return;

    Vector2 leftCentreProbe  = { mPosition.x - (mColliderDimensions.x / 2.0f),
                                 mPosition.y };
    Vector2 rightCentreProbe = { mPosition.x + (mColliderDimensions.x / 2.0f),
                                 mPosition.y };

    float xOverlap = 0.0f;
    float yOverlap = 0.0f;

    // COLLISION ON RIGHT (moving right)
    if (map->isSolidTileAt(rightCentreProbe, &xOverlap, &yOverlap) &&
        mVelocity.x > 0.0f && yOverlap >= 0.5f)
    {
        mPosition.x       -= xOverlap * 1.01f; // push left
        mVelocity.x        = 0.0f;
        mIsCollidingRight  = true;
    }

    // COLLISION ON LEFT (moving left)
    if (map->isSolidTileAt(leftCentreProbe, &xOverlap, &yOverlap) &&
        mVelocity.x < 0.0f && yOverlap >= 0.5f)
    {
        mPosition.x      += xOverlap * 1.01f; // push right
        mVelocity.x       = 0.0f;
        mIsCollidingLeft  = true;
    }
}

void Entity::checkEdgeCollision(int screenWidth) {
    if (mPosition.x - mScale.x/2 < 0) {
        mPosition.x = mScale.x/2;
        mAnimationState = HIT;
    }
    if (mPosition.x + mScale.x/2 > screenWidth)
    {
        mPosition.x = screenWidth - mScale.x/2;
        mAnimationState = HIT;
    }
}

bool Entity::isColliding(Entity *other) const
{
    if (!other->isActive() || other == this) return false;

    float xDistance =
        fabs(mPosition.x - other->getPosition().x) -
        ((mColliderDimensions.x + other->getColliderDimensions().x) / 2.0f);
    float yDistance =
        fabs(mPosition.y - other->getPosition().y) -
        ((mColliderDimensions.y + other->getColliderDimensions().y) / 2.0f);

    return xDistance < 0.0f && yDistance < 0.0f;
}

void Entity::animate(float deltaTime)
{
    mAnimationIndices = mDirectionAtlas.at(mDirection);
    // mAnimationIndices = mAnimationAtlas.at(mAnimationState);

    mAnimationTime        += deltaTime;
    float secondsPerFrame  = 1.0f / mFrameSpeed;

    if (mAnimationTime >= secondsPerFrame)
    {
        mAnimationTime = 0.0f;

        mCurrentFrameIndex++;
        mCurrentFrameIndex %= mAnimationIndices.size();
    }
}

void Entity::AIPatrol(float deltaTime) 
{
    if (mPosition.x <= mLeftBoundary) {
        moveRight();
    } else if (mPosition.x >= mRightBoundary) {
        moveLeft();
    }
}
void Entity::AILerp(Entity *target, float deltaTime, float lerpFactor)
{
    mVelocity = {0.0f, 0.0f};
    float targetXCoordinate;
    if (target->getPosition().x > mLeftBoundary && target->getPosition().x < mRightBoundary){ 
        targetXCoordinate = target->getPosition().x; 
    } 
    else if (target->getPosition().x <= mLeftBoundary) { 
        targetXCoordinate = mLeftBoundary; 
    } else {        //  if (target->getPosition().x >= mRightBoundary)
        targetXCoordinate = mRightBoundary; 
    } 
    if (mPosition.x > mLeftBoundary && mPosition.x < mRightBoundary){
        mPosition.x += (target->getPosition().x - mPosition.x) * lerpFactor * deltaTime;
    } else if (mPosition.x < mLeftBoundary) {mPosition.x = mLeftBoundary + 5.0f;
    } else if (mPosition.x > mRightBoundary) mPosition.x = mRightBoundary - 5.0f;

    // For later:  switcing L R textures
    if (Vector2Distance(mPosition, target->getPosition()) > 5.0f) {
        mDirection = (mPosition.x > target->getPosition().x) ? LEFT : RIGHT;
    }
}
void Entity::AICharge(Entity *target, float deltaTime)
{
    if (Vector2Distance(mPosition, target->getPosition()) < 150.0f) { // 3 tiles
        mSpeed = 140.0f;
        if (mPosition.x <= mLeftBoundary) {
            moveRight();
        } else if (mPosition.x >= mRightBoundary) {
            moveLeft();
        }
    } else { mSpeed = 0.0f; }

}
void Entity::AIActivate(Entity *target, float deltaTime)
{
    // LOG("AI actiavted");
    switch (mAIType)
    {
    case PATROLLER:
        AIPatrol(deltaTime);
        break;
    
    case LERPER:
        AILerp(target, deltaTime, 0.5f);
        break;

    case CHARGER:
        AICharge(target, deltaTime);
        break;

    default:
        break;
    }
}

void Entity::update(
    float   deltaTime,
    Entity *player,
    Map    *map,
    std::vector<Entity*> collidableEntities,
    int     screenWidth
)
{
    if (mEntityStatus == INACTIVE) return;

    if (mEntityType == MOB) 
    {
        AIActivate(player, deltaTime);
        // To-add: changing texture to L, R when turning
    }

    resetColliderFlags();

    mVelocity.x = mMovement.x * mSpeed;
    mVelocity.y = mMovement.y * mSpeed;

    mVelocity.x += mAcceleration.x * deltaTime;
    mVelocity.y += mAcceleration.y * deltaTime;

    if (mVelocity.x == 0) { mAnimationState = IDLEA; }
    else { mAnimationState = MOVING; }

    // ––––– JUMPING ––––– //
    if (mIsJumping)
    {
        mIsJumping = false;
        mVelocity.y -= mJumpingPower;
        mAnimationState = JUMPING;
    }

    mPosition.x += mVelocity.x * deltaTime;
    checkCollisionX(collidableEntities); // loses life if runs into mob
    checkCollisionX(map);

    mPosition.y += mVelocity.y * deltaTime;
    checkCollisionY(collidableEntities); // jump on mobs to kill
    checkCollisionY(map);

    // checkEdgeCollision(screenWidth);

    // if (mTextureType == ATLAS && GetLength(mMovement) != 0 &&
    if (mTextureType == ATLAS )
        // && mIsCollidingBottom)
        animate(deltaTime);
}

void Entity::render()
{
    if (mEntityStatus == INACTIVE) return;

    Rectangle textureArea;

    switch (mTextureType)
    {
    case SINGLE:
        // Whole texture (UV coordinates)
        textureArea = { // top-left corner
                        0.0f,
                        0.0f,
                        // bottom-right corner (of texture)
                        static_cast<float>(mTexture.width),
                        static_cast<float>(mTexture.height)
        };
        break;
    case ATLAS:
        textureArea = getUVRectangle(
            &mTexture,
            mAnimationIndices[mCurrentFrameIndex],
            mSpriteSheetDimensions.x,
            mSpriteSheetDimensions.y
        );

    default:
        break;
    }

    // Destination rectangle – centred on gPosition
    Rectangle destinationArea = { mPosition.x,
                                  mPosition.y,
                                  static_cast<float>(mScale.x),
                                  static_cast<float>(mScale.y) };

    // Origin inside the source texture (centre of the texture)
    Vector2 originOffset = { static_cast<float>(mScale.x) / 2.0f,
                             static_cast<float>(mScale.y) / 2.0f };

    // Render the texture on screen
    DrawTexturePro(
        mTexture, textureArea, destinationArea, originOffset, mAngle, WHITE
    );

    // displayCollider();
}

void Entity::displayCollider()
{
    // draw the collision box
    Rectangle colliderBox = { mPosition.x - mColliderDimensions.x / 2.0f,
                              mPosition.y - mColliderDimensions.y / 2.0f,
                              mColliderDimensions.x,
                              mColliderDimensions.y };

    DrawRectangleLines(
        colliderBox.x,      // Top-left X
        colliderBox.y,      // Top-left Y
        colliderBox.width,  // Width
        colliderBox.height, // Height
        GREEN               // Color
    );
}
