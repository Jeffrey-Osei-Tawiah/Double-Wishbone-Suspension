#pragma once
#include "ModelComponent.h"
const size_t MAX_SKELETON_BONES = 96;

class SkeletalModelComponent : protected ModelComponent
{
public:
	struct MatrixPalette
	{
		glm::mat4 mEntry[MAX_SKELETON_BONES];
	};
	SkeletalModelComponent(class Actor* actor,
		const std::string& modelFileName);

	void Draw(class Shader* shader)override;
	float PlayAnimation(const Animation* anim, float playRate);

	void ComputeMatrixPalette();

private:
	class Skeleton* mSkeleton;
	// Matrix palette
	MatrixPalette mPalette;
	// Animation currently playing
	class Animation* mAnimation;
	// Play rate of animation (1.0 is normal speed)
	float mAnimPlayRate;
	// Current time in the animation
	float mAnimTime;
};

