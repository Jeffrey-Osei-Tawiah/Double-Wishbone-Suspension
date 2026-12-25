#pragma once
#include "Actor.h"

class GroundPlane : public Actor
{
public:
	GroundPlane(glm::vec3 position);
	void UpdateBoundaries();
	void UpdateActor(float deltaTime)override;
private:
	// Ground actor matrix
	Actor* mPanels[3][3];
};

