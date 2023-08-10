#pragma once

#include "Collider.h"

namespace GameDev2D
{
	class PointCollider : public Collider
	{
	public:
		PointCollider(Transformable* transformable, CollisionCallback* callback = nullptr);
		PointCollider(Transformable* transformable, const Vector2& offset, CollisionCallback* callback = nullptr);

		~PointCollider();

		//Overridden from Collider, returns that this is a Collider::Point 
		Type GetType();
	};
}