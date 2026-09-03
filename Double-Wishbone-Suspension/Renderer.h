#pragma once
#include <vector>
#include "Shader.h"
class Renderer
{
public:
	Renderer();
	//~Renderer();

	void AddModelComponent(class ModelComponent* model);
	void RemoveModelComponent(class ModelComponent* model);

	void LoadShaders();

	void Draw();
private:
	std::vector<class ModelComponent*> mModels;
	std::vector<class SkeletalModelComponent*> mSkeletalModels;
	Shader* mShader;
	Shader* mSkinnedShader;
};

