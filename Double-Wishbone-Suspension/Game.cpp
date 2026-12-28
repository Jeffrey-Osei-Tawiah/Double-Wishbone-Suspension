#include "Game.h"
#include <GL/glew.h>
#include <imgui.h>
#include <backends/imgui_impl_sdl3.h>
#include <backends/imgui_impl_opengl3.h>

#include <algorithm>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Actor.h"
#include "ModelComponent.h"
#include "SkeletalModelComponent.h"
#include "Camera.h"
#include "Model.h"
#include "UIScreen.h"

#include "Car.h"
#include "GroundPlane.h"
#include "Car2D.h"
//#include "CamAngleTestUI.h"


#define FPS 60

Game* Game::mInstance = NULL;

Game::Game()
	:mWindow(NULL), mContext(NULL), mIsRunning(false), mTicksCount(0), mUpdatingActors(false)
{

}

Game* Game::Instance()
{
	if (!mInstance)
	{
		mInstance = new Game();
	}

	return mInstance;
}

bool Game::Initialize()
{
	// Initialize SDL
	if (!SDL_InitSubSystem(SDL_INIT_VIDEO))
	{
		SDL_Log("Failed to Initialize SDL: %s\n", SDL_GetError());
		return false;
	}

	// Set up window openGL configurations
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);

	SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 8);
	SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 8);
	SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 8);

	SDL_GL_SetAttribute(SDL_GL_ACCELERATED_VISUAL, true);

	// create window
	if (!(mWindow = SDL_CreateWindow("3D Model Loader", 800, 600, SDL_WINDOW_OPENGL)))
	{
		SDL_Log("Failed to Create Window: %s\n", SDL_GetError());
		return false;
	}

	// Set openGL Context
	mContext = SDL_GL_CreateContext(mWindow);

	if (!mContext)
	{
		SDL_Log("Failed to create openGL context: %s\n", SDL_GetError());
		return false;
	}

	// initialize glew
	GLenum result = glewInit();

	if (result != GLEW_OK)
	{
		SDL_Log("Failed to initialize glew: %s\n", glewGetErrorString(result));
		return false;
	}

	SDL_Log("Using GLEW %s\n", glewGetString(GLEW_VERSION));

	// Setup Imgui context
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO(); (void)io;
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard; // Enable Keyboard controls

	ImGui::StyleColorsDark();

	ImGui_ImplSDL3_InitForOpenGL(mWindow, mContext);
	ImGui_ImplOpenGL3_Init("#version 330 core");

	mIsRunning = true;
	mTicksCount = SDL_GetTicks();
	LoadData();
	return true;
}

void Game::Runloop()
{
	while (mIsRunning)
	{
		HandleInput();
		Update();
		Render();
	}
}

void Game::Shutdown()
{
	UnloadData();

	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplSDL3_Shutdown();
	ImGui::DestroyContext();

	SDL_GL_DestroyContext(mContext);
	SDL_DestroyWindow(mWindow);
	SDL_Quit();
	delete mInstance;
}

void Game::AddActor(Actor* actor)
{
	if (mUpdatingActors)
	{
		mPendingActors.push_back(actor);
	}
	else
	{
		mActors.push_back(actor);
	}
}

void Game::RemoveActor(Actor* actor)
{
	auto iter = std::find(mActors.begin(), mActors.end(), actor);

	if (iter != mActors.end())
	{
		std::iter_swap(iter, mActors.end() - 1);
		mActors.pop_back();
		return;
	}

	iter = std::find(mPendingActors.begin(), mPendingActors.end(), actor);
	if (iter != mPendingActors.end())
	{
		std::iter_swap(iter, mPendingActors.end() - 1);
		mPendingActors.pop_back();
	}
}

Skeleton* Game::GetSkeleton(const std::string& fileName)
{
	auto iter = mSkeletons.find(fileName);
	if (iter != mSkeletons.end())
	{
		return iter->second;
	}
	else return nullptr;
}

void Game::AddSkeleton(std::string fileName, Skeleton* skeleton)
{
	// Check if not already in list
	auto iter = mSkeletons.find(fileName);
	if (iter != mSkeletons.end())return;
	else
	{
		mSkeletons.emplace(fileName, skeleton);
	}
}

Animation* Game::GetAnimation(const std::string& fileName)
{
	auto iter = mAnimations.find(fileName);
	if (iter != mAnimations.end())
	{
		return iter->second;
	}
	else return nullptr;
}

void Game::AddAnimation(std::string fileName, Animation* animation)
{
	// Check if not already in list
	auto iter = mAnimations.find(fileName);
	if (iter != mAnimations.end())return;
	else
	{
		mAnimations.emplace(fileName, animation);
	}
}

void Game::HandleInput()
{
	SDL_Event event;

	while (SDL_PollEvent(&event))
	{
		ImGui_ImplSDL3_ProcessEvent(&event);
		switch (event.type)
		{
		case SDL_EVENT_QUIT:
			mIsRunning = false;
			break;
		case SDL_EVENT_KEY_DOWN:
			if (event.key.key == SDLK_ESCAPE)
				mIsRunning = false;
			break;

		case SDL_EVENT_MOUSE_MOTION:
			for (Actor* actor : mActors)
			{
				actor->OnMouseMotion(glm::vec2(-event.motion.xrel, -event.motion.yrel));
			}
			break;
		}
	}

	const bool* kState = SDL_GetKeyboardState(NULL);
	glm::vec2 movementAxis = glm::vec2(0);

	if (kState[SDL_SCANCODE_A])
		movementAxis.x += -1;
	if (kState[SDL_SCANCODE_D])
		movementAxis.x += 1;
	if (kState[SDL_SCANCODE_W])
		movementAxis.y += 1;
	if (kState[SDL_SCANCODE_S])
		movementAxis.y += -1;

	for (Actor* actor : mActors)
	{
		actor->ActorInput(movementAxis);
	}
}

void Game::Update()
{
	// implement fixed framerate
	while ((SDL_GetTicks() - mTicksCount) < (1.0f / FPS) * 1000)
	{
		SDL_Delay(((1.0f / FPS) * 1000) - (SDL_GetTicks() - mTicksCount));
	}

	float deltaTime = (SDL_GetTicks() - mTicksCount) / 1000.0f;
	mTicksCount = SDL_GetTicks();

	mUpdatingActors = true;
	for (Actor* actor : mActors)
	{
		actor->Update(deltaTime);
	}
	mUpdatingActors = false;

	for (Actor* actor : mPendingActors)
	{
		mActors.push_back(actor);
	}
	mPendingActors.clear();

	for (auto iter = mActors.begin(); iter != mActors.end(); iter++)
	{
		if ((*iter)->GetState() == Actor::EDead)
		{
			delete (*iter);
			iter--;
		}
	}

	// Start new ImGui frame
	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplSDL3_NewFrame();
	ImGui::NewFrame();

	// Update UI
	for (auto ui : mUIStack)
	{
		if (ui->GetState() == UIScreen::Active)
		{
			ui->Update(deltaTime);
		}
	}

	for (auto iter = mUIStack.begin(); iter != mUIStack.end(); iter++)
	{
		if ((*iter)->GetState() == UIScreen::Closing)
		{
			delete (*iter);
			iter--;
		}
	}
}

void Game::Render()
{
	ImGui::Render();

	glClearColor(0.28, 0.94, 0.96, 1);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	mRenderer.Draw();
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

	SDL_GL_SwapWindow(mWindow);
}

void Game::LoadData()
{
	mRenderer.LoadShaders();
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_BLEND);
	glEnable(GL_DEPTH_TEST);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	//SDL_SetWindowRelativeMouseMode(mWindow, true);

	formulaCar = new Car(100, 1000, glm::radians(-3.f));
	glm::vec3 camPos = Camera::Instance()->GetPosition();

	Actor *testObj = new Actor();
	//ModelComponent* m = new ModelComponent(testObj, "Assets/cube.obj");
	testObj->SetPosition(-8.8f, 1.0f, -2.0f);

	//CamAngleTestUI *testUI = new CamAngleTestUI(testObj);

	Camera::Instance()->SetPosition(camPos + glm::vec3(5, 4, 12));
	Camera::Instance()->SetCameraState(Camera::FOLLOW);
	Camera::Instance()->FollowActor(testObj);

	ground = new GroundPlane(formulaCar);
	ground->SetScale(glm::vec3(2));

	carUI = new Car2D(formulaCar);
}

void Game::UnloadData()
{
	while(!mActors.empty())
	{
		delete mActors.back();
	}
}


