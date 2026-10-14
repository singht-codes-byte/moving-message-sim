#pragma once
#include <array>
#include <string>
#include <vector>
#include "raylib.h"

#define NUM_COLUMNS 50
#define SCROLL_SPEED 0.1 // Adjust the scroll speed as needed

class MovingMessageHandler {
public:
	MovingMessageHandler();

	void clearGrid();
	void setGridStartPosition(Vector2 start);
	void resetMessageScroll();
	void renderGrid();
	void scrollMessage();
	void shiftMessage(size_t count, bool rollover);

	void setMessageBuffer(const std::vector<unsigned char>& message);
	void addGlyphToMessage(const std::vector<unsigned char>& glyph);
	bool removeGlyphFromMessage();
	std::vector<unsigned char> getMessageBuffer() const;

	bool loadMessageFromFile(const std::string& filename);
	bool saveMessageToFile(const std::string& filename) const;
private:
	std::array<unsigned char, NUM_COLUMNS> ledGrid;
	std::vector<unsigned char> decodedMessageBuffer;
	size_t currentMessageIndex = 0;
	double lastScrollTime = 0.0;
	Vector2 gridStartPosition;
};
