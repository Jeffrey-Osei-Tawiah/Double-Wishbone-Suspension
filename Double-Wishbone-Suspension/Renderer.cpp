#include "Renderer.h"
#include <algorithm>
#include "ModelComponent.h"
#include "SkeletalModelComponent.h"
#include "GroundModelComponent.h"

Renderer::Renderer()
{
}

void Renderer::AddModelComponent(ModelComponent* model)
{
	// TODO: load model's, textures and shaders using renderer
	// renderer stores array of models and textures and shaders

	if (model->isSkeletal())
		mSkeletalModels.push_back((SkeletalModelComponent*)model);
	else if (model->isGround())
		mGroundModels.push_back((GroundModelComponent*)model);
	else mModels.push_back(model);
}

void Renderer::RemoveModelComponent(ModelComponent* model)
{
	if (model->isSkeletal())
	{
		auto iter = std::find(mSkeletalModels.begin(), mSkeletalModels.end(), (SkeletalModelComponent*)model);

		if (iter != mSkeletalModels.end())
		{
			std::iter_swap(iter, mSkeletalModels.end() - 1);
			mSkeletalModels.pop_back();
		}
	}

	else if (model->isGround())
	{
		auto iter = std::find(mGroundModels.begin(), mGroundModels.end(), (GroundModelComponent*)model);

		if (iter != mGroundModels.end())
		{
			std::iter_swap(iter, mGroundModels.end() - 1);
			mGroundModels.pop_back();
		}
	}

	else
	{
		auto iter = std::find(mModels.begin(), mModels.end(), model);

		if (iter != mModels.end())
		{
			std::iter_swap(iter, mModels.end() - 1);
			mModels.pop_back();
		}
	}
}

void Renderer::LoadShaders()
{
	if(!mShader)
		mShader = new Shader("shader.vert", "shader.frag");
	if(!mSkinnedShader)
		mSkinnedShader = new Shader("skinned.vert", "shader.frag");
	if (!mGroundShader)
		mGroundShader = new Shader("ground.vert", "ground.frag");
}

void Renderer::Draw()
{
	for (ModelComponent* model : mModels)
	{
		model->Draw(mShader);
	}

	for (SkeletalModelComponent* model : mSkeletalModels)
	{
		model->Draw(mSkinnedShader);
	}

	for (GroundModelComponent* model : mGroundModels)
	{
		model->Draw(mGroundShader);
	}
}
