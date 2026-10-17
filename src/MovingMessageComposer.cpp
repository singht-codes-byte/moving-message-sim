#include "MovingMessageComposer.h"
#include "raylib.h"

MovingMessageComposer::MovingMessageComposer(MovingMessageHandler& handler, FontManager& fontManager)
    : messageHandler(handler)
	, fontManager(fontManager)
{
}

void MovingMessageComposer::processMouseInput(Vector2 mouse)
{
	for (auto& button : actionButtons)
	{
		if (button.isClicked(mouse))
		{
			processActionButtonClick(&button);
			return;
		}
	}
	for (auto& button : glyphButtons)
	{
		if (button.isClicked(mouse))
		{
			processGlyphButtonClick(&button);
			return;
		}
	}
}

void MovingMessageComposer::processActionButtonClick(Button* button)
{
	if (button->label == "Space") {
		messageHandler.addSpace(5);
		messageHandler.shiftMessage(5);
	}
	else if (button->label == "Del") {
		messageHandler.removeGlyphFromMessage();
	}
	else
	{
		int numGlyphs = fontManager.GetActiveFont()->getGlyphCount(button->label);
		if (numGlyphs > 0)
		{
			addGlyphButtons(button->label, numGlyphs);
		}
	}
}

void MovingMessageComposer::processGlyphButtonClick(GlyphButton* button)
{
	if (detectMergingGlyph(button))
	{
		messageHandler.mergeGlyphToMessage(button->glyphCodes);
	}
	else
	{
		messageHandler.addGlyphToMessage(button->glyphCodes);
		messageHandler.shiftMessage(button->glyphCodes.size());
	}
}

void MovingMessageComposer::addGlyphButtons(const std::string& type, int numGlyphs)
{
	glyphButtons.clear();

	int button_grid_max_cols = 10;

	int button_grid_col = 0;
	int button_grid_row = 0;

	float buttonWidth = 60;
	float buttonHeight = 60;
	float offset = 20;

	for (int row = 0; row < numGlyphs; ++row) {
		GlyphButton glyphBtn(Rectangle{
			200 + button_grid_col * (buttonWidth + offset),
			50 + button_grid_row * (buttonHeight + offset),
			buttonWidth,
			buttonHeight
			});

		glyphBtn.glyphCodes = fontManager.GetActiveFont()->getGlyphCode(type, row);

		glyphButtons.push_back(glyphBtn);

		++button_grid_col;
		if (button_grid_col >= button_grid_max_cols) {
			button_grid_col = 0;
			++button_grid_row;
		}
	}
}

void MovingMessageComposer::displayOptions()
{
	if (!isInitialized) {
		float buttonWidth = 180;
		float buttonHeight = 40;
		float offset = 55;
		float button_y = 50;

		for (auto& type : fontManager.GetActiveFont()->getTypeList())
		{
			actionButtons.push_back(Button(type, Rectangle{ 10, button_y, buttonWidth, buttonHeight }));
			button_y += offset;
		}

		actionButtons.push_back(Button("Space",			Rectangle{ 10, button_y, buttonWidth, buttonHeight }));
		button_y += offset;
		actionButtons.push_back(Button("Del",			Rectangle{ 10, button_y, buttonWidth, buttonHeight }));
		button_y += offset*4;

		messageHandler.clearGrid();
		messageHandler.setGridStartPosition({ 20, button_y }); // TODO hardcode y pos here
		isInitialized = true;
	}
	for (auto& button : actionButtons) {
		button.draw();
	}
	for (auto& button : glyphButtons) {
		button.draw();
	}
	messageHandler.renderGrid();
}

void MovingMessageComposer::resetComposer()
{
	isInitialized = false;
	actionButtons.clear();
}

bool MovingMessageComposer::detectMergingGlyph(GlyphButton* glyph)
{
	unsigned char matraMask = 0b01111000;
	for (auto& byte : glyph->glyphCodes) {
		if (byte & matraMask)
			return false;
	}
	return true;
}
