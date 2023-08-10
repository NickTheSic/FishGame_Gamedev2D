#include "LineCollider.h"
#include "../Core/Transformable.h"
#include "../Math/Matrix.h"


namespace GameDev2D
{
	LineCollider::LineCollider(Transformable* aTransformable, const Vector2& aStart, const Vector2& aEnd, CollisionCallback* aCallback) : Collider(aTransformable, Vector2::Zero, aCallback)
	{
		m_Start = aStart;
		m_End = aEnd;
	}

	LineCollider::LineCollider(Transformable* aTransformable, const Vector2& aStart, const Vector2& aEnd, const Vector2& aOffset, CollisionCallback* aCallback) : Collider(aTransformable, aOffset, aCallback)
	{
		m_Start = aStart;
		m_End = aEnd;
	}

	LineCollider::~LineCollider()
	{
	}

	Collider::Type LineCollider::GetType()
	{
		return Collider::Line;
	}

	void LineCollider::SetStart(const Vector2 & start)
	{
		m_Start = start;
	}

	void LineCollider::SetEnd(const Vector2 & end)
	{
		m_End = end;
	}

	Vector2 LineCollider::GetStart()
	{
		return m_Start;
	}

	Vector2 LineCollider::GetEnd()
	{
		return m_End;
	}

	Vector2 LineCollider::GetRelativeStart()
	{
		Matrix result = GetTransformable()->GetTransformMatrix() * Matrix::MakeTranslation(GetOffset() + GetStart());
		return result.GetTranslation();
	}

	Vector2 LineCollider::GetRelativeEnd()
	{
		Matrix result = GetTransformable()->GetTransformMatrix() * Matrix::MakeTranslation(GetOffset() + GetEnd());
		return result.GetTranslation();
	}
}