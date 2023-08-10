#pragma once

#include "CollisionFilter.h"
#include "../Math/Vector2.h"


namespace GameDev2D
{
	class CollisionCallback;
	class Transformable;

	class Collider
	{
	public:
		Collider(Transformable* transformable, Vector2 offset, CollisionCallback* callback = nullptr);
		virtual ~Collider();

		//The supported types of Colliders
		enum Type
		{
			Point = 0,
			Line,
			Circle,
			Rectangle
		};

		//Pure virtual method that all colliders must implement
		virtual Type GetType() = 0;

		//Returns the Transformable that the collider is attached to
		virtual Transformable* GetTransformable();

		//Returns the CollisionCallback pointer, if one is set
		virtual CollisionCallback* GetCallback();

		//Returns the CollisionFilter
		virtual CollisionFilter& GetFilter();

		//Returns the position of the Transformable + Offset, but it factors in any rotation of the Transformable
		virtual Vector2 GetPosition();

		//Offset properties relative to the Transformable position
		virtual void SetOffset(const Vector2& offset);
		virtual Vector2 GetOffset();

		//Active properties to determine if the Collider is active or not
		virtual void SetIsActive(bool isActive);
		virtual bool IsActive();

		//Collision properties to determine if the Collider is currently colliding with another collider
		virtual void SetIsColliding(bool isColliding);
		virtual bool IsColliding();

	private:
		//Member variables
		Transformable* m_Transformable;
		CollisionCallback* m_Callback;
		CollisionFilter m_Filter;
		Vector2 m_Offset;
		bool m_IsActive;
		bool m_IsColliding;
	};
}