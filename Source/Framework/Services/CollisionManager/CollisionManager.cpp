#include "CollisionManager.h"
#include "../Services.h"
#include "../../Collision/CollisionCallback.h"
#include "../../Collision/CollisionEvent.h"
#include "../../Collision/CircleCollider.h"
#include "../../Collision/PointCollider.h"
#include "../../Collision/LineCollider.h"
#include "../../Collision/RectangleCollider.h"
#include "../../Math/Math.h"
#include "../../Events/UpdateEvent.h"
#include "../../Windows/Application.h"
#include "../../GameDev2D_Settings.h"


namespace GameDev2D
{
	CollisionManager::CollisionManager() : EventHandler()
	{
		//Add an event listener callback for the Update event
		Services::GetApplication()->AddEventListener(this, UPDATE_EVENT);
		Services::GetApplication()->AddEventListener(this, DRAW_EVENT);
	}

	CollisionManager::~CollisionManager()
	{
		//Remove the event listener callback for the Update event
		Services::GetApplication()->RemoveEventListener(this, UPDATE_EVENT);
		Services::GetApplication()->RemoveEventListener(this, DRAW_EVENT);
	}

	void CollisionManager::HandleEvent(Event * aEvent)
	{
		if (aEvent != nullptr)
		{
			if (aEvent->GetEventCode() == UPDATE_EVENT)
			{
				UpdateEvent* updateEvent = (UpdateEvent*)aEvent;
				Update(updateEvent->GetDelta());
			}
			else if (aEvent->GetEventCode() == DRAW_EVENT)
			{
				Draw();
			}
		}
	}

