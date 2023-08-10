#include "Fish.h"

namespace GameDev2D
{
    Fish::Fish()
    {
        m_Body = new SpriteAtlas("Fish");
        m_Body->UseFrame("Closed");
        m_Body->SetAnchor(0.5f, 0.5f);
        m_Body->SetOutline(OUTLINE_SIZE);
        m_Body->AttachTo(this);

        m_Eye = new SpriteAtlas("Fish");
        m_Eye->UseFrame("Eye");
        m_Eye->SetAnchor(0.5f, 0.5f);

        m_Eye->SetPositionX(m_Body->GetWidth() * 0.2f);
        m_Eye->SetPositionY(m_Body->GetHeight() * 0.25f);

        m_Eye->AttachTo(m_Body);

        m_IsActive = true;

        mouth= 0x0001;
        eat = 0x0002;

		m_Chomp = new Audio("Chomp");

        float radius = (m_Body->GetHeight()) * 0.5f;
        m_Collider = AddCircleCollider(radius, CollisionFilter(eat,eat), this);

        Vector2 mouthOffset = Vector2(m_Body->GetWidth() * 0.5f, 0);
        m_MouthCollider = AddCircleCollider(m_Body->GetHeight() * 0.5f, mouthOffset, CollisionFilter(mouth, eat|mouth) ,this);

		ResetColour();
    }

    Fish::~Fish()
    {
        RemoveAllColliders();
        SafeDelete(m_Body);
        SafeDelete(m_Eye);
		SafeDelete(m_Chomp);
    }

    void Fish::Draw()
    {
        if (m_IsActive)
        {
            m_Body->Draw();
            m_Eye->Draw();
        }
    }

	void Fish::Reset()
	{
		ResetColour();
		ResetScale();
		ResetSpeed();
		ResetPosition();
        m_EatenFish = 0;
        SetActive(true);
        m_Body->UseFrame("Closed");
		UpdateCollider();
        m_IsMouthOpen = false;
	}

	void Fish::ResetColour()
	{
		m_Body->SetColor(Color::Random());
	}

    void Fish::UpdateCollider()
    {
        float radius = (m_Body->GetHeight() * AbsoluteScale(m_Scale)) * 0.5f;
        m_Collider->SetRadius(radius * 0.8f);

        m_MouthCollider->SetRadius(radius * 0.7f);
        m_MouthCollider->SetOffset(Vector2(m_Body->GetWidth() * 0.5f, 0.0f));
    }

    float Fish::AbsoluteScale(const float& scale)
    {
        if (scale < 0.0f)
            return scale * -1.0f;

        return scale;
    }

    float Fish::GetFishSize()
    {
		return m_Scale;
    }

	float Fish::HowToEatFish()
	{
		if (!m_IsFacingRight)
			return m_Scale * -1.0f;

		return m_Scale;
	}

    void Fish::EatenFishIncreaseScale(float scale)
    {
        scale *= 0.1f;
        m_Scale += scale;

        if (m_Scale > 1.5f)
            m_Scale = 1.5f;

    }

    bool Fish::GetActive()
    {
        return m_IsActive;
    }

    void Fish::SetActive(bool active)
    {
        m_IsActive = active;
    }

    void Fish::HandleCollisionEvent(CollisionEvent * collisionEvent)
    {
        if (collisionEvent->GetA()->GetTransformable() != this && collisionEvent->GetA()->GetFilter().categoryBits == eat && collisionEvent->GetB()->GetFilter().categoryBits == eat && m_IsMouthOpen)
        {
            Fish* oFish = (Fish*)collisionEvent->GetA()->GetTransformable();
            if (oFish->GetActive() && GetActive())
            {
                if (AbsoluteScale(oFish->GetFishSize()) > AbsoluteScale(GetFishSize()))
                {
                    SetActive(false);
                }
                else
                {
                    EatenFishIncreaseScale(AbsoluteScale(oFish->HowToEatFish()));
                    m_EatenFish++;
                }
                m_Chomp->Play();
                UpdateCollider();
            }
        }

        if (collisionEvent->GetB()->GetTransformable() != this && collisionEvent->GetB()->GetFilter().categoryBits == eat &&  collisionEvent->GetA()->GetFilter().categoryBits == eat && m_IsMouthOpen)
        {
            Fish* oFish = (Fish*)collisionEvent->GetB()->GetTransformable();
            if (oFish->GetActive() && GetActive())
            {
                if (AbsoluteScale(oFish->GetFishSize()) > AbsoluteScale(GetFishSize()))
                {
                    SetActive(false);
                }
                else
                {
                    EatenFishIncreaseScale(AbsoluteScale(oFish->HowToEatFish()));
                    m_EatenFish++;
                }
                m_Chomp->Play();
                UpdateCollider();
            }
        }
    }
}