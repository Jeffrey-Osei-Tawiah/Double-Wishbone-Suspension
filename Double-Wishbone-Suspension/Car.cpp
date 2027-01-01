#include "Car.h"
#include "ModelComponent.h"

// Helper functions
glm::vec2 CircleIntersect(glm::vec2 p1, float r1, glm::vec2 p2, float r2, glm::vec2 prevSol);
glm::vec2 LineIntersect(glm::vec2 a1, glm::vec2 a2, glm::vec2 b1, glm::vec2 b2, float tol = 1e-6f);

// in mm and rad
Car::Car(float wishboneDist, float lWishboneLen, float tyreCamber)
	:Actor(), wishboneDist(wishboneDist * 0.001), lWishboneLen(lWishboneLen * 0.001), tyreCamber_0(tyreCamber),
	leftTyreCamber(tyreCamber), rightTyreCamber(tyreCamber), scrub(0), mMaxBumpAmplitude(0.1), mBumpSpeed(8), mWaveLength(5),
	mInputAxis(glm::vec2(0)), mMaxRollAngle(glm::radians(2.0f)), mRollAngle(0), mTime(0), mBumpAmplitude(0), mLastApplied(NONE)
{
	float x = this->lWishboneLen + tyreWishboneDist * glm::sin(tyreCamber_0);
	float y = (tyreWishboneDist * glm::cos(tyreCamber_0) - this->wishboneDist);
	this->uWishboneLen = glm::sqrt(x * x + y * y);

	lWishboneL = new Actor();
	// Global Position
	glm::vec3 pos = GetModelMatrix() * glm::vec4(0.4, 0.64, 4.3, 1.0);
	lWishboneL->SetScale(this->lWishboneLen, 1, 1);
	lWishboneL->SetPosition(pos.x, pos.y, pos.z);

	uWishboneL = new Actor();
	pos = GetModelMatrix() * glm::vec4(0.4, 0.64 + (this->wishboneDist), 4.3, 1.0);
	uWishboneL->SetPosition(pos.x, pos.y, pos.z);
	uWishboneL->SetScale(this->uWishboneLen, 1, 1);
	uWishboneL->SetRotation(glm::angleAxis(glm::tan(y / x), glm::vec3(0, 0, 1)));

	// Do the same stuff for Right side but should be mirrored
	lWishboneR = new Actor();
	// Global Position
	pos = GetModelMatrix() * glm::vec4(-0.4, 0.64, 4.3, 1.0);
	lWishboneR->SetPosition(pos.x, pos.y, pos.z);
	lWishboneR->SetScale(-this->lWishboneLen, 1, 1);

	uWishboneR = new Actor();
	pos = GetModelMatrix() * glm::vec4(-0.4, 0.64 + (this->wishboneDist), 4.3, 1.0);
	uWishboneR->SetPosition(pos.x, pos.y, pos.z);
	uWishboneR->SetScale(-this->uWishboneLen, 1, 1);
	uWishboneR->SetRotation(glm::angleAxis(-glm::tan(y / x), glm::vec3(0, 0, 1)));


	glm::vec3 tyreAttachment = glm::vec3(this->lWishboneLen, 0, 0);
	tyreL = new Actor();
	tyreL->SetPosition(lWishboneL->GetPosition() + tyreAttachment);
	tyreL->SetRotation(glm::angleAxis(-tyreCamber_0, glm::vec3(0, 0, 1)));

	tyreR = new Actor();
	tyreR->SetPosition(lWishboneR->GetPosition() - tyreAttachment);
	glm::quat rotation = glm::angleAxis(tyreCamber_0, glm::vec3(0, 0, 1)) * glm::angleAxis(glm::pi<float>(), glm::vec3(0, 1, 0));
	tyreR->SetRotation(rotation);


	initialConfig.a1 = lWishboneL->GetPosition();
	initialConfig.b1 = uWishboneL->GetPosition();
	initialConfig.a2 = initialConfig.a1 + glm::vec3(this->lWishboneLen, 0, 0);
	initialConfig.b2 = initialConfig.b1 + glm::vec3(x, y, 0);

	glm::vec2 c1 = LineIntersect(initialConfig.a1, initialConfig.a2, initialConfig.b1, initialConfig.b2);
	rAxis_0 = glm::vec2(0, c1.y);

	rAxis = rAxis_0;

	lConfig.a1 = initialConfig.a1;
	lConfig.a2 = initialConfig.a2;
	lConfig.b1 = initialConfig.b1;
	lConfig.b2 = initialConfig.b2;

	rConfig.a1 = initialConfig.a1; rConfig.a1.x *= -1;
	rConfig.b1 = initialConfig.b1; rConfig.b1.x *= -1;
	rConfig.a2 = initialConfig.a2; rConfig.a2.x *= -1;
	rConfig.b2 = initialConfig.b2; rConfig.b2.x *= -1;

	initialPos = GetPosition();
	// Calculate TrackWidth
	track = (this->lWishboneLen + 0.6) * 2;


	// Add Components to Car and other Entities
	new ModelComponent(this, "Assets/CarBody.obj");
	new ModelComponent(lWishboneL, "Assets/Wishbone.obj");
	new ModelComponent(uWishboneL, "Assets/Wishbone.obj");
	new ModelComponent(lWishboneR, "Assets/Wishbone.obj");
	new ModelComponent(uWishboneR, "Assets/Wishbone.obj");
	new ModelComponent(tyreL, "Assets/tyre.obj");
	new ModelComponent(tyreR, "Assets/tyre.obj");
}

