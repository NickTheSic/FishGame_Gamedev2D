#pragma once

#include "Collider.h"

namespace GameDev2D
{
	class CircleCollider : public Collider
	{
	public:
		CircleCollider(Transformable* transformable, float radius, CollisionCallback* callback = nullptr);
		CircleCollider(Transformable* transformable, float radius, const Vector2& offset, CollisionCallback* callback = nullptr);

		~CircleCollider();

		//Overridden from Collider, returns that this is a Collider::Circle 
		Type GetType();

		//Radius properties of the Collider
		void SetRadius(float radius);
		float GetRadius();

	private:
		//Member variable
		float m_Radius;
	};
}