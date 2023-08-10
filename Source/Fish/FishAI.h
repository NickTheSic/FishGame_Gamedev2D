#pragma once

#include "Fish.h"

namespace GameDev2D
{
    class FishAI : public Fish
    {
    public:
        FishAI(Fish* playerFish = nullptr);
        ~FishAI();

		void Update(double delta) override;

		void Reset();

		bool IsFishActive();

    private:
		void ResetScale();
		void ResetPosition();
		void ResetSpeed();
		void ResetDirection();
		
		float FishSizeScaled(float size);

        float GetScaleOffset();
        Fish* m_PlayerFish;

    };
}