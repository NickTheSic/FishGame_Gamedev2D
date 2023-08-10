#include "Collider.h"
#include "../Services/Services.h"
#include "../Services/CollisionManager/CollisionManager.h"
#include "../Math/Matrix.h"


namespace GameDev2D
{
	Collider::Collider(Transformable * aTransformable, Vector2 aOffset, CollisionCallback * aCallback)
	{
		m_Transformable = aTransformable;
		m_Callback = aCallback;
		m_Filter = CollisionFilter();
		m_Offset = aOffset;
		m_IsActive = true;
		m_IsColliding = false;

		Services::GetCollisionManager()->RegisterCollider(this);
	}

	Collider::~Collider()
	{
		Services::GetCollisionManager()->UnregisterCollider(this);
	}

	Transformable * Collider::GetTransformable()
	{
		return m_Transformable;
	}

	CollisionCallback * Collider::GetCallback()
	{
		return m_Callback;
	}

	CollisionFilter& Collider::GetFilter()
	{
		return m_Filter;
	}

	Vector2 Collider::GetPosition()
	{
		Matrix result = GetTransformable()->GetTransformMatrix() * Matrix::MakeTranslation(GetOffset());
		return result.GetTranslation();
	}

	void Collider::SetOffset(const Vector2 & aOffset)
	{
		m_Offset = aOffset;
	}

	Vector2 Collider::GetOffset()
	{
		return m_Offset;
	}

	void Collider::SetIsActive(bool isActive)
	{
		m_IsActive = isActive;
	}

	bool Collider::IsActive()
	{
		return m_IsActive;
	}

	void Collider::SetIsColliding(bool isColliding)
	{
		m_IsColliding = isColliding;
	}

	bool Collider::IsColliding()
	{
		return m_IsColliding;
	}
}
