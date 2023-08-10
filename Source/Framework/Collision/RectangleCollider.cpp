#include "RectangleCollider.h"

namespace GameDev2D
{
	RectangleCollider::RectangleCollider(Transformable * transformable, float width, float height, CollisionCallback * callback) : Collider(transformable, Vector2::Zero, callback)
	{
		m_Width = width;
		m_Height = height;
	}

	RectangleCollider::RectangleCollider(Transformable * transformable, float width, float height, const Vector2 & offset, CollisionCallback * callback) : Collider(transformable, offset, callback)
	{
		m_Width = width;
		m_Height = height;
	}

	RectangleCollider::~RectangleCollider()
	{
	}

	Collider::Type RectangleCollider::GetType()
	{
		return Collider::Rectangle;
	}

	void RectangleCollider::SetWidth(float width)
	{
		m_Width = width;
	}

	float RectangleCollider::GetWidth()
	{
		return m_Width;
	}

	void RectangleCollider::SetHeight(float height)
	{
		m_Height = height;
	}

	float RectangleCollider::GetHeight()
	{
		return m_Height;
	}
}