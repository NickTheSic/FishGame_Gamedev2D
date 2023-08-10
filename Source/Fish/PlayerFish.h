#pragma once

#include "Fish.h"

namespace GameDev2D
{
    class PlayerFish : public Fish
    {
    public:
		PlayerFish();
		~PlayerFish();

		void Update(double delta) override;

		void Reset();

		int GetEatenFish();

		void HandleKeyPress(Keyboard::Key key);
		void HandleKeyReleased(Keyboard::Key key);

    private:
		void ResetScale();
		void ResetPosition();
		void ResetSpeed();

        float CalculateSpeed(float speed, float acceleration, double delta);

        void SetFishDirection();

		float m_SpeedY;
		float m_AccelerationY;
		float m_AccelerationX;
    };
}