void Car::SetSuspensionConfig(float wishboneDist, float lWishboneLen, float tyreCamber)
{
	// TODO
	// have the user set a position for the car again
	// For now car is set to (0, 0, 0)
	SetPosition(0);
	initialPos = glm::vec3(0);

	wishboneDist *= 0.001f;
	lWishboneLen *= 0.001f;
	this->lWishboneLen = lWishboneLen;
	this->wishboneDist = wishboneDist;
	tyreCamber_0 = tyreCamber;

	float x = lWishboneLen + tyreWishboneDist * glm::sin(tyreCamber_0);
	float y = (tyreWishboneDist * glm::cos(tyreCamber_0) - wishboneDist);
	this->uWishboneLen = glm::sqrt(x * x + y * y);

	// Global Position
	glm::vec3 pos = GetModelMatrix() * glm::vec4(0.4, 0.64, 4.3, 1.0);
	lWishboneL->SetScale(lWishboneLen, 1, 1);
	lWishboneL->SetPosition(pos.x, pos.y, pos.z);

	pos = GetModelMatrix() * glm::vec4(0.4, 0.64 + (wishboneDist), 4.3, 1.0);
	uWishboneL->SetPosition(pos.x, pos.y, pos.z);
	uWishboneL->SetScale(uWishboneLen, 1, 1);
	uWishboneL->SetRotation(glm::angleAxis(glm::tan(y / x), glm::vec3(0, 0, 1)));

	// Do the same stuff for Right side but should be mirrored
	// Global Position
	pos = GetModelMatrix() * glm::vec4(-0.4, 0.64, 4.3, 1.0);
	lWishboneR->SetPosition(pos.x, pos.y, pos.z);
	lWishboneR->SetScale(-lWishboneLen, 1, 1);

	pos = GetModelMatrix() * glm::vec4(-0.4, 0.64 + (wishboneDist), 4.3, 1.0);
	uWishboneR->SetPosition(pos.x, pos.y, pos.z);
	uWishboneR->SetScale(-uWishboneLen, 1, 1);
	uWishboneR->SetRotation(glm::angleAxis(-glm::tan(y / x), glm::vec3(0, 0, 1)));


	glm::vec3 tyreAttachment = glm::vec3(lWishboneLen, 0, 0);
	tyreL->SetPosition(lWishboneL->GetPosition() + tyreAttachment);
	tyreL->SetRotation(glm::angleAxis(-tyreCamber_0, glm::vec3(0, 0, 1)));

	tyreR->SetPosition(lWishboneR->GetPosition() - tyreAttachment);
	glm::quat rotation = glm::angleAxis(tyreCamber_0, glm::vec3(0, 0, 1)) * glm::angleAxis(glm::pi<float>(), glm::vec3(0, 1, 0));
	tyreR->SetRotation(rotation);


	initialConfig.a1 = lWishboneL->GetPosition();
	initialConfig.b1 = uWishboneL->GetPosition();
	initialConfig.a2 = initialConfig.a1 + glm::vec3(lWishboneLen, 0, 0);
	initialConfig.b2 = initialConfig.b1 + glm::vec3(x, y, 0);

	glm::vec2 c1 = LineIntersect(initialConfig.a1, initialConfig.a2, initialConfig.b1, initialConfig.b2);
	rAxis_0 = glm::vec2(0, c1.y);

	rAxis = rAxis_0;

	lConfig.a1 = initialConfig.a1;
	lConfig.a2 = initialConfig.a2;
	lConfig.b1 = initialConfig.b1;
	lConfig.b2 = initialConfig.b2;

	rConfig.a1 = initialConfig.a1; rConfig.a1.x *= -1;
	rConfig.b1 = initialConfig.b1; rConfig.b1.x *= -1;
	rConfig.a2 = initialConfig.a2; rConfig.a2.x *= -1;
	rConfig.b2 = initialConfig.b2; rConfig.b2.x *= -1;

	// Calculate TrackWidth
	track = (lWishboneLen + 0.6) * 2;
}

