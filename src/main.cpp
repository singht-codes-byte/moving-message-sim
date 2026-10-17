#include "raylib.h"
#include <iostream>
#include <string>
#include "MenuContext.h"
#include "MovingMessageHandler.h"
#include "MovingMessageComposer.h"
#include "FontManager.h"

void HandleBackButton(Button& backButton, MenuContext& menuContext);

int main()
{
	const int screenWidth = 1024;
	const int screenHeight = 768;
	const int fontSize = 30;

	InitWindow(screenWidth, screenHeight, "raylib basic window");
	SetTargetFPS(60);

	FontManager fontManager;
	fontManager.LoadFont("hfont.h");
	fontManager.setActiveFont("hfont.h");

	MenuContext menuContext;
	MovingMessageHandler movingMessageHandler;
	MovingMessageComposer movingMessageComposer(movingMessageHandler, fontManager);
	bool stateOnEnter = true;

	// back key for all states
	Button backButton("Back", { 800, 5, 180, 40 });
	while(!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground(RAYWHITE);

		switch (menuContext.getScreenId())
		{
			case SCREEN_MENU:
			{
				char menu_option = '\0';
				if (int ch = GetKeyPressed(); ch != 0)
				{
					menu_option = static_cast<char>(ch);
					menuContext.setScreenId(ch);
					stateOnEnter = true;
				}

				DrawText("WELCOME TO MOVING MESSAGE DISPLAY PROGRAM", 10, 10, fontSize, DARKGRAY);
				DrawText("1. Open saved Message", 10, 60, fontSize, DARKGRAY);
				DrawText("2. Save Message", 10, 100, fontSize, DARKGRAY);
				DrawText("3. Create Message", 10, 140, fontSize, DARKGRAY);
				DrawText("4. RUN Message", 10, 180, fontSize, DARKGRAY);

				DrawText("Enter your choice (1-4) or ESC to exit", 10, 220, fontSize, DARKGRAY);
				DrawText(std::string(1, menu_option).c_str(), 700, 220, fontSize, DARKGRAY);

				DrawText(menuContext.getStatusMessage().c_str(), 10, 460, fontSize, DARKGRAY);
				break;
			}
			case SCREEN_OPEN:
			{
				DrawText("Open saved Message", 10, 10, fontSize, DARKGRAY);
				DrawText("Enter the file name to open:", 10, 60, fontSize, DARKGRAY);

				int fname_ch = 0;
				while (fname_ch = GetKeyPressed())
				{
					if (menuContext.processFileNameInput(fname_ch))
					{
						if (movingMessageHandler.loadMessageFromFile(menuContext.getFileName()))
						{
							menuContext.setStatusMessage("File successfully loaded with message");
						}
						else
						{
							menuContext.setStatusMessage("Error: File not found.");
						}
						menuContext.setScreenId('0'); // Return to menu after processing
					}
				}

				DrawText(menuContext.getFileName().c_str(), 10, 100, fontSize, DARKGRAY);
				HandleBackButton(backButton, menuContext);
				break;
			}
			case SCREEN_SAVE:
			{
				DrawText("Save Message", 10, 10, fontSize, DARKGRAY);
				DrawText("Enter the file name to save:", 10, 60, fontSize, DARKGRAY);

				int fname_ch = 0;
				while (fname_ch = GetKeyPressed())
				{
					if (menuContext.processFileNameInput(fname_ch))
					{
						if (movingMessageHandler.saveMessageToFile(menuContext.getFileName()))
						{
							menuContext.setStatusMessage("File successfully saved.");
						}
						else
						{
							menuContext.setStatusMessage("Error: Unable to create file.");
						}
						menuContext.setScreenId('0'); // Return to menu after processing
					}
				}

				DrawText(menuContext.getFileName().c_str(), 10, 100, fontSize, DARKGRAY);
				HandleBackButton(backButton, menuContext);
				break;
			}
			case SCREEN_CREATE:
			{
				if (stateOnEnter) {
					movingMessageComposer.resetComposer();
					stateOnEnter = false;
				}
				DrawText("Create Message", 10, 10, fontSize, DARKGRAY);
				movingMessageComposer.displayOptions();
				if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
				{
					movingMessageComposer.processMouseInput(GetMousePosition());
				}
				HandleBackButton(backButton, menuContext);
				break;
			}
			case SCREEN_RUN:
			{
				if (stateOnEnter) {
					movingMessageHandler.resetMessageScroll();
					movingMessageHandler.setGridStartPosition({ 20, 80 });
					stateOnEnter = false;
				}
				DrawText("Run Message", 10, 10, fontSize, DARKGRAY);
				if (!IsMouseButtonDown(MOUSE_LEFT_BUTTON)) // hold scrolling if mouse button pressed
				{
					movingMessageHandler.scrollMessage();
				}
				movingMessageHandler.renderGrid();
				HandleBackButton(backButton, menuContext);
				break;
			}
			default:
			{
				DrawText("Unknown screen", 10, 10, fontSize, DARKGRAY);
				HandleBackButton(backButton, menuContext);
				break;
			}
		}

		EndDrawing();
	}
	CloseWindow();
	return 0;
}

void HandleBackButton(Button& backButton, MenuContext& menuContext)
{
	backButton.draw();
	if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && backButton.isClicked(GetMousePosition()))
	{
		menuContext.setScreenId('0'); // Return to menu after processing
	}
}
