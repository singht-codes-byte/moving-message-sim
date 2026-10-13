#include "MenuContext.h"
#include "raylib.h"
#include <cctype>

int MenuContext::getScreenId() const
{
	return screen_id;
}

void MenuContext::setScreenId(char menu_option)
{
	if (menu_option == '0') {
		screen_id = SCREEN_MENU;
	}
	else if (menu_option == '1') {
		screen_id = SCREEN_OPEN;
		fname.clear(); // Clear the filename when switching to the open screen
	}
	else if (menu_option == '2') {
		screen_id = SCREEN_SAVE;
		fname.clear(); // Clear the filename when switching to the save screen
	}
	else if (menu_option == '3') {
		screen_id = SCREEN_CREATE;
	}
	else if (menu_option == '4') {
		screen_id = SCREEN_RUN;
	}
}

std::string MenuContext::getStatusMessage() const
{
	return status_message;
}

void MenuContext::setStatusMessage(const std::string& message)
{
	status_message = message;
}

std::string MenuContext::getFileName() const
{
	return fname;
}

bool MenuContext::processFileNameInput(int inputChar)
{
	if (inputChar == KEY_BACKSPACE)
	{
		if (!fname.empty())
		{
			fname.pop_back();
		}
	}
	else if (inputChar == KEY_ENTER)
	{
		return true; // Indicate that the user has finished entering the filename
	}
	else if (isascii(inputChar)) // Printable characters
	{
		fname += static_cast<char>(inputChar);
	}
	return false;
}

void MenuContext::setFileName(const std::string& filename)
{
	fname = filename;
}