void Car::Roll(float angle)
{
	angle *= -1;
	glm::vec3 a1 = initialConfig.a1;
	glm::vec3 a2 = initialConfig.a2;
	glm::vec3 b1 = initialConfig.b1;
	glm::vec3 b2 = initialConfig.b2;

	a1 = (glm::angleAxis(angle, glm::vec3(0, 0, 1)) * (a1 - glm::vec3(rAxis_0, 0))) + glm::vec3(rAxis_0, 0);
	b1 = (glm::angleAxis(angle, glm::vec3(0, 0, 1)) * (b1 - glm::vec3(rAxis_0, 0))) + glm::vec3(rAxis_0, 0);
	float tyreWidth = (track / 2) - a2.x;
	glm::vec3 ground = glm::vec3(track / 2, 0, initialConfig.a1.z);

	a2 = glm::vec3(CircleIntersect(a1, (lWishboneLen)+tyreWidth, ground, a2.y / glm::cos(tyreCamber_0), ground + glm::vec3(glm::sin(tyreCamber_0), glm::cos(tyreCamber_0), 0) * a2.y), a2.z);
	a2 -= (a2 - a1) * glm::inversesqrt(glm::dot(a2 - a1, a2 - a1)) * tyreWidth;

	b2 = glm::vec3(CircleIntersect(b1, uWishboneLen, a2, tyreWishboneDist, b2), b2.z);

	// Calculate center of rotation
	glm::vec2 c0 = LineIntersect(a1, a2, b1, b2);

	ConfigLeftTyre(a1, a2, b1, b2);
	lConfig.a1 = a1;
	lConfig.b1 = b1;
	lConfig.a2 = a2;
	lConfig.b2 = b2;

	// Calculate for right suspension
	a1 = initialConfig.a1;
	a2 = initialConfig.a2;
	b1 = initialConfig.b1;
	b2 = initialConfig.b2;

	a1.x *= -1;
	a2.x *= -1;
	b1.x *= -1;
	b2.x *= -1;

	a1 = (glm::angleAxis(angle, glm::vec3(0, 0, 1)) * (a1 - glm::vec3(rAxis_0, 0))) + glm::vec3(rAxis_0, 0);
	b1 = (glm::angleAxis(angle, glm::vec3(0, 0, 1)) * (b1 - glm::vec3(rAxis_0, 0))) + glm::vec3(rAxis_0, 0);
	ground.x *= -1;

	a2 = glm::vec3(CircleIntersect(a1, (lWishboneLen)+tyreWidth, ground, a2.y / glm::cos(tyreCamber_0), ground + glm::vec3(glm::sin(-tyreCamber_0), glm::cos(-tyreCamber_0), 0) * a2.y), a2.z);
	a2 -= (a2 - a1) * glm::inversesqrt(glm::dot(a2 - a1, a2 - a1)) * tyreWidth;

	b2 = glm::vec3(CircleIntersect(b1, uWishboneLen, a2, tyreWishboneDist, b2), b2.z);

	// Calculate center of rotation
	glm::vec2 c1 = LineIntersect(a1, a2, b1, b2);
	rAxis = (c0 + c1) * 0.5f;

	ConfigRightTyre(a1, a2, b1, b2);
	rConfig.a1 = a1;
	rConfig.b1 = b1;
	rConfig.a2 = a2;
	rConfig.b2 = b2;

	// Rotate car body for cool effect
	glm::vec3 carPos = initialPos;
	carPos = (glm::angleAxis(angle, glm::vec3(0, 0, 1)) * (carPos - glm::vec3(rAxis_0, 0))) + glm::vec3(rAxis_0, 0);
	this->SetPosition(carPos);
	this->SetRotation(glm::angleAxis(angle, glm::vec3(0, 0, 1)));

	glm::quat rot = tyreR->GetRotation();
	float tyreRot = (angle / glm::radians(5.f)) * glm::radians(15.0f);
	rot = glm::angleAxis(tyreRot, glm::vec3(0, 1, 0)) * rot;
	tyreR->SetRotation(rot);

	rot = tyreL->GetRotation();
	rot = glm::angleAxis(tyreRot, glm::vec3(0, 1, 0)) * rot;
	tyreL->SetRotation(rot);

	mLastApplied = Car::ROLL;
}