	void CollisionManager::Update(double delta)
	{
		//Reset all the colliders to not be colliding
		for (unsigned int i = 0; i < m_Colliders.size(); i++)
		{
			m_Colliders.at(i)->SetIsColliding(false);
		}

		//Cycle through all the colliders and check for collision
		for (unsigned int i = 0; i < m_Colliders.size(); i++)
		{
			for (unsigned int j = i + 1; j < m_Colliders.size(); j++)
			{
				if (i != j)
				{
					//Used to keep track of the collision details
					Vector2 pointOfContact;

					//Check the collision filters and see if these colliders are allowed to collide
					if (m_Colliders.at(i)->GetFilter().CanCollide(m_Colliders.at(j)->GetFilter()) == true)
					{
						//Are both colliders circles?
						if (m_Colliders.at(i)->GetType() == Collider::Circle && m_Colliders.at(j)->GetType() == Collider::Circle)
						{
							if (CheckCollision((CircleCollider*)m_Colliders.at(i), (CircleCollider*)m_Colliders.at(j), &pointOfContact) == true)
							{
								HandleCollision(m_Colliders.at(i), m_Colliders.at(j), pointOfContact);
							}
						}
						//Is one collider a point and the other collider a circle?
						else if (m_Colliders.at(i)->GetType() == Collider::Point && m_Colliders.at(j)->GetType() == Collider::Circle)
						{
							if (CheckCollision((PointCollider*)m_Colliders.at(i), (CircleCollider*)m_Colliders.at(j), &pointOfContact) == true)
							{
								HandleCollision(m_Colliders.at(i), m_Colliders.at(j), pointOfContact);
							}
						}
						//Is one collider a circle and the other collider a point?
						else if (m_Colliders.at(i)->GetType() == Collider::Circle && m_Colliders.at(j)->GetType() == Collider::Point)
						{
							if (CheckCollision((PointCollider*)m_Colliders.at(j), (CircleCollider*)m_Colliders.at(i), &pointOfContact) == true)
							{
								HandleCollision(m_Colliders.at(j), m_Colliders.at(i), pointOfContact);
							}
						}
						//Are both colliders lines?
						else if (m_Colliders.at(i)->GetType() == Collider::Line && m_Colliders.at(j)->GetType() == Collider::Line)
						{
							if (CheckCollision((LineCollider*)m_Colliders.at(i), (LineCollider*)m_Colliders.at(j), &pointOfContact) == true)
							{
								HandleCollision(m_Colliders.at(i), m_Colliders.at(j), pointOfContact);
							}
						}
						//Is one collider a line and the other collider a circle?
						else if (m_Colliders.at(i)->GetType() == Collider::Line && m_Colliders.at(j)->GetType() == Collider::Circle)
						{
							if (CheckCollision((LineCollider*)m_Colliders.at(i), (CircleCollider*)m_Colliders.at(j), &pointOfContact) == true)
							{
								HandleCollision(m_Colliders.at(i), m_Colliders.at(j), pointOfContact);
							}
						}
						//Is one collider a circle and the other collider a line?
						else if (m_Colliders.at(i)->GetType() == Collider::Circle && m_Colliders.at(j)->GetType() == Collider::Line)
						{
							if (CheckCollision((LineCollider*)m_Colliders.at(j), (CircleCollider*)m_Colliders.at(i), &pointOfContact) == true)
							{
								HandleCollision(m_Colliders.at(j), m_Colliders.at(i), pointOfContact);
							}
						}
						//Is one collider a line and the other collider a point?
						else if (m_Colliders.at(i)->GetType() == Collider::Line && m_Colliders.at(j)->GetType() == Collider::Point)
						{
							if (CheckCollision((LineCollider*)m_Colliders.at(i), (PointCollider*)m_Colliders.at(j), &pointOfContact) == true)
							{
								HandleCollision(m_Colliders.at(i), m_Colliders.at(j), pointOfContact);
							}
						}
						//Is one collider a point and the other collider a line?
						else if (m_Colliders.at(i)->GetType() == Collider::Point && m_Colliders.at(j)->GetType() == Collider::Line)
						{
							if (CheckCollision((LineCollider*)m_Colliders.at(j), (PointCollider*)m_Colliders.at(i), &pointOfContact) == true)
							{
								HandleCollision(m_Colliders.at(j), m_Colliders.at(i), pointOfContact);
							}
						}
						//Are both colliders rectangles?
						else if (m_Colliders.at(i)->GetType() == Collider::Rectangle && m_Colliders.at(j)->GetType() == Collider::Rectangle)
						{
							if (CheckCollision((RectangleCollider*)m_Colliders.at(i), (RectangleCollider*)m_Colliders.at(j), &pointOfContact) == true)
							{
								HandleCollision(m_Colliders.at(i), m_Colliders.at(j), pointOfContact);
							}
						}
						//Is one collider a circle and the other collider a rectangle?
						else if (m_Colliders.at(i)->GetType() == Collider::Circle && m_Colliders.at(j)->GetType() == Collider::Rectangle)
						{
							if (CheckCollision((CircleCollider*)m_Colliders.at(i), (RectangleCollider*)m_Colliders.at(j), &pointOfContact) == true)
							{
								HandleCollision(m_Colliders.at(i), m_Colliders.at(j), pointOfContact);
							}
						}
						//Is one collider a rectangle and the other collider a circle?
						else if (m_Colliders.at(j)->GetType() == Collider::Circle && m_Colliders.at(i)->GetType() == Collider::Rectangle)
						{
							if (CheckCollision((CircleCollider*)m_Colliders.at(j), (RectangleCollider*)m_Colliders.at(i), &pointOfContact) == true)
							{
								HandleCollision(m_Colliders.at(j), m_Colliders.at(i), pointOfContact);
							}
						}
						//Is one collider a point and the other collider a rectangle?
						else if (m_Colliders.at(i)->GetType() == Collider::Point && m_Colliders.at(j)->GetType() == Collider::Rectangle)
						{
							if (CheckCollision((PointCollider*)m_Colliders.at(i), (RectangleCollider*)m_Colliders.at(j), &pointOfContact) == true)
							{
								HandleCollision(m_Colliders.at(i), m_Colliders.at(j), pointOfContact);
							}
						}
						//Is one collider a rectangle and the other collider a point?
						else if (m_Colliders.at(j)->GetType() == Collider::Point && m_Colliders.at(i)->GetType() == Collider::Rectangle)
						{
							if (CheckCollision((PointCollider*)m_Colliders.at(j), (RectangleCollider*)m_Colliders.at(i), &pointOfContact) == true)
							{
								HandleCollision(m_Colliders.at(j), m_Colliders.at(i), pointOfContact);
							}
						}
						//Is one collider a point and the other collider a rectangle?
						else if (m_Colliders.at(i)->GetType() == Collider::Line && m_Colliders.at(j)->GetType() == Collider::Rectangle)
						{
							if (CheckCollision((LineCollider*)m_Colliders.at(i), (RectangleCollider*)m_Colliders.at(j), &pointOfContact) == true)
							{
								HandleCollision(m_Colliders.at(i), m_Colliders.at(j), pointOfContact);
							}
						}
						//Is one collider a rectangle and the other collider a point?
						else if (m_Colliders.at(j)->GetType() == Collider::Line && m_Colliders.at(i)->GetType() == Collider::Rectangle)
						{
							if (CheckCollision((LineCollider*)m_Colliders.at(j), (RectangleCollider*)m_Colliders.at(i), &pointOfContact) == true)
							{
								HandleCollision(m_Colliders.at(j), m_Colliders.at(i), pointOfContact);
							}
						}
					}
				}
			}
		}
	}

