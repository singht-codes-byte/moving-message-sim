#include "MovingMessageHandler.h"
#include "raylib.h"
#include <fstream>

MovingMessageHandler::MovingMessageHandler()
{
	gridStartPosition.x = 20;
	gridStartPosition.y = 80;
	clearGrid();
}

void MovingMessageHandler::clearGrid()
{
	decodedMessageBuffer.clear();
	resetMessageScroll();
}

void MovingMessageHandler::setGridStartPosition(Vector2 start)
{
	gridStartPosition = start;
}

void MovingMessageHandler::resetMessageScroll()
{
	ledGrid.fill(0);
	currentMessageIndex = -ledGrid.size(); // start from blank display
}

void MovingMessageHandler::renderGrid()
{
	int x = gridStartPosition.x;
	int y = gridStartPosition.y;
	const int x_offset = 20;
	const int y_offset = 20;
	const float radius = 9.f;
	for (size_t col = 0; col < ledGrid.size(); ++col)
	{
		unsigned char columnData = ledGrid[col];
		for (int row = 0; row < 8; ++row)
		{
			bool isOn = (columnData & (1 << row)) != 0;
			if (isOn)
			{
				DrawLED(x + x_offset * col, y + y_offset * row, radius);
			}
		}
	}
}

void MovingMessageHandler::DrawLED(int x, int y, float radius)
{
	Color ledColor(RED);
	for (int i = 4; i >= 1; --i)
	{
		float glowRadius = radius + i * 2.0f;
		unsigned char alpha = (unsigned char)(48.0f / i);

		Color glowColor = ledColor;
		glowColor.a = alpha;

		DrawCircle(x, y, glowRadius, glowColor);
	}
	DrawCircle(x, y, radius, ledColor);
}

void MovingMessageHandler::setMessageBuffer(const std::vector<unsigned char>& message)
{
	clearGrid();

	decodedMessageBuffer = message;
}

void MovingMessageHandler::addGlyphToMessage(const std::vector<unsigned char>& glyph)
{
	decodedMessageBuffer.insert(decodedMessageBuffer.end(), glyph.begin(), glyph.end());
	glyphWidthTracker.push_back(glyph.size());
}

void MovingMessageHandler::mergeGlyphToMessage(const std::vector<unsigned char>& glyph)
{
	for (int i = glyph.size(); i > 0; --i) {
		decodedMessageBuffer[decodedMessageBuffer.size() - i] |= glyph[glyph.size() - i];
	}
	shiftMessage(0); // to refresh
}

void MovingMessageHandler::addSpace(size_t spaceWidth)
{
	for (size_t col = 0; col < spaceWidth; ++col) {
		decodedMessageBuffer.push_back(0x00);
	}
	glyphWidthTracker.push_back(spaceWidth);
}

bool MovingMessageHandler::removeGlyphFromMessage()
{
	if (glyphWidthTracker.size() > 0) {
		size_t lastGlyphWidth = glyphWidthTracker.back();
		glyphWidthTracker.pop_back();
		//decodedMessageBuffer.erase(decodedMessageBuffer.end() - lastGlyphWidth, decodedMessageBuffer.end());
		decodedMessageBuffer.resize(decodedMessageBuffer.size() - lastGlyphWidth);

		shiftMessage(-lastGlyphWidth);
		return true;
	}
	return false;
}

std::vector<unsigned char> MovingMessageHandler::getMessageBuffer() const
{
	return decodedMessageBuffer;
}

size_t MovingMessageHandler::getMessageBufferSize() const
{
	return decodedMessageBuffer.size();
}

bool MovingMessageHandler::loadMessageFromFile(const std::string& filename)
{
	std::ifstream file(filename, std::ios::binary);
	if (file.is_open())
	{
		clearGrid();
		unsigned char byte;
		while (file.read((char*)(&byte), sizeof(byte)))
		{
			decodedMessageBuffer.push_back(byte);
		}
		file.close();

		return true;
	}
	return false;
}

bool MovingMessageHandler::saveMessageToFile(const std::string& filename) const
{
	std::ofstream file(filename, std::ios::out | std::ios::trunc | std::ios::binary);
	if (file.is_open())
	{
		for (const auto& byte : decodedMessageBuffer)
		{
			file.write((const char*)(&byte), sizeof(byte));
		}
		file.close();
		return true;
	}
	return false;
}

void MovingMessageHandler::scrollMessage()
{
	if (decodedMessageBuffer.empty())
		return;

	double now = GetTime();
	if (now - lastScrollTime < SCROLL_SPEED)
		return;

	lastScrollTime = now;

	// shift once
	shiftMessage(1);
}

void MovingMessageHandler::shiftMessage(int count)
{
	currentMessageIndex += count;
	// once complete message go out of screen, then start from beginning
	if (currentMessageIndex > (int)decodedMessageBuffer.size())
		currentMessageIndex = -ledGrid.size();

	// we are no more shifting the message
	// rather mapping the decodedMessageBuffer to ledGrid at required indices
	// this approach is efficient and works in both directions
	for (size_t col = 0; col < ledGrid.size(); ++col) {
		int effectiveIndex = col + currentMessageIndex;
		if (effectiveIndex >= 0 && effectiveIndex < decodedMessageBuffer.size()) {
			ledGrid[col] = decodedMessageBuffer[effectiveIndex];
		}
		else {
			ledGrid[col] = 0x00;
		}
	}
}
