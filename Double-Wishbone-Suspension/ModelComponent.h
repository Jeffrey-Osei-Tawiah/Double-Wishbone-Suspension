#pragma once
#include <string>

#include "Component.h"
#include "Model.h"
class ModelComponent : protected Component
{
public:
	ModelComponent(class Actor* actor,
		const std::string& modelFileName, bool isSkeletal = false, bool isGround = false);

	bool isSkeletal()const { return mIsSkeletal; }
	bool isGround() const { return mIsGround; }

	~ModelComponent();

	virtual void Draw(class Shader* shader);
private:
	Model* mModel;
protected:
	bool mIsSkeletal = false;
	bool mIsGround = false;
};