void Car::Bump(float distance)
{
	mBumpAmplitude = distance / 1000.0f; // in meters

	glm::vec3 a1 = initialConfig.a1;
	glm::vec3 a2 = initialConfig.a2;
	glm::vec3 b1 = initialConfig.b1;
	glm::vec3 b2 = initialConfig.b2;

	a1.y -= distance * 0.001f;
	b1.y -= distance * 0.001f;

	float tyreWidth = (track / 2) - a2.x;
	glm::vec3 ground = glm::vec3(track / 2, 0, initialConfig.a1.z);

	a2 = glm::vec3(CircleIntersect(a1, (lWishboneLen)+tyreWidth, ground, a2.y / glm::cos(tyreCamber_0), ground + glm::vec3(glm::sin(tyreCamber_0), glm::cos(tyreCamber_0), 0) * a2.y), a2.z);
	a2 -= (a2 - a1) * glm::inversesqrt(glm::dot(a2 - a1, a2 - a1)) * tyreWidth;

	b2 = glm::vec3(CircleIntersect(b1, uWishboneLen, a2, tyreWishboneDist, b2), b2.z);

	// Change reference frame so that car remains stationary
	// adjust value for how much car moves

	//a1.y += distance * 0.001f;
	//b1.y += distance * 0.001f;
	//a2.y += distance * 0.001f;
	//b2.y += distance * 0.001f;

	// Calculate center of rotation
	glm::vec2 c0 = LineIntersect(a1, a2, b1, b2);

	ConfigLeftTyre(a1, a2, b1, b2);
	lConfig.a1 = a1;
	lConfig.b1 = b1;
	lConfig.a2 = a2;
	lConfig.b2 = b2;

	// scrub is the same for each tyre in this scenario
	scrub = initialConfig.a2.x - a2.x;

	// Calculate for right suspension
	a1 = initialConfig.a1;
	a2 = initialConfig.a2;
	b1 = initialConfig.b1;
	b2 = initialConfig.b2;

	a1.x *= -1;
	a2.x *= -1;
	b1.x *= -1;
	b2.x *= -1;

	a1.y -= distance * 0.001;
	b1.y -= distance * 0.001;
	ground.x *= -1;

	a2 = glm::vec3(CircleIntersect(a1, (lWishboneLen)+tyreWidth, ground, a2.y / glm::cos(tyreCamber_0), ground + glm::vec3(glm::sin(-tyreCamber_0), glm::cos(-tyreCamber_0), 0) * a2.y), a2.z);
	a2 -= (a2 - a1) * glm::inversesqrt(glm::dot(a2 - a1, a2 - a1)) * tyreWidth;

	b2 = glm::vec3(CircleIntersect(b1, uWishboneLen, a2, tyreWishboneDist, b2), b2.z);

	//a1.y += distance * 0.001f;
	//b1.y += distance * 0.001f;
	//a2.y += distance * 0.001f;
	//b2.y += distance * 0.001f;

	// Calculate center of rotation
	glm::vec2 c1 = LineIntersect(a1, a2, b1, b2);
	rAxis = (c0 + c1) * 0.5f;

	ConfigRightTyre(a1, a2, b1, b2);
	rConfig.a1 = a1;
	rConfig.b1 = b1;
	rConfig.a2 = a2;
	rConfig.b2 = b2;

	// Displace car for cool effect
	glm::vec3 carPos = initialPos;
	carPos.y -= distance * 0.001f;
	this->SetPosition(carPos);

	mLastApplied = Car::BUMP;
}

