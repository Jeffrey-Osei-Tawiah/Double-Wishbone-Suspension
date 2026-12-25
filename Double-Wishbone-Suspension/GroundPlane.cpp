#include "GroundPlane.h"
#include "GroundModelComponent.h"

GroundPlane::GroundPlane(Actor* car)
	:mCar(car)
{
	SetPosition(car->GetPosition() - glm::vec3(0, 0.2, 0));
	mPlane = new GroundModelComponent(this, "Assets/ground.obj");
	mPlane->SetCellSize(2.0f);
}

void GroundPlane::UpdateActor(float deltaTime)
{
	mOffset += glm::vec2(0, 5) * deltaTime;
	mOffset = glm::mod(mOffset, mCellSize);
	mPlane->SetOffset(mOffset);
}