	void CollisionManager::Draw()
	{
#if DEBUG && DEBUG_DRAW_COLLIDERS
		for (int i = 0; i < m_Colliders.size(); i++)
		{
			//Which color do we draw the collider with?
			Color color = m_Colliders.at(i)->IsColliding() == true ? Color::RedColor() : Color::BlueColor();

			//Determine the type of colliders to draw
			if (m_Colliders.at(i)->GetType() == Collider::Circle)
			{
				CircleCollider* circleCollider = (CircleCollider*)m_Colliders.at(i);
				Vector2 position = circleCollider->GetPosition();
				Services::GetGraphics()->DrawCircle(position, circleCollider->GetRadius(), Vector2(0.5f, 0.5f), color, false);
			}
			else if (m_Colliders.at(i)->GetType() == Collider::Rectangle)
			{
				RectangleCollider* rectangleCollider = (RectangleCollider*)m_Colliders.at(i);
				Vector2 position = rectangleCollider->GetPosition();
				Rotation rotation = rectangleCollider->GetTransformable()->GetTransformMatrix().GetRotation();
				Services::GetGraphics()->DrawRectangle(position, Vector2(rectangleCollider->GetWidth(), rectangleCollider->GetHeight()), rotation, Vector2(0.5f, 0.5f), color, false);
			}
			else if (m_Colliders.at(i)->GetType() == Collider::Point)
			{
				PointCollider* pointCollider = (PointCollider*)m_Colliders.at(i);
				Vector2 position = pointCollider->GetPosition();
				Services::GetGraphics()->DrawCircle(position, 2.0f, Vector2(0.5f, 0.5f), color, true);
			}
			else if (m_Colliders.at(i)->GetType() == Collider::Line)
			{
				LineCollider* lineCollider = (LineCollider*)m_Colliders.at(i);
				Vector2 start = lineCollider->GetRelativeStart();
				Vector2 end = lineCollider->GetRelativeEnd();
				Services::GetGraphics()->DrawLine(start, end, color);
			}
		}
#endif
	}

	void CollisionManager::RegisterCollider(Collider* aCollider)
	{
		m_Colliders.push_back(aCollider);
	}

	void CollisionManager::UnregisterCollider(Collider* aCollider)
	{
		for (unsigned int i = 0; i < m_Colliders.size(); i++)
		{
			if (m_Colliders.at(i) == aCollider)
			{
				m_Colliders.erase(m_Colliders.begin() + i);
				break;
			}
		}
	}

	void CollisionManager::HandleCollision(Collider * a, Collider * b, const Vector2& pointOfContact)
	{
		//Flag both colliders for a collision
		a->SetIsColliding(true);
		b->SetIsColliding(true);

		//Do we need to notify a callback?
		if (a->GetCallback() != nullptr || b->GetCallback() != nullptr)
		{
			//Create the collision event
			CollisionEvent collisionEvent(a, b, pointOfContact);

			//Is there a callback set for the first collider?
			if (a->GetCallback() != nullptr)
			{
				a->GetCallback()->HandleCollisionEvent(&collisionEvent);
			}

			//Is there a callback set for the second collider?
			if (b->GetCallback() != nullptr)
			{
				b->GetCallback()->HandleCollisionEvent(&collisionEvent);
			}
		}
	}

