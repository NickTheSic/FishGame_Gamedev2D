#pragma once

#include "Collider.h"

namespace GameDev2D
{
	class RectangleCollider : public Collider
	{
	public:
		RectangleCollider(Transformable* transformable, float width, float height, CollisionCallback* callback = nullptr);
		RectangleCollider(Transformable* transformable, float width, float height, const Vector2& offset, CollisionCallback* callback = nullptr);

		~RectangleCollider();

		//Overridden from Collider, returns that this is a Collider::Rectangle 
		Type GetType();

		void SetWidth(float width);
		float GetWidth();

		void SetHeight(float height);
		float GetHeight();

	private:
		float m_Width;
		float m_Height;
	};
}