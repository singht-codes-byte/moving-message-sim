#include "MovingMessageComposer.h"
#include "raylib.h"
#include "hfont.h"

Button::Button(const std::string& label, Rectangle rect)
	: label(label), rect(rect)
{}

bool Button::isClicked(Vector2 mouse) const
{
	if (CheckCollisionPointRec(mouse, rect))
		return true;
	return false;
}

void Button::draw() const
{
	DrawRectangleRec(rect, LIGHTGRAY);

	int fontSize = 20;
	int textWidth = MeasureText(label.c_str(), fontSize);

	DrawText(
		label.c_str(),
		rect.x + (rect.width - textWidth) / 2,
		rect.y + (rect.height - fontSize) / 2,
		fontSize,
		DARKGRAY);
}

GlyphButton::GlyphButton(Rectangle rect) :
	Button("", rect)
{}

void GlyphButton::draw() const
{
	DrawRectangleRec(rect, LIGHTGRAY);

	const int x_offset = 7;
	const int y_offset = 7;
	const int radius = 3;
	int x = rect.x + x_offset;
	int y = rect.y + y_offset;
	for (size_t col = 0; col < glyphCodes.size(); ++col)
	{
		unsigned char columnData = glyphCodes[col];
		for (int row = 0; row < 8; ++row)
		{
			bool isOn = (columnData & (1 << row)) != 0;
			Color color = isOn ? RED : WHITE;
			DrawCircle(x + x_offset * col, y + y_offset * row, radius, color);
		}
	}

}

MovingMessageComposer::MovingMessageComposer(MovingMessageHandler& handler)
    : messageHandler(handler)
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
	if (button->label == "General Char") {
		ADD_GLYPH_BUTTON(full_char)
	}
	else if (button->label == "Half Char") {
		ADD_GLYPH_BUTTON(half_char)
	}
	else if (button->label == "Matra") {
		ADD_GLYPH_BUTTON(matra)
	}
	else if (button->label == "Special Char") {
		ADD_GLYPH_BUTTON(special_char)
	}
	else if (button->label == "Space") {
		messageHandler.addSpace(5);
		messageHandler.shiftMessage(5);
	}
	else if (button->label == "Del") {
		messageHandler.removeGlyphFromMessage();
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

void MovingMessageComposer::addGlyphButtons(unsigned char* font, int columns, int rows)
{
	glyphButtons.clear();

	int button_grid_max_cols = 10;

	int button_grid_col = 0;
	int button_grid_row = 0;

	float buttonWidth = 60;
	float buttonHeight = 60;
	float offset = 20;

	for (int row = 0; row < rows; ++row) {
		GlyphButton glyphBtn(Rectangle{
			200 + button_grid_col * (buttonWidth + offset),
			50 + button_grid_row * (buttonHeight + offset),
			buttonWidth,
			buttonHeight
			});

		for (int col = 0; col < columns; ++col) {
			unsigned char code = *(font + (row * columns) + col);
			if (code != 0)
				glyphBtn.glyphCodes.push_back(code);
		}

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
		actionButtons.push_back(Button("General Char",	Rectangle{ 10, button_y, buttonWidth, buttonHeight }));
		button_y += offset;
		actionButtons.push_back(Button("Half Char",		Rectangle{ 10, button_y, buttonWidth, buttonHeight }));
		button_y += offset;
		actionButtons.push_back(Button("Matra",			Rectangle{ 10, button_y, buttonWidth, buttonHeight }));
		button_y += offset;
		actionButtons.push_back(Button("Special Char",	Rectangle{ 10, button_y, buttonWidth, buttonHeight }));
		button_y += offset;
		actionButtons.push_back(Button("Space",			Rectangle{ 10, button_y, buttonWidth, buttonHeight }));
		button_y += offset;
		actionButtons.push_back(Button("Del",			Rectangle{ 10, button_y, buttonWidth, buttonHeight }));
		button_y += offset;
		button_y += offset;

		messageHandler.clearGrid();
		messageHandler.setGridStartPosition({ 20, button_y });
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