	bool CollisionManager::CheckCollision(CircleCollider * a, CircleCollider * b, Vector2* pointOfContact)
	{
		if (a->IsActive() == true && b->IsActive() == true)
		{
			//Calculate the collision specifics
			Vector2 positionA = a->GetPosition();
			Vector2 positionB = b->GetPosition();
			float distance = positionA.Distance(positionB);
			float radii = a->GetRadius() + b->GetRadius();
			float overlap = radii - distance;
			Vector2 normal = Vector2(positionB - positionA) / distance;
			*pointOfContact = positionB - normal * (b->GetRadius() - overlap * 0.5f);

			//If the distance squared is less than the radii squared, then there's a collision
			return distance < radii;
		}
		return false;
	}

	bool CollisionManager::CheckCollision(PointCollider* a, CircleCollider* b, Vector2* pointOfContact)
	{
		if (a->IsActive() == true && b->IsActive() == true)
		{
			Vector2 positionA = a->GetPosition();
			Vector2 positionB = b->GetPosition();
			float distance = positionA.Distance(positionB);
			float overlap = b->GetRadius() - distance;
			Vector2 normal = Vector2(positionB - positionA) / distance;
			*pointOfContact = positionB - normal * (b->GetRadius() - overlap * 0.5f);

			//If the distance squared is less than the radii squared, then there's a collision
			return distance < b->GetRadius();
		}
		return false;
	}

	bool CollisionManager::CheckCollision(LineCollider * a, LineCollider * b, Vector2* pointOfContact)
	{
		bool isIntersecting = CheckLineIntersection(a->GetRelativeStart(), a->GetRelativeEnd(), b->GetRelativeStart(), b->GetRelativeEnd(), pointOfContact);
		return isIntersecting;
	}

	bool CollisionManager::CheckCollision(LineCollider * a, CircleCollider * b, Vector2* pointOfContact)
	{
		if (a->IsActive() == true && b->IsActive() == true)
		{
			//Calculate the closest point
			Vector2 closestPoint = ClosestPointOnLine(a->GetRelativeStart(), a->GetRelativeEnd(), b->GetPosition());

			//Calculate the distance between the closest point and the center of the ball
			float distance = b->GetPosition().Distance(closestPoint);
			float overlap = b->GetRadius() - distance;
			Vector2 normal = Vector2(b->GetPosition() - closestPoint) / distance;
			*pointOfContact = b->GetPosition() - normal * (b->GetRadius() - overlap * 0.5f);

			//If the distance is less than the radius, then there's a collision
			return distance < b->GetRadius();
		}

		return false;
	}

	bool CollisionManager::CheckCollision(LineCollider * a, PointCollider* b, Vector2* pointOfContact)
	{
		if (a->IsActive() == true && b->IsActive() == true)
		{
			//Calculate the closest point of the line
			Vector2 lineStart = a->GetRelativeStart();
			Vector2 lineEnd = a->GetRelativeEnd();

			//Calculate the circle vector        
			Vector2 circleVector = b->GetPosition() - lineStart;

			//Calculate the line segment vector        
			Vector2 lineVector = lineEnd - lineStart;

			//Normalize the line segment vector        
			Vector2 normalizedVector = lineVector.Normalized();

			//Calculate the dot product between the circle vector and the normalized line segment vector       
			float magnitude = normalizedVector.DotProduct(circleVector);

			//Calculate the projection using the result of the dot product and multiply it by the normalized line segment        
			Vector2 projection = normalizedVector * magnitude;

			//Calculate the closest point on the line segment, by adding the project vector to the line start vector        
			Vector2 closestPoint = lineStart + projection;

			//Ensure the closest point is actually on the line
			closestPoint = Math::Clamp(closestPoint, lineStart, lineEnd);

			//Calculate the distance between the closest point and the center of the ball
			float distance = b->GetPosition().Distance(closestPoint);
			*pointOfContact = closestPoint;

			//If the distance is with a pixel
			return distance < 1.0f;
		}

		return false;
	}

