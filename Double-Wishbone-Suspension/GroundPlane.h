#pragma once
#include "Actor.h"

class GroundPlane : public Actor
{
public:
	GroundPlane(class Car* car);
	void UpdateActor(float deltaTime)override;
private:
	float mCellSize;
	glm::vec2 mOffset;

	class GroundModelComponent* mPlane;
	class Car* mCar;
};

