#pragma once

#include "Collider.h"

namespace GameDev2D
{
	class LineCollider : public Collider
	{
	public:
		LineCollider(Transformable* transformable, const Vector2& start, const Vector2& end, CollisionCallback* callback = nullptr);
		LineCollider(Transformable* transformable, const Vector2& start, const Vector2& end, const Vector2& offset, CollisionCallback* callback = nullptr);

		~LineCollider();

		//Overridden from Collider, returns that this is a Collider::Line 
		Type GetType();

		//Returns the Start and End points of the line, NOT taking into account the position and rotation of the Transformable
		void SetStart(const Vector2& start);
		void SetEnd(const Vector2& end);

		//Returns the Start and End points of the line, NOT taking into account the position and rotation of the Transformable
		Vector2 GetStart();
		Vector2 GetEnd();

		//Returns the Start and End points of the line, taking into account the position and rotation of the Transformable
		Vector2 GetRelativeStart();
		Vector2 GetRelativeEnd();

	private:
		//Member variables
		Vector2 m_Start;
		Vector2 m_End;
	};
}