	bool CollisionManager::CheckCollision(RectangleCollider * a, RectangleCollider * b, Vector2* pointOfContact)
	{
		if (a->IsActive() == true && b->IsActive() == true)
		{
			Vector2 cornersA[4];
			CalcualteRectangleCorners(a->GetPosition(), a->GetWidth(), a->GetHeight(), a->GetTransformable()->GetTransformMatrix().GetRadians(), cornersA);

			Vector2 cornersB[4];
			CalcualteRectangleCorners(b->GetPosition(), b->GetWidth(), b->GetHeight(), b->GetTransformable()->GetTransformMatrix().GetRadians(), cornersB);

			//Segments array
			LineSegment segmentsA[4] =
			{
				LineSegment(cornersA[0], cornersA[1]),
				LineSegment(cornersA[1], cornersA[2]),
				LineSegment(cornersA[2], cornersA[3]),
				LineSegment(cornersA[3], cornersA[0]),
			};

			//Segments array
			LineSegment segmentsB[4] =
			{
				LineSegment(cornersB[0], cornersB[1]),
				LineSegment(cornersB[1], cornersB[2]),
				LineSegment(cornersB[2], cornersB[3]),
				LineSegment(cornersB[3], cornersB[0]),
			};

			//Loop through the Segments and check for intersection
			for (int a = 0; a < 4; a++)
			{
				for (int b = 0; b < 4; b++)
				{
					//Check the line against the left side of the rectangle
					bool isIntersecting = CheckLineIntersection(segmentsA[a].start, segmentsA[a].end, segmentsB[b].start, segmentsB[b].end, pointOfContact);

					//Was there collision
					if (isIntersecting == true)
					{
						return true;
					}
				}
			}
		}
		return false;
	}

	bool CollisionManager::CheckCollision(CircleCollider * a, RectangleCollider * b, Vector2* pointOfContact)
	{
		if (a->IsActive() == true && b->IsActive() == true)
		{
			Vector2 closestPoint = Vector2::Zero;
			Vector2 circlePosition = a->GetPosition();
			Vector2 rectCenter = b->GetPosition();
			float rectLeftEdge = rectCenter.x - b->GetWidth() * 0.5f;
			float rectRightEdge = rectCenter.x + b->GetWidth() * 0.5f;
			float rectTopEdge = rectCenter.y + b->GetHeight() * 0.5f;
			float rectBottomEdge = rectCenter.y - b->GetHeight() * 0.5f;
			float rectRadians = b->GetTransformable()->GetTransformMatrix().GetRadians();

			//Rotate circle's center point
			float unrotatedCircleX = cosf(rectRadians) * (circlePosition.x - rectCenter.x) - sinf(rectRadians) * (circlePosition.y - rectCenter.y) + rectCenter.x;
			float unrotatedCircleY = sinf(rectRadians) * (circlePosition.x - rectCenter.x) + cosf(rectRadians) * (circlePosition.y - rectCenter.y) + rectCenter.y;

			//Find the unrotated closestPoint.x from center of unrotated circle
			if (unrotatedCircleX < rectLeftEdge) 
			{
				closestPoint.x = rectLeftEdge;
			}
			else if (unrotatedCircleX > rectRightEdge) 
			{
				closestPoint.x = rectRightEdge;
			}
			else 
			{
				closestPoint.x = unrotatedCircleX;
			}

			//Find the unrotated closestPoint.y from center of unrotated circle
			if (unrotatedCircleY < rectBottomEdge) 
			{
				closestPoint.y = rectBottomEdge;
			}
			else if (unrotatedCircleY > rectTopEdge) 
			{
				closestPoint.y = rectTopEdge;
			}
			else 
			{
				closestPoint.y = unrotatedCircleY;
			}

			//Calculate the distance between the closest point and the unrotated circle
			float distance = Vector2(unrotatedCircleX, unrotatedCircleY).Distance(closestPoint);
			float overlap = a->GetRadius() - distance;
			Vector2 normal = Vector2(b->GetPosition() - a->GetPosition()) / Vector2(b->GetPosition()).Distance(a->GetPosition());
			*pointOfContact = a->GetPosition() + normal * (a->GetRadius() - overlap);
			return distance < a->GetRadius();
		}

		return false;
	}

	bool CollisionManager::CheckCollision(PointCollider * a, RectangleCollider * b, Vector2* pointOfContact)
	{
		if (a->IsActive() == true && b->IsActive() == true)
		{
			Vector2 closestPoint = Vector2::Zero;
			Vector2 pointPosition = a->GetPosition();
			Vector2 rectCenter = b->GetPosition();
			float rectLeftEdge = rectCenter.x - b->GetWidth() * 0.5f;
			float rectRightEdge = rectCenter.x + b->GetWidth() * 0.5f;
			float rectTopEdge = rectCenter.y + b->GetHeight() * 0.5f;
			float rectBottomEdge = rectCenter.y - b->GetHeight() * 0.5f;
			float rectRadians = b->GetTransformable()->GetTransformMatrix().GetRadians();

			//Rotate point
			float unrotatedPointX = cosf(rectRadians) * (pointPosition.x - rectCenter.x) - sinf(rectRadians) * (pointPosition.y - rectCenter.y) + rectCenter.x;
			float unrotatedPointY = sinf(rectRadians) * (pointPosition.x - rectCenter.x) + cosf(rectRadians) * (pointPosition.y - rectCenter.y) + rectCenter.y;

			Vector2 unrotatedPoint = Vector2(unrotatedPointX, unrotatedPointY);
			Vector2 closestPointLeft = ClosestPointOnLine(Vector2(rectLeftEdge, rectTopEdge), Vector2(rectLeftEdge, rectBottomEdge), unrotatedPoint);
			Vector2 closestPointRight = ClosestPointOnLine(Vector2(rectRightEdge, rectTopEdge), Vector2(rectRightEdge, rectBottomEdge), unrotatedPoint);
			Vector2 closestPointTop = ClosestPointOnLine(Vector2(rectLeftEdge, rectTopEdge), Vector2(rectRightEdge, rectTopEdge), unrotatedPoint);
			Vector2 closestPointBottom = ClosestPointOnLine(Vector2(rectLeftEdge, rectBottomEdge), Vector2(rectRightEdge, rectBottomEdge), unrotatedPoint);

			float distanceLeft = closestPointLeft.Distance(unrotatedPoint);
			float distanceRight = closestPointRight.Distance(unrotatedPoint);
			float distanceTop = closestPointTop.Distance(unrotatedPoint);
			float distanceBottom = closestPointBottom.Distance(unrotatedPoint);

			float distance = fminf(distanceLeft, distanceRight);
			distance = fminf(distance, distanceTop);
			distance = fminf(distance, distanceBottom);

			float overlap = distance;
			Vector2 normal = Vector2(b->GetPosition() - a->GetPosition()) / Vector2(b->GetPosition()).Distance(a->GetPosition());
			*pointOfContact = b->GetPosition() - normal * overlap * 0.5f;

			return unrotatedPointX > rectLeftEdge && unrotatedPointX < rectRightEdge && unrotatedPointY > rectBottomEdge && unrotatedPointY < rectTopEdge;
		}

		return false;
	}

