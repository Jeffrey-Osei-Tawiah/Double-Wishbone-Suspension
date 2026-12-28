#include "Camera.h"
#include <glm/gtc/matrix_transform.hpp>
#include <SDL3/SDL_log.h>


Camera* Camera::mInstance = NULL;

Camera::Camera()
	:Actor(), mFollowActor(NULL)
{
	mView = glm::mat4(1.0f);
	mCamDir = glm::vec3(0, 0, -1);
	mUp = glm::vec3(0, 1, 0);
	mMouseDelta = glm::vec2();
	angleX = 0;
	angleY = 0;
	mMoveAxis = glm::vec2(0.0f);

	mCamState = FIRST_PERSON;
}

Camera* Camera::Instance()
{
	if (!mInstance)
	{
		mInstance = new Camera();
	}

	return mInstance;
}

void Camera::OnMouseMotion(const glm::vec2& motion)
{
	float sensitivity = 15;
	glm::vec2 delta = sensitivity * motion;

	mMouseDelta = delta;
}

void Camera::ActorInput(const glm::vec2& movementAxis)
{
	mMoveAxis = movementAxis;
}

void Camera::UpdateActor(float deltaTime)
{
	switch (mCamState)
	{
	case FIRST_PERSON:
		FirstPersonCamera(deltaTime);
		break;

	case FOLLOW:
		if (mFollowActor)
			FollowCamera(deltaTime);
		else
		{
			SDL_Log("Follow Actor not selected. Default to First Person Mode.\n");
			mCamState = FIRST_PERSON;
		}
		break;
	}
}

void Camera::FirstPersonCamera(float deltaTime)
{
	angleX += mMouseDelta.x * deltaTime;
	angleY += mMouseDelta.y * deltaTime;

	// Cap how far you look up and down
	if (glm::abs(angleY) > 60)
		angleY = 60 * glm::sign(angleY);


	// Create View Matrix
	SetRotation(glm::angleAxis(glm::radians(angleX), glm::vec3(0, 1, 0)));
	SetRotation(GetRotation() * glm::angleAxis(glm::radians(angleY), glm::vec3(1, 0, 0)));


	glm::vec3 target = GetRotation() * mCamDir;

	mView = glm::lookAt(GetPosition(), GetPosition() + target, mUp);
	mMouseDelta = glm::vec2(0);

	float speed = 20 * deltaTime;
	glm::vec3 moveDelta = mMoveAxis.y * glm::vec3(target.x, 0, target.z);
	moveDelta += mMoveAxis.x * glm::cross(target, mUp);
	moveDelta *= speed;
	SetPosition(GetPosition() + moveDelta);
}

void Camera::FollowCamera(float deltaTime)
{
	mCamDir = glm::normalize(mFollowActor->GetPosition() - GetPosition());
	mView = glm::lookAt(GetPosition(), GetPosition() + mCamDir, mUp);
}
