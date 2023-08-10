#pragma once

#include "../Collision/Collider.h"
#include "../Math/Rotation.h"
#include "../Math/Vector2.h"
#include "../Math/Matrix.h"
#include <vector>


namespace GameDev2D
{
	class CollisionCallback;
	class CircleCollider;
	class RectangleCollider;
	class PointCollider;
	class LineCollider;

    class Transformable
    {
    public:
        Transformable();
		Transformable(const Transformable& transformable);
		virtual ~Transformable();

        //Returns the Transformation matrix
        Matrix GetTransformMatrix();

        //Returns the Position of the Transformable object
        Vector2 GetPosition();

        //Sets the Position of the Transformable object
        void SetPosition(Vector2 position);

		//Sets the Position of the Transformable object
		void SetPosition(float x, float y);

		//Sets the Position along the x-axis of the Transformable object
		void SetPositionX(float x);

		//Sets the Position along the y-axis of the Transformable object
		void SetPositionY(float y);

        //Translates the Transformable object from its current position
        void Translate(Vector2 offset);

        //Returns the Angle of the Transformable object in Degrees
        float GetDegrees();

		//Returns the Angle of the Transformable object in Radians
		float GetRadians();

        //Sets the Angle of the Transformable object in Degrees
        void SetDegrees(float degrees);

		//Sets the Angle of the Transformable object in Degrees
		void SetRadians(float radians);

        //Rotates the Transformable object from its current angle
        void Rotate(Rotation& rotation);

        //Returns the direction vector of the Transformable object
        Vector2 GetDirection();

        //Sets the direction vector of the Transformable object
        void SetDirection(Vector2 direction);

        //Returns the scale of the Transformable object
        Vector2 GetScale();

        //Sets the scale of the Transformable object
        void SetScale(Vector2 scale);

		//Sets the scale of the Transformable object
		void SetScale(float scaleX, float scaleY);

		//Sets the scale along the x-axis of the Transformable object
		void SetScaleX(float scaleX);

		//Sets the scale along the y-axis of the Transformable object
		void SetScaleY(float scaleY);

		//Attach this Transformable to a parent Transformable, it will move, rotate and scale with the parent Transformable
		void AttachTo(Transformable* parent);

		//Returns the parent Transformable
		Transformable* GetParent();

		//Methods to add Circle colliders to the transformable
		CircleCollider* AddCircleCollider(float radius, CollisionCallback* callback = nullptr);
		CircleCollider* AddCircleCollider(float radius, const Vector2& offset, CollisionCallback* callback = nullptr);
		CircleCollider* AddCircleCollider(float radius, CollisionFilter filter, CollisionCallback* callback = nullptr);
		CircleCollider* AddCircleCollider(float radius, const Vector2& offset, CollisionFilter filter, CollisionCallback* callback = nullptr);

		//Methods to add Rectangle colliders to the transformable
		RectangleCollider* AddRectangleCollider(float width, float height, CollisionCallback* callback = nullptr);
		RectangleCollider* AddRectangleCollider(float width, float height, const Vector2& offset, CollisionCallback* callback = nullptr);
		RectangleCollider* AddRectangleCollider(float width, float height, CollisionFilter filter, CollisionCallback* callback = nullptr);
		RectangleCollider* AddRectangleCollider(float width, float height, const Vector2& offset, CollisionFilter filter, CollisionCallback* callback = nullptr);

		//Methods to add Point colliders to the transformable
		PointCollider* AddPointCollider(CollisionCallback* callback = nullptr);
		PointCollider* AddPointCollider(const Vector2& offset, CollisionCallback* callback = nullptr);
		PointCollider* AddPointCollider(CollisionFilter filter, CollisionCallback* callback = nullptr);
		PointCollider* AddPointCollider(const Vector2& offset, CollisionFilter filter, CollisionCallback* callback = nullptr);

		//Methods to add Line colliders to the transformable
		LineCollider* AddLineCollider(const Vector2& start, const Vector2& end, CollisionCallback* callback = nullptr);
		LineCollider* AddLineCollider(const Vector2& start, const Vector2& end, const Vector2& offset, CollisionCallback* callback = nullptr);
		LineCollider* AddLineCollider(const Vector2& start, const Vector2& end, CollisionFilter filter, CollisionCallback* callback = nullptr);
		LineCollider* AddLineCollider(const Vector2& start, const Vector2& end, const Vector2& offset, CollisionFilter filter, CollisionCallback* callback = nullptr);

		//Returns the numbers of colliders
		size_t GetNumberOfColliders();

		//Return collider at the specified index, can return nullptr if the index is out of bounds
		Collider* GetColliderAtIndex(int index);

		//Removes the collider at the specified index
		void RemoveColliderAtIndex(int index);

		//Removes all colliders attached to the Transformable
		void RemoveAllColliders();

        //Logs the position, rotation and scale data to the output window
        void Log();

    protected:
		virtual void TransformMatrixIsDirty();

        //Member variables
        Matrix m_Transform;
        Rotation m_Rotation;
        Vector2 m_Position;
        Vector2 m_Scale;
        bool m_IsTransformMatrixDirty;
		Transformable* m_Parent;
		std::vector<Collider*> m_Colliders;
    };
}
