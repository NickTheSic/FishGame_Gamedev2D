#pragma once

#include <GameDev2D.h>
#include "../Constants.h"

namespace GameDev2D
{
    class Fish : public Transformable, public CollisionCallback
    {
    public:
        Fish();
        virtual ~Fish();
        
        pure(virtual void Update(double delta) = 0);
        virtual void Draw();

        virtual void Reset();

        float GetFishSize();
		float HowToEatFish();
        void EatenFishIncreaseScale(float scale);

        bool GetActive();
        void SetActive(bool active);

        void HandleCollisionEvent(CollisionEvent* collisionEvent);

    protected:

		void ResetColour();
        pure(virtual void ResetScale() = 0);
        pure(virtual void ResetPosition() = 0);
        pure(virtual void ResetSpeed() = 0);

        void UpdateCollider();

        float m_Scale;
		float m_SpeedX;

        int m_EatenFish;

		bool m_IsFacingRight;
        bool m_IsActive;

        bool m_IsMouthOpen;

        short mouth;
        short eat;

        SpriteAtlas * m_Body;
        SpriteAtlas * m_Eye;

        CircleCollider* m_Collider;
        CircleCollider* m_MouthCollider;

		Audio* m_Chomp;

        float AbsoluteScale(const float& scale);

    };
}