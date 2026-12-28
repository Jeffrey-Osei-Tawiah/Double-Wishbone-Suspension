#include "UIScreen.h"
#include "Game.h"

UIScreen::UIScreen()
{
	mState = Active;
	Game::Instance()->PushUI(this);
}

void UIScreen::Close()
{
	mState = Closing;
	isOpened = false;
}
