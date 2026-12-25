#pragma once
#include "Actor.h"

class GroundPlane : public Actor
{
public:
	GroundPlane(Actor* car);
	void UpdateActor(float deltaTime)override;
private:
	float mCellSize = 2.0f;
	glm::vec2 mOffset;

	class GroundModelComponent* mPlane;
	class Actor* mCar;
};

