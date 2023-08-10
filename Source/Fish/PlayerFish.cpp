#include "PlayerFish.h"

namespace GameDev2D
{
	PlayerFish::PlayerFish()
	{
		Reset();
	}

	PlayerFish::~PlayerFish()
	{

	}

	void PlayerFish::Update(double delta)
	{
        if (m_IsActive)
        {
            m_SpeedX = CalculateSpeed(m_SpeedX, m_AccelerationX, delta);
            m_SpeedY = CalculateSpeed(m_SpeedY, m_AccelerationY, delta);

            float x = GetPosition().x + m_SpeedX * (float)delta;
            float y = GetPosition().y + m_SpeedY * (float)delta;

            x = Math::Clamp(x, 0.0f, GetScreenWidth());
            y = Math::Clamp(y, 0.0f, GetScreenHeight());

            SetPosition(x, y);
            SetFishDirection();

            if (m_MouthCollider->IsColliding())
            {
                m_Body->UseFrame("Open");
                m_IsMouthOpen = true;
            }
            else
            {
                m_Body->UseFrame("Closed");
                m_IsMouthOpen = false;
            }
        }
	}


    float PlayerFish::CalculateSpeed(float speed, float acceleration, double delta)
    {
        float drag = -INITIAL_DRAG;

        if (acceleration != 0.0f)
        {
            drag = (acceleration - (acceleration * INITIAL_DRAG)) / acceleration;
        }

        speed += acceleration + (speed * drag) * powf((float)delta, 0.5f);

        speed = Math::Clamp(speed, -MAX_FISH_SPEED, MAX_FISH_SPEED);
        return speed;
    }

    void PlayerFish::SetFishDirection()
    {
        if (m_SpeedX > 0.0f)
            m_IsFacingRight = true;

        if (m_SpeedX < 0.0f)
            m_IsFacingRight = false;

        if (m_IsFacingRight)
            SetScaleX(m_Scale);
        else
            SetScaleX(-m_Scale);

        SetScaleY(m_Scale);
    }

	void PlayerFish::Reset()
	{
		Fish::Reset();
		m_EatenFish = 0;
	}

	void PlayerFish::ResetScale()
	{
		m_Scale = PLAYER_START_SCALE;
		SetScale(m_Scale, m_Scale);
	}

	void PlayerFish::ResetPosition()
	{
		SetPositionX(GetScreenWidth() * 0.5f);
		SetPositionY(GetScreenHeight() * 0.5f);
	}

	void PlayerFish::ResetSpeed()
	{
		m_SpeedX = 0.0f;
		m_SpeedY = 0.0f;
		m_AccelerationY = 0.0f;
		m_AccelerationX = 0.0f;
	}

	int PlayerFish::GetEatenFish()
	{
		return m_EatenFish;
	}

	void PlayerFish::HandleKeyPress(Keyboard::Key aKey)
	{
		if (aKey == Keyboard::Up)
		{
			m_AccelerationY += DEFAULT_START_ACCELERATION;
			m_SpeedY = m_AccelerationY;
		}

		if (aKey == Keyboard::Down)
		{
			m_AccelerationY -= DEFAULT_START_ACCELERATION;
			m_SpeedY = m_AccelerationY;
		}

		if (aKey == Keyboard::Left)
		{
			m_AccelerationX -= DEFAULT_START_ACCELERATION;
			m_SpeedX = m_AccelerationX;
		}

		if (aKey == Keyboard::Right)
		{
			m_AccelerationX += DEFAULT_START_ACCELERATION;
			m_SpeedX = m_AccelerationX;
		}
	}

	void PlayerFish::HandleKeyReleased(Keyboard::Key aKey)
	{
		if (aKey == Keyboard::Up)
		{
			m_AccelerationY -= DEFAULT_START_ACCELERATION;
		}

		if (aKey == Keyboard::Down)
		{
			m_AccelerationY += DEFAULT_START_ACCELERATION;
		}

		if (aKey == Keyboard::Left)
		{
			m_AccelerationX += DEFAULT_START_ACCELERATION;
		}

		if (aKey == Keyboard::Right)
		{
			m_AccelerationX -= DEFAULT_START_ACCELERATION;
		}
	}

}