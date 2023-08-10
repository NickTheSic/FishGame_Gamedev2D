#pragma once

namespace GameDev2D
{
	class Collider;

	class CollisionEvent
	{
	public:
		CollisionEvent(Collider* a, Collider* b, const Vector2& pointOfContact);

		//Returns the two Colliders involed in the collision
		Collider* GetA();
		Collider* GetB();

		//Returns the point of contact of the collision in real world 
		//coordinates, it is NOT relative to either Collider
		Vector2 GetPointOfContact();

	private:
		//Member variables
		Collider* m_A;
		Collider* m_B;
		Vector2 m_PointOfContact;
	};
}