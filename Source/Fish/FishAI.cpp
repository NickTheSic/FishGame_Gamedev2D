#include "FishAI.h"

namespace GameDev2D
{
    FishAI::FishAI(Fish * playerFish)
    {
		m_PlayerFish = playerFish;
		Reset();
    }

    FishAI::~FishAI()
    {

    }

	void FishAI::Update(double delta)
	{

        if (!m_IsActive)
            Reset();

		float xPosition = GetPosition().x;
		xPosition += m_SpeedX * (float)delta;
		SetPositionX(xPosition);

		float fishWidthScaled = FishSizeScaled(m_Body->GetWidth());

		if (m_IsFacingRight && (GetPosition().x > GetScreenWidth() + fishWidthScaled))
		{
			Reset();
		}

		else if (!m_IsFacingRight && (GetPosition().x < 0.0f - fishWidthScaled))
		{
			Reset();
		}

        Vector2 direction = Vector2(m_PlayerFish->GetPosition().x - GetPosition().x, m_PlayerFish->GetPosition().y - GetPosition().y);

        if (!m_IsFacingRight)
            m_Eye->SetDirection(Vector2(-direction.x, direction.y));
        else
            m_Eye->SetDirection(direction);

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

        if (m_IsFacingRight)
            SetScaleX(AbsoluteScale(m_Scale));
        else
            SetScaleX(-AbsoluteScale(m_Scale));

        SetScaleY(AbsoluteScale(m_Scale));

	}

	void FishAI::Reset()
	{
		ResetDirection(); 
		Fish::Reset();
	}

	void FishAI::ResetDirection()
	{
		if (Math::RandomFloat(0.0f, 1.0f) > 0.5f)
			m_IsFacingRight = false;

		else
			m_IsFacingRight = true;
	}

	float FishAI::FishSizeScaled(float size)
	{
		return (size * 0.5f) * (m_Scale + 1.0f);
	}

	void FishAI::ResetScale()
	{
		float offset = GetScaleOffset();
		m_Scale = Math::RandomFloat(MIN_SCALE + (offset * 0.1f), MAX_SCALE - (0.9f - offset));
		SetScaleY(m_Scale);

		if (!m_IsFacingRight)
			m_Scale *= -1.0f;

		SetScaleX(m_Scale);
	}

	void FishAI::ResetPosition()
	{
		float fishPositionScaleY = FishSizeScaled(m_Body->GetHeight());
		float yPos = Math::RandomFloat(0.0f + fishPositionScaleY, GetScreenHeight() - fishPositionScaleY);
		SetPositionY(yPos);

		float fishPositionScaleX = FishSizeScaled(m_Body->GetWidth());
		
		if (m_IsFacingRight)
			SetPositionX(0.0f - fishPositionScaleX);
		else
			SetPositionX(GetScreenWidth() + fishPositionScaleX);

	}

	void FishAI::ResetSpeed()
	{
		m_SpeedX = Math::RandomFloat(MIN_FISH_SPEED, MAX_FISH_SPEED);

		if (!m_IsFacingRight)
			m_SpeedX *= -1.0f;
	}

    float FishAI::GetScaleOffset()
    {
        if (m_PlayerFish != nullptr)
            return m_PlayerFish->GetFishSize() * 0.1f;

        return 0.0f;
    }

	bool FishAI::IsFishActive()
	{
		return true;
	}
}