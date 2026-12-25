#include "ModelComponent.h"
#include "Actor.h"
#include "Game.h"
#include "Renderer.h"
#include "Camera.h"

#include "Shader.h"

ModelComponent::ModelComponent(Actor* actor, const std::string& modelFileName, bool isSkeletal, bool isGround)
	:Component(actor, 100)
{
	mIsSkeletal = isSkeletal;
	mIsGround = isGround;
	mModel = new Model(modelFileName);
	Game::Instance()->GetRenderer().AddModelComponent(this);
}

ModelComponent::~ModelComponent()
{
	Game::Instance()->GetRenderer().RemoveModelComponent(this);
	delete mModel;
}

void ModelComponent::Draw(Shader* shader)
{
	glm::mat4 model = mActor->GetModelMatrix();
	glm::mat4 mView = Camera::Instance()->GetView();
	glm::mat4 proj = glm::perspective(glm::radians(45.0f), 800 / 600.0f, 0.1f, 100.0f);


	shader->Use();
	shader->SetMat4("model", model);
	shader->SetMat4("view", mView);
	shader->SetMat4("projection", proj);

	mModel->Draw(shader);

}
