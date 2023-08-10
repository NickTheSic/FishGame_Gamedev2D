#include "PointCollider.h"

namespace GameDev2D
{
	PointCollider::PointCollider(Transformable * aTransformable, CollisionCallback * aCallback) : Collider(aTransformable, Vector2::Zero, aCallback)
	{
	}

	PointCollider::PointCollider(Transformable * aTransformable, const Vector2 & aOffset, CollisionCallback * aCallback) : Collider(aTransformable, aOffset, aCallback)
	{
	}

	PointCollider::~PointCollider()
	{
	}

	Collider::Type PointCollider::GetType()
	{
		return Collider::Point;
	}
}