void Car::SetCurrentAsDefault()
{
	// Bump only affects ride height, does not rotate car
	if (mLastApplied == Car::BUMP)
	{
		initialConfig.a1 = lConfig.a1;
		initialConfig.a2 = lConfig.a2;
		initialConfig.b1 = lConfig.b1;
		initialConfig.b2 = lConfig.b2;
		rAxis_0 = rAxis;
		initialPos = GetPosition();
	}
}



Car::WishboneParameters Car::GetWishboneParameters() const
{
	WishboneParameters p;
 	p.initialTyreCamber = tyreCamber_0;
	p.lWishboneLen = lWishboneLen;
	p.uWishboneLen = uWishboneLen;
	p.wishboneDist = wishboneDist;
	p.tyreWishboneDist = tyreWishboneDist;

	return p;
}

void Car::UpdateActor(float deltaTime)
{
	mTime += deltaTime;

	if (mEnableBumpAnim)
	{
		float Amplitude = mMaxBumpAmplitude * 1000.0f * glm::sin(((6.28318f / mWaveLength) + uWishboneL->GetPosition().z) - mBumpSpeed * mTime);
		Bump(Amplitude);
	}
	else if (mSteering && mInputAxis.x != 0)
	{
		mEnableBumpAnim = false;
		mRollAngle += mMaxRollAngle * mInputAxis.x * deltaTime * 2;
		if (mRollAngle < -mMaxRollAngle || mRollAngle > mMaxRollAngle)
			mRollAngle = mInputAxis.x * mMaxRollAngle;

		Roll(mRollAngle);
	}
	else
	{
		if (mSteering)
		{
			mRollAngle -= mRollAngle * deltaTime * 2;
			if (glm::abs(mRollAngle) < 0.0001f)
				mRollAngle = 0;

			Roll(mRollAngle);
			mBumpAmplitude = 0;
			scrub = 0;
		}
	}
	Actor::UpdateActor(deltaTime);
}

void Car::ActorInput(const glm::vec2& movementAxis)
{
	if (!mEnableBumpAnim && mSteering)
		mInputAxis = movementAxis;
}

