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
	currentMessageIndex = 0; {}
	ledGrid.fill(0);
}

void MovingMessageHandler::setGridStartPosition(Vector2 start)
{
	gridStartPosition = start;
}

void MovingMessageHandler::resetMessageScroll()
{
	currentMessageIndex = 0;
}

void MovingMessageHandler::renderGrid()
{
	int x = gridStartPosition.x;
	int y = gridStartPosition.y;
	const int x_offset = 20;
	const int y_offset = 20;
	const int radius = 9;
	for (size_t col = 0; col < ledGrid.size(); ++col)
	{
		unsigned char columnData = ledGrid[col];
		for (int row = 0; row < 8; ++row)
		{
			bool isOn = (columnData & (1 << row)) != 0;
			Color color = isOn ? RED : WHITE;
			DrawCircle(x + x_offset * col, y + y_offset * row, radius, color);
		}
	}
}

void MovingMessageHandler::setMessageBuffer(const std::vector<unsigned char>& message)
{
	clearGrid();

	decodedMessageBuffer = message;
}

void MovingMessageHandler::addGlyphToMessage(const std::vector<unsigned char>& glyph)
{
	decodedMessageBuffer.insert(decodedMessageBuffer.end(), glyph.begin(), glyph.end());
}

bool MovingMessageHandler::removeGlyphFromMessage()
{
	return false;
}

std::vector<unsigned char> MovingMessageHandler::getMessageBuffer() const
{
	return decodedMessageBuffer;
}

bool MovingMessageHandler::loadMessageFromFile(const std::string& filename)
{
	std::ifstream file(filename, std::ios::binary);
	if (file.is_open())
	{
		clearGrid();

		while (!file.eof())
		{
			unsigned char byte;
			file.read((char*)(&byte), sizeof(byte));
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
	shiftMessage(1, true);
}

void MovingMessageHandler::shiftMessage(size_t count, bool rollover)
{
	if (currentMessageIndex >= decodedMessageBuffer.size())
		return;

	for (size_t col = 0; col < ledGrid.size() - count; ++col)
	{
		ledGrid[col] = ledGrid[col + count];
	}

	for (size_t col = ledGrid.size() - count; col < ledGrid.size(); ++col)
	{
		ledGrid[col] = decodedMessageBuffer[currentMessageIndex];

		if (rollover)
		{
			currentMessageIndex = (currentMessageIndex + 1) % decodedMessageBuffer.size();
		}
		else
		{
			currentMessageIndex = currentMessageIndex + 1;
		}
	}
}
