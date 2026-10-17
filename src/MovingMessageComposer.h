#pragma once
#include <string>
#include <vector>
#include "MovingMessageHandler.h"
#include "raylib.h"
#include "RayButton.h"
#include "FontManager.h"

class MovingMessageComposer {
public:
	MovingMessageComposer(MovingMessageHandler& handler, FontManager& fontManager);
	void processMouseInput(Vector2 mouse);
	void processActionButtonClick(Button* action);
	void processGlyphButtonClick(GlyphButton* glyph);
	void addGlyphButtons(const std::string& type, int numGlyphs);
	void displayOptions();
	void resetComposer();
	bool detectMergingGlyph(GlyphButton* glyph);
private:
	MovingMessageHandler& messageHandler;
	bool isInitialized = false;
	std::vector<Button> actionButtons;
	std::vector<GlyphButton> glyphButtons;
	FontManager& fontManager;
};
