#pragma once
#include "Actor.h"

// Create lookat function which takes a position or actor to look at
class Camera :	public Actor
{
private:
	Camera();
public:
	enum CameraState
	{
		FIRST_PERSON,
		FOLLOW
	};
	static Camera* Instance();
	void OnMouseMotion(const glm::vec2& motion)override;
	void ActorInput(const glm::vec2& movementAxis)override;
	void UpdateActor(float deltaTime)override;
	const glm::mat4& GetView()const { return mView; }

	void SetCameraState(CameraState state) { mCamState = state; }
	void FollowActor(Actor* actor) { mFollowActor = actor; }

private:
	void FirstPersonCamera(float deltaTime);
	void FollowCamera(float deltaTime);

	static Camera* mInstance;
	CameraState mCamState;
	glm::mat4 mView;

	glm::vec3 mCamDir;
	glm::vec3 mUp;
	glm::vec2 mMouseDelta;
	float angleX;
	float angleY;
	glm::vec2 mMoveAxis;

	Actor* mFollowActor;
};

