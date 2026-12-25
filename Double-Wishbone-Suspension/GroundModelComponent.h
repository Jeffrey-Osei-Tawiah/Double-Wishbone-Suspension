#pragma once
#include "ModelComponent.h"
class GroundModelComponent : public ModelComponent
{
public:
	GroundModelComponent(class Actor* actor, const std::string& modelFileName, class Car* car);
	void Draw(class Shader* shader) override;

	void SetCellSize(const float cellSize) { mCellSize = cellSize; }
	void SetOffset(const glm::vec2& offset) { mOffset = offset; }

private:
	float mCellSize;
	glm::vec2 mOffset;
	class Car* mCar;
};

