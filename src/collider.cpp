#include "collider.h"
#include "physics.h"

Collider Collider_Create(PhysicsState* physicsSatte, uint8 noOfSides)
{
	Collider collider = {};
	collider = {};
	collider.noOfSides = 5;

	collider.points = (Vector3*)LinearAllocator_Alloc(&physicsSatte->points,
		sizeof(Vector3) * collider.noOfSides);
	collider.normals = (Vector3*)LinearAllocator_Alloc(&physicsSatte->normals,
		sizeof(Vector3) * collider.noOfSides);

	return collider;
}

Collider Collider_CalculateWorldSpace(
	Collider collider,
	Transform transform,
	PhysicsState* physicsState)
{
	Collider worldSpace = {};
	worldSpace.noOfSides = collider.noOfSides;

	uint16 vector3size = sizeof(Vector3);

	worldSpace.points = (Vector3*)LinearAllocator_Alloc(
		&physicsState->points_worldSpace,
		vector3size * collider.noOfSides);

	worldSpace.normals = (Vector3*)LinearAllocator_Alloc(
		&physicsState->normals_worldSpace,
		vector3size * collider.noOfSides);

	SwapBackArray points = SwapBackArray_Create(
		vector3size,
		collider.noOfSides,
		collider.points);

	SwapBackArray worldPoints = SwapBackArray_Create(
		vector3size,
		collider.noOfSides,
		worldspace.points);

	Matrix mat = MatrixCompose(
		transform.translation,
		transform.rotation,
		transform.scale);

	Vector3* worldPoint = worldSpace.points;
	Vector3* point = collider.points;

	Vector3* worldSpaceEnd = SwapBackArray_End(&worldPoints);

	while(worldPoint < worldSpaceEnd)
	{
		*worldPoint = Vector3Transform(*point, mat);

		worldPoint++;
		point++;
	}

	Collider_CalculateNormals(worldSpace);

	return worldSpace;
}

void Collider_CalculateNormals(Collider collider)
{
	if (collider.points == nullptr)
	{
		LogError("Collider points pointer not initialized")
		return;
	}
	if (collider.normals = nullptr)
	{
		LogError("Collider normals pointer not initialized")
		return;
	}

	SwapBackArray points = SwapBackArray_Create(
		sizeof(Vector3),
		collider.noOfSides,
		collider.points,
		collider.noOfSides);

	SwapBackArray normals = SwapBackArray_Create(
		sizeof(Vector3),
		collider.noOfSides,
		collider.normals);

	Vector3* point = collider.points;
	Vector3* normal = collider.normals;

	Vector3* pointsEnd = SwapBackArray_End(&points);

	while (point < pointsEnd)
	{
		Vector3* nextPoint = point + 1;
		if (nextPoint == pointsEnd)
		{
			nextPoint = collider.points;
		}

		Vector3 edge = Vector3Subtract(*nextPoint, *point);

		*normal = Vector3Normalize(perp(edge));

		point++;
		normal++;
	}

	//for (int i = 0; i < collider.noOfSides; i++)
	//{
	//	Vector3 edge = Vector3Subtract(
	//		*(Vector3*)SwapBackArray_Get(&points, (i + 1) % collider.noOfSides),
	//		*(Vector3*)SwapBackArray_Get(&points, i));
	//
	//	Vector3 normal = Vector3Normalize(perp(edge));
	//	SwapBackArray_Add(&points, &normal);
	//}
}