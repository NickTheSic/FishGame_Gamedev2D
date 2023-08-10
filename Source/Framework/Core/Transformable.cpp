#include "Transformable.h"
#include "../Collision/CircleCollider.h"
#include "../Collision/RectangleCollider.h"
#include "../Collision/PointCollider.h"
#include "../Collision/LineCollider.h"
#include "../Collision/CollisionCallback.h"
#include "../Debug/Log.h"


namespace GameDev2D
{
    Transformable::Transformable() :
        m_Transform(Matrix::Identity()),
        m_Rotation(),
        m_Position(0.0f, 0.0f),
        m_Scale(1.0f, 1.0f),
        m_IsTransformMatrixDirty(false),
		m_Parent(nullptr)
	{

    }

	Transformable::Transformable(const Transformable& aTransformable) :
		m_Transform(aTransformable.m_Transform),
		m_Rotation(aTransformable.m_Rotation),
		m_Position(aTransformable.m_Position),
		m_Scale(aTransformable.m_Scale),
		m_IsTransformMatrixDirty(aTransformable.m_IsTransformMatrixDirty),
		m_Parent(aTransformable.m_Parent)
	{

    }

    Transformable::~Transformable()
    {
		RemoveAllColliders();
    }

    Matrix Transformable::GetTransformMatrix()
    {
        if (m_IsTransformMatrixDirty == true)
        {
            Matrix translationMatrix = Matrix::MakeTranslation(m_Position);
            Matrix rotationMatrix = Matrix::MakeRotation(m_Rotation);
            Matrix scaleMatrix = Matrix::MakeScale(m_Scale);

            m_Transform = translationMatrix * rotationMatrix * scaleMatrix;
            m_IsTransformMatrixDirty = false;
        }

		if (m_Parent != nullptr)
		{
			return m_Parent->GetTransformMatrix() * m_Transform;
		}

        return m_Transform;
    }

    Vector2 Transformable::GetPosition()
    {
        return m_Position;
    }

    void Transformable::SetPosition(Vector2 aPosition)
    {
		SetPosition(aPosition.x, aPosition.y);
    }

	void Transformable::SetPosition(float aX, float aY)
	{
		SetPositionX(aX);
		SetPositionY(aY);
	}

	void Transformable::SetPositionX(float aX)
	{
		m_Position.x = aX;
		TransformMatrixIsDirty();
	}

	void Transformable::SetPositionY(float aY)
	{
		m_Position.y = aY;
		TransformMatrixIsDirty();
	}

    void Transformable::Translate(Vector2 aOffset)
    {
        m_Position += aOffset;
		TransformMatrixIsDirty();
	}

    float Transformable::GetDegrees()
    {
        return m_Rotation.GetDegrees();
    }

    float Transformable::GetRadians()
    {
        return m_Rotation.GetRadians();
    }

    void Transformable::SetDegrees(float aDegrees)
    {
        m_Rotation.SetDegrees(aDegrees);
		TransformMatrixIsDirty();
	}

    void Transformable::SetRadians(float aRadians)
    {
        m_Rotation.SetRadians(aRadians);
		TransformMatrixIsDirty();
	}

    void Transformable::Rotate(Rotation& aRotation)
    {
        m_Rotation.SetRadians(m_Rotation.GetRadians() + aRotation.GetRadians());
		TransformMatrixIsDirty();
	}

    Vector2 Transformable::GetDirection()
    {
        return m_Rotation.GetDirection();
    }

    void Transformable::SetDirection(Vector2 aDirection)
    {
        m_Rotation.SetDirection(aDirection);
		TransformMatrixIsDirty();
	}

    Vector2 Transformable::GetScale()
    {
        return m_Scale;
    }

    void Transformable::SetScale(Vector2 aScale)
    {
		SetScale(aScale.x, aScale.y);
    }

	void Transformable::SetScale(float aSacleX, float aScaleY)
	{
		SetScaleX(aSacleX);
		SetScaleY(aScaleY);
	}

	void Transformable::SetScaleX(float aSacleX)
	{
		m_Scale.x = aSacleX;
		TransformMatrixIsDirty();
	}

	void Transformable::SetScaleY(float aSacleY)
	{
		m_Scale.y = aSacleY;
		TransformMatrixIsDirty();
	}

	void Transformable::AttachTo(Transformable* parent)
	{
		m_Parent = parent;
	}

	Transformable* Transformable::GetParent()
	{
		return m_Parent;
	}

	CircleCollider*  Transformable::AddCircleCollider(float radius, CollisionCallback* callback)
	{
		CircleCollider* collider = new CircleCollider(this, radius, Vector2::Zero, callback);
		m_Colliders.push_back(collider);
		return collider;
	}

	CircleCollider*  Transformable::AddCircleCollider(float radius, const Vector2& offset, CollisionCallback * callback)
	{
		CircleCollider* collider = new CircleCollider(this, radius, offset, callback);
		m_Colliders.push_back(collider);
		return collider;
	}

	CircleCollider*  Transformable::AddCircleCollider(float radius, CollisionFilter filter, CollisionCallback * callback)
	{
		CircleCollider* collider = new CircleCollider(this, radius, Vector2::Zero, callback);
		collider->GetFilter() = filter;
		m_Colliders.push_back(collider);
		return collider;
	}

