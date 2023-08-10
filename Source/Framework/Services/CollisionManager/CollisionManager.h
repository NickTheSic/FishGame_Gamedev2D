#pragma once

#include "../../Events/EventHandler.h"
#include "../../Math/Math.h"
#include <vector>


namespace GameDev2D
{
	class Collider;
	class PointCollider;
	class CircleCollider;
	class LineCollider;
	class RectangleCollider;

	// The CollisionManager game service handles all collision between Colliders
	class CollisionManager : public EventHandler
	{
	public:
		CollisionManager();
		~CollisionManager();

		//The HandleEvent is used to notify the InputManager class of various GameDev2D events
		void HandleEvent(Event* event);

		void Update(double delta);
		void Draw();

	private:
		//Ensures on Collider can register and unregister Colliders
		friend Collider;

		//Called from Collider to register a Collider
		void RegisterCollider(Collider* collider);

		//Called from Collider to unregister a Collider
		void UnregisterCollider(Collider* collider);

		//Conveniance methods
		void HandleCollision(Collider * a, Collider * b, const Vector2& pointOfContact);
		bool CheckCollision(CircleCollider* a, CircleCollider* b, Vector2* pointOfContact);
		bool CheckCollision(PointCollider* a, CircleCollider* b, Vector2* pointOfContact);
		bool CheckCollision(LineCollider* a, LineCollider* b, Vector2* pointOfContact);
		bool CheckCollision(LineCollider* a, CircleCollider* b, Vector2* pointOfContact);
		bool CheckCollision(LineCollider* a, PointCollider* b, Vector2* pointOfContact);
		bool CheckCollision(RectangleCollider* a, RectangleCollider* b, Vector2* pointOfContact);
		bool CheckCollision(CircleCollider* a, RectangleCollider* b, Vector2* pointOfContact);
		bool CheckCollision(PointCollider* a, RectangleCollider* b, Vector2* pointOfContact);
		bool CheckCollision(LineCollider* a, RectangleCollider* b, Vector2* pointOfContact);

		bool CheckLineIntersection(Vector2 startA, Vector2 endA, Vector2 startB, Vector2 endB, Vector2* intersection);
		void CalcualteRectangleCorners(Vector2 center, float width, float height, float radians, Vector2 corners[4]);
		Vector2 ClosestPointOnLine(Vector2 start, Vector2 end, Vector2 point);

		//Member struct used to simplify collision code
		struct LineSegment
		{
			LineSegment(Vector2 s, Vector2 e)
			{
				start = s;
				end = e;
			}
			Vector2 start;
			Vector2 end;
		};

		//Member variables
		std::vector<Collider*> m_Colliders;
	};
}