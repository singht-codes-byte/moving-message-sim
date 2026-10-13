#pragma once

#include <string>

enum ScreenID {
	SCREEN_MENU,
	SCREEN_OPEN,
	SCREEN_SAVE,
	SCREEN_CREATE,
	SCREEN_RUN
};

class MenuContext {
public:
	int getScreenId() const;
	void setScreenId(char option);

	std::string getStatusMessage() const;
	void setStatusMessage(const std::string& message);

	std::string getFileName() const;
	bool processFileNameInput(int inputChar);
	void setFileName(const std::string& filename);

private:
	int screen_id = SCREEN_MENU;
	std::string fname;
	std::string status_message;
};
