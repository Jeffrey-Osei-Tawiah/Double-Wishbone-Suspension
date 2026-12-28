#include "GroundPlane.h"
#include "GroundModelComponent.h"
#include "Car.h"

GroundPlane::GroundPlane(Car* car)
	:mCar(car), mOffset(glm::vec2(0)), mCellSize(2.f)
{
	SetPosition(car->GetPosition() - glm::vec3(25, 0.2, 0));
	mPlane = new GroundModelComponent(this, "Assets/ground.obj", mCar);
	mPlane->SetCellSize(mCellSize);
}

void GroundPlane::UpdateActor(float deltaTime)
{
	glm::vec2 axis = mCar->GetInputAxis();
	mOffset += ((axis * -3.0f) + glm::vec2(0, 18)) * deltaTime;
	mOffset = glm::mod(mOffset, mCellSize);
	mPlane->SetOffset(mOffset);
}