	CircleCollider*  Transformable::AddCircleCollider(float radius, const Vector2& offset, CollisionFilter filter, CollisionCallback * callback)
	{
		CircleCollider* collider = new CircleCollider(this, radius, offset, callback);
		collider->GetFilter() = filter;
		m_Colliders.push_back(collider);
		return collider;
	}

	RectangleCollider* Transformable::AddRectangleCollider(float width, float height, CollisionCallback * callback)
	{
		RectangleCollider* collider = new RectangleCollider(this, width, height, Vector2::Zero, callback);
		m_Colliders.push_back(collider);
		return collider;
	}

	RectangleCollider* Transformable::AddRectangleCollider(float width, float height, const Vector2 & offset, CollisionCallback * callback)
	{
		RectangleCollider* collider = new RectangleCollider(this, width, height, offset, callback);
		m_Colliders.push_back(collider);
		return collider;
	}

	RectangleCollider* Transformable::AddRectangleCollider(float width, float height, CollisionFilter filter, CollisionCallback * callback)
	{
		RectangleCollider* collider = new RectangleCollider(this, width, height, Vector2::Zero, callback);
		collider->GetFilter() = filter;
		m_Colliders.push_back(collider);
		return collider;
	}

	RectangleCollider* Transformable::AddRectangleCollider(float width, float height, const Vector2 & offset, CollisionFilter filter, CollisionCallback * callback)
	{
		RectangleCollider* collider = new RectangleCollider(this, width, height, offset, callback);
		collider->GetFilter() = filter;
		m_Colliders.push_back(collider);
		return collider;
	}

	PointCollider* Transformable::AddPointCollider(CollisionCallback * callback)
	{
		PointCollider* collider = new PointCollider(this, callback);
		m_Colliders.push_back(collider);
		return collider;
	}

	PointCollider* Transformable::AddPointCollider(const Vector2& offset, CollisionCallback * callback)
	{
		PointCollider* collider = new PointCollider(this, offset, callback);
		m_Colliders.push_back(collider);
		return collider;
	}

	PointCollider* Transformable::AddPointCollider(CollisionFilter filter, CollisionCallback * callback)
	{
		PointCollider* collider = new PointCollider(this, callback);
		collider->GetFilter() = filter;
		m_Colliders.push_back(collider);
		return collider;
	}

	PointCollider* Transformable::AddPointCollider(const Vector2& offset, CollisionFilter filter, CollisionCallback * callback)
	{
		PointCollider* collider = new PointCollider(this, offset, callback);
		collider->GetFilter() = filter;
		m_Colliders.push_back(collider);
		return collider;
	}

	LineCollider* Transformable::AddLineCollider(const Vector2 & start, const Vector2 & end, CollisionCallback * callback)
	{
		LineCollider* collider = new LineCollider(this, start, end, Vector2::Zero, callback);
		m_Colliders.push_back(collider);
		return collider;
	}

	LineCollider* Transformable::AddLineCollider(const Vector2 & start, const Vector2 & end, const Vector2 & offset, CollisionCallback * callback)
	{
		LineCollider* collider = new LineCollider(this, start, end, offset, callback);
		m_Colliders.push_back(collider);
		return collider;
	}

	LineCollider* Transformable::AddLineCollider(const Vector2 & start, const Vector2 & end, CollisionFilter filter, CollisionCallback * callback)
	{
		LineCollider* collider = new LineCollider(this, start, end, Vector2::Zero, callback);
		collider->GetFilter() = filter;
		m_Colliders.push_back(collider);
		return collider;
	}

	LineCollider* Transformable::AddLineCollider(const Vector2 & start, const Vector2 & end, const Vector2 & offset, CollisionFilter filter, CollisionCallback * callback)
	{
		LineCollider* collider = new LineCollider(this, start, end, offset, callback);
		collider->GetFilter() = filter;
		m_Colliders.push_back(collider);
		return collider;
	}

	size_t Transformable::GetNumberOfColliders()
	{
		return m_Colliders.size();
	}

	Collider * Transformable::GetColliderAtIndex(int index)
	{
		if (index >= 0 && index < GetNumberOfColliders())
		{
			return m_Colliders.at(index);
		}
		return nullptr;
	}

	void Transformable::RemoveColliderAtIndex(int index)
	{
		if (index >= 0 && index < GetNumberOfColliders())
		{
			m_Colliders.erase(m_Colliders.begin() + index);
		}
	}

	void Transformable::RemoveAllColliders()
	{
		for (int i = 0; i < m_Colliders.size(); i++)
		{
			if (m_Colliders.at(i) != nullptr)
			{
				delete m_Colliders.at(i);
				m_Colliders.at(i) = nullptr;
			}
		}
		m_Colliders.clear();
	}

    void Transformable::Log()
    {
        Log::Message(Log::Verbosity_Debug, "[Transformable] Position(%f, %f), Rotation(%f), Scale(%f, %f)", m_Position.x, m_Position.y, m_Rotation.GetRadians(), m_Scale.x, m_Scale.y);
    }

	void Transformable::TransformMatrixIsDirty()
	{
		m_IsTransformMatrixDirty = true;
	}
}