#pragma once
#include <unordered_map>
#include <SDL3/SDL.h>
#include <vector>

#include "Shader.h"
#include "Model.h"
#include "Renderer.h"

// TODO
// user interface

class Game
{
private:
	Game();

public:
	static Game* Instance();

	bool Initialize();
	void Runloop();
	void Shutdown();

	void AddActor(class Actor*);
	void RemoveActor(class Actor*);

	class Skeleton* GetSkeleton(const std::string& fileName);
	void AddSkeleton(std::string fileName, class Skeleton* skeleton);

	class Animation* GetAnimation(const std::string& fileName);
	void AddAnimation(std::string fileName, class Animation* animation);

	const std::vector<class UIScreen*>& GetUIStack() { return mUIStack; }
	void PushUI(class UIScreen* screen) { mUIStack.push_back(screen); }

	Renderer& GetRenderer() { return mRenderer; }
private:
	static Game* mInstance;
	void HandleInput();
	void Update();
	void Render();

	void LoadData();
	void UnloadData();

	SDL_Window* mWindow;
	SDL_GLContext mContext;

	bool mIsRunning;
	uint64_t mTicksCount;

	bool mUpdatingActors;
	std::vector<class Actor*> mActors;
	std::vector<class Actor*> mPendingActors;

	// Map of loaded skeletons and animation
	std::unordered_map<std::string, class Skeleton*> mSkeletons;
	std::unordered_map<std::string, class Animation*> mAnimations;

	// UI stack
	std::vector<class UIScreen*> mUIStack;

	Renderer mRenderer;

	// Simulation Components
	class Car* formulaCar;
	class GroundPlane* ground;
	class Car2D* carUI;
	//float timer = 0; // time since game began in seconds
	//float logTimer = 0; 
};
 