	bool CollisionManager::CheckCollision(LineCollider * a, RectangleCollider * b, Vector2* pointOfContact)
	{
		if (a->IsActive() == true && b->IsActive() == true)
		{
			Vector2 rectCenter = b->GetPosition();
			float rectLeftEdge = rectCenter.x - b->GetWidth() * 0.5f;
			float rectRightEdge = rectCenter.x + b->GetWidth() * 0.5f;
			float rectTopEdge = rectCenter.y + b->GetHeight() * 0.5f;
			float rectBottomEdge = rectCenter.y - b->GetHeight() * 0.5f;
			float rectRadians = b->GetTransformable()->GetTransformMatrix().GetRadians();

			//Rotate the start point
			Vector2 unrotatedStart;
			unrotatedStart.x = cosf(rectRadians) * (a->GetRelativeStart().x - rectCenter.x) - sinf(rectRadians) * (a->GetRelativeStart().y - rectCenter.y) + rectCenter.x;
			unrotatedStart.y = sinf(rectRadians) * (a->GetRelativeStart().x - rectCenter.x) + cosf(rectRadians) * (a->GetRelativeStart().y - rectCenter.y) + rectCenter.y;

			//Rotate the end point
			Vector2 unrotatedEnd;
			unrotatedEnd.x = cosf(rectRadians) * (a->GetRelativeEnd().x - rectCenter.x) - sinf(rectRadians) * (a->GetRelativeEnd().y - rectCenter.y) + rectCenter.x;
			unrotatedEnd.y = sinf(rectRadians) * (a->GetRelativeEnd().x - rectCenter.x) + cosf(rectRadians) * (a->GetRelativeEnd().y - rectCenter.y) + rectCenter.y;

			//Segments array
			LineSegment segments[4] =
			{
				LineSegment(Vector2(rectLeftEdge, rectTopEdge), Vector2(rectLeftEdge, rectBottomEdge)),
				LineSegment(Vector2(rectRightEdge, rectTopEdge), Vector2(rectRightEdge, rectBottomEdge)),
				LineSegment(Vector2(rectLeftEdge, rectTopEdge), Vector2(rectRightEdge, rectTopEdge)),
				LineSegment(Vector2(rectLeftEdge, rectBottomEdge), Vector2(rectRightEdge, rectBottomEdge)),
			};

			//Loop through the Segments and check for intersection
			for (int i = 0; i < 4; i++)
			{
				//Check the line against the left side of the rectangle
				bool isIntersecting = CheckLineIntersection(unrotatedStart, unrotatedEnd, segments[i].start, segments[i].end, pointOfContact);

				//Was there collision
				if (isIntersecting == true)
				{
					return true;
				}
			}
		}
		return false;
	}
	bool CollisionManager::CheckLineIntersection(Vector2 startA, Vector2 endA, Vector2 startB, Vector2 endB, Vector2 * intersection)
	{
		float uA = ((endB.x - startB.x)*(startA.y - startB.y) - (endB.y - startB.y)*(startA.x - startB.x)) / ((endB.y - startB.y)*(endA.x - startA.x) - (endB.x - startB.x) * (endA.y - startA.y));
		float uB = ((endA.x - startA.x)*(startA.y - startB.y) - (endA.y - startA.y)*(startA.x - startB.x)) / ((endB.y - startB.y)*(endA.x - startA.x) - (endB.x - startB.x)* (endA.y - startA.y));

		//:ines are colliding
		if (uA >= 0.0f && uA <= 1.0f && uB >= 0.0f && uB <= 1.0f)
		{
			(*intersection).x = startA.x + (uA * (endA.x - startA.x));
			(*intersection).y = startA.y + (uA * (endA.y - startA.y));
			return true;
		}

		return false;
	}

	void CollisionManager::CalcualteRectangleCorners(Vector2 center, float width, float height, float radians, Vector2 corners[4])
	{
		Vector2 x(cos(radians), sin(radians));
		Vector2 y(-sin(radians), cos(radians));

		x *= width * 0.5f;
		y *= height * 0.5f;

		corners[0] = center - x - y;
		corners[1] = center + x - y;
		corners[2] = center + x + y;
		corners[3] = center - x + y;
	}

	Vector2 CollisionManager::ClosestPointOnLine(Vector2 start, Vector2 end, Vector2 point)
	{
		//Calculate the closest point of the line
		Vector2 lineStart = start;
		Vector2 lineEnd = end;

		//Calculate the circle vector        
		Vector2 circleVector = point - lineStart;

		//Calculate the line segment vector        
		Vector2 lineVector = lineEnd - lineStart;

		//Normalize the line segment vector        
		Vector2 normalizedVector = lineVector.Normalized();

		//Calculate the dot product between the circle vector and the normalized line segment vector       
		float magnitude = normalizedVector.DotProduct(circleVector);

		//Calculate the projection using the result of the dot product and multiply it by the normalized line segment        
		Vector2 projection = normalizedVector * magnitude;

		//Calculate the closest point on the line segment, by adding the project vector to the line start vector        
		Vector2 closestPoint = lineStart + projection;

		//Ensure the closest point is actually on the line
		closestPoint = Math::Clamp(closestPoint, lineStart, lineEnd);
		return closestPoint;
	}
}