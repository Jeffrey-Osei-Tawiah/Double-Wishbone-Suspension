#include "GroundModelComponent.h"
#include "Actor.h"

GroundModelComponent::GroundModelComponent(Actor* actor, const std::string& modelFileName)
	:ModelComponent(actor, modelFileName, false, true), mCellSize(2.0f), mOffset(glm::vec2(0))
{
}

void GroundModelComponent::Draw(Shader* shader)
{
	shader->Use();
	shader->SetVec2("uOffset", mOffset);
	shader->SetFloat("uCellSize", mCellSize);

	ModelComponent::Draw(shader);
}