void Car::ConfigLeftTyre(glm::vec3 a1, glm::vec3 a2, glm::vec3 b1, glm::vec3 b2)
{
	glm::vec3 ground = glm::vec3(track / 2, 0, initialConfig.a1.z);

	leftTyreCamber = glm::atan((b2.x - a2.x) / (b2.y - a2.y));

	lWishboneL->SetPosition(a1);
	uWishboneL->SetPosition(b1);
	lWishboneL->SetRotation(glm::angleAxis(glm::atan((a2.y - a1.y) / (a2.x - a1.x)), glm::vec3(0, 0, 1)));
	uWishboneL->SetRotation(glm::angleAxis(glm::atan((b2.y - b1.y) / (b2.x - b1.x)), glm::vec3(0, 0, 1)));

	glm::quat tyreRot = glm::angleAxis(-leftTyreCamber, glm::vec3(0, 0, 1));
	glm::vec3 tyrePos = a2;
	tyrePos = tyreRot * (tyrePos - ground) + ground;
	tyreL->SetPosition(tyrePos);
	tyreL->SetRotation(tyreRot);
}

void Car::ConfigRightTyre(glm::vec3 a1, glm::vec3 a2, glm::vec3 b1, glm::vec3 b2)
{
	glm::vec3 ground = glm::vec3(-track / 2, 0, initialConfig.a1.z);

	rightTyreCamber = -glm::atan((b2.x - a2.x) / (b2.y - a2.y));

	lWishboneR->SetPosition(a1);
	uWishboneR->SetPosition(b1);
	lWishboneR->SetRotation(glm::angleAxis(glm::atan((a2.y - a1.y) / (a2.x - a1.x)), glm::vec3(0, 0, 1)));
	uWishboneR->SetRotation(glm::angleAxis(glm::atan((b2.y - b1.y) / (b2.x - b1.x)), glm::vec3(0, 0, 1)));

	glm::quat tyreRot = glm::angleAxis(rightTyreCamber, glm::vec3(0, 0, 1));
	glm::vec3 tyrePos = a2;
	tyrePos = tyreRot * (tyrePos - ground) + ground;
	tyreR->SetPosition(tyrePos);
	tyreR->SetRotation(tyreRot * glm::angleAxis(glm::pi<float>(), glm::vec3(0, 1, 0)));
}



glm::vec2 CircleIntersect(glm::vec2 p1, float r1, glm::vec2 p2, float r2, glm::vec2 prevSol)
{
	float d = glm::length(p2 - p1);
	float a = (r1 * r1 - r2 * r2 + d * d) / (2 * d);
	float h = glm::sqrt(glm::max<float>(r1 * r1 - a * a, 0));
	glm::vec2 mid = p1 + a * (p2 - p1) / d;
	glm::vec2 perp = glm::vec2(-(p2 - p1).y, (p2 - p1).x) / d;

	glm::vec2 sol1 = mid + h * perp;
	glm::vec2 sol2 = mid - h * perp;

	// branch continuity: keep the one closer to last frame
	return glm::dot(sol1 - prevSol, sol1 - prevSol) < glm::dot(sol2 - prevSol, sol2 - prevSol) ? sol1 : sol2;
}

glm::vec2 LineIntersect(glm::vec2 a1, glm::vec2 a2, glm::vec2 b1, glm::vec2 b2, float tol)
{
	// Denominator — zero exactly when the lines are parallel
	float denom = (a1.x - a2.x) * (b1.y - b2.y) - (a1.y - a2.y) * (b1.x - b2.x);

	if (std::abs(denom) < tol)
	{
		return glm::vec2(0, 0); // Parallel — point on roll axis to ground
	}
	// a = cross(a1, a2), b = cross(b3, b4)  (2D cross via glm::cross on vec3, or manual)
	float a = a1.x * a2.y - a1.y * a2.x;
	float b = b1.x * b2.y - b1.y * b2.x;

	glm::vec2 result;
	result.x = (a * (b1.x - b2.x) - (a1.x - a2.x) * b) / denom;
	result.y = (a * (b1.y - b2.y) - (a1.y - a2.y) * b) / denom;

	return result;
}
