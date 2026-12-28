#pragma once
#include <glm/glm.hpp>
#include <string>
class UIScreen
{
public:
	UIScreen();
	virtual ~UIScreen() {}

	// UIScreen subclasses can override
	virtual void Update(float deltaTime){}

	// Tracks if the UI is active or closing
	enum UIState { Active, Closing };
	// Set state to closing
	void Close();
	// Get State of UIScreen
	UIState GetState() const { return mState; }
	// change the title text
	void SetTitle(const std::string& text) { mTitle = text; };

protected:
	std::string mTitle;
	UIState mState;
	bool isOpened;
};

