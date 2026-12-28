#include "GroundModelComponent.h"
#include "Actor.h"
#include "Car.h"

GroundModelComponent::GroundModelComponent(Actor* actor, const std::string& modelFileName, Car* car)
	:ModelComponent(actor, modelFileName, false, true), mCellSize(2.0f), mOffset(glm::vec2(0)), mCar(car)
{
}

void GroundModelComponent::Draw(Shader* shader)
{
	shader->Use();
	shader->SetVec2("uOffset", mOffset);
	shader->SetFloat("uCellSize", mCellSize);

	shader->SetFloat("uTime", mCar->GetTime());
	if (mCar->IsBumpAnimationEnabled())
		shader->SetFloat("uAmplitude", mCar->GetMaxBumpAmplitude());
	else shader->SetFloat("uAmplitude", 0);

	shader->SetFloat("uSpeed", mCar->GetBumpSpeed());

	ModelComponent::Draw(shader);
}
