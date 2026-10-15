#pragma once
#include <string>
#include <vector>
#include "MovingMessageHandler.h"
#include "raylib.h"

class Button {
protected:
	Rectangle rect;
public:
	Button(const std::string& label, Rectangle rect);
	bool isClicked(Vector2 mouse) const;
	virtual void draw() const;
	std::string label;
};

class GlyphButton : public Button {
public:
	GlyphButton(Rectangle rect);
	void draw() const;
	std::vector<unsigned char> glyphCodes;
};

#define ADD_GLYPH_BUTTON(arr) 		int arr_width = sizeof(arr[0]) / sizeof(arr[0][0]); \
									int arr_height = sizeof(arr) / sizeof(arr[0]); \
									addGlyphButtons(&arr[0][0], arr_width, arr_height);


class MovingMessageComposer {
public:
	MovingMessageComposer(MovingMessageHandler& handler);
	void processMouseInput(Vector2 mouse);
	void processActionButtonClick(Button* action);
	void processGlyphButtonClick(GlyphButton* glyph);
	void addGlyphButtons(unsigned char* font, int columns, int rows);
	void displayOptions();
	void resetComposer();
	bool detectMergingGlyph(GlyphButton* glyph);
private:
	MovingMessageHandler& messageHandler;
	bool isInitialized = false;
	std::vector<Button> actionButtons;
	std::vector<GlyphButton> glyphButtons;
};
