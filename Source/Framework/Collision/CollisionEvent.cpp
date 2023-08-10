#include "CollisionEvent.h"
#include "Collider.h"
#include "CircleCollider.h"
#include "../Core/Transformable.h"


namespace GameDev2D
{
	CollisionEvent::CollisionEvent(Collider* aA, Collider* aB, const Vector2& pointOfContact) :
		m_A(aA),
		m_B(aB),
		m_PointOfContact(pointOfContact)
	{

	}

	Collider * CollisionEvent::GetA()
	{
		return m_A;
	}

	Collider * CollisionEvent::GetB()
	{
		return m_B;
	}

	Vector2 CollisionEvent::GetPointOfContact()
	{
		return m_PointOfContact;
	}
}