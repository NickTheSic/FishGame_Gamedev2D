#include "CircleCollider.h"


namespace GameDev2D
{
	CircleCollider::CircleCollider(Transformable * aTransformable, float aRadius, CollisionCallback * aCallback) : Collider(aTransformable, Vector2::Zero, aCallback)
	{
		m_Radius = aRadius;
	}

	CircleCollider::CircleCollider(Transformable* aTransformable, float aRadius, const Vector2& aOffset, CollisionCallback* aCallback) : Collider(aTransformable, aOffset, aCallback)
	{
		m_Radius = aRadius;
	}

	CircleCollider::~CircleCollider()
	{
	}

	Collider::Type  CircleCollider::GetType()
	{
		return Collider::Circle;
	}

	void CircleCollider::SetRadius(float radius)
	{
		m_Radius = radius;
	}

	float CircleCollider::GetRadius()
	{
		return m_Radius;
	}
}