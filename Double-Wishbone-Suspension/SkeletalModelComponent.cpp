#include "SkeletalModelComponent.h"

#include "Model.h"
#include "Game.h"

SkeletalModelComponent::SkeletalModelComponent(Actor* actor, const std::string& modelFileName)
	:ModelComponent(actor, modelFileName), mPalette(), mAnimation(nullptr), mAnimPlayRate(0), mAnimTime(0)
{
	mIsSkeletal = true;
	mSkeleton = Game::Instance()->GetSkeleton(modelFileName);
}

void SkeletalModelComponent::Draw(Shader* shader)
{
	shader->Use();
	shader->SetMat4("uMatrixPalette", &mPalette.mEntry[0], MAX_SKELETON_BONES);
	ModelComponent::Draw(shader);
}

float SkeletalModelComponent::PlayAnimation(const Animation* anim, float playRate)
{
	mAnimation = (Animation*)anim;
	mAnimTime = 0.0f;
	mAnimPlayRate = playRate;
	if (!mAnimation) { return 0.0f; }
		this->ComputeMatrixPalette();
	return mAnimation->GetDuration();
}

void SkeletalModelComponent::ComputeMatrixPalette()
{
	const std::vector<glm::mat4>& globalInvBindPoses = mSkeleton->GetGlobalInvBindPoses();
	std::vector<glm::mat4> currentPoses;
	mAnimation->GetGlobalPoseAtTime(currentPoses, mSkeleton,
		mAnimTime);
	// Setup the palette for each bone
	for (size_t i = 0; i < mSkeleton->GetNumBones(); i++)
	{
		// Global inverse bind pose matrix times current pose matrix
		mPalette.mEntry[i] = globalInvBindPoses[i] * currentPoses[i];
	}
}
