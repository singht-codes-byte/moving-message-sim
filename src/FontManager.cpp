#include "FontManager.h"
#include "hfont.h"
#include <cassert>

void FontManager::LoadFont(const std::string& fontFileName)
{
	if (fontFileName == "hfont.h") {
		fontMap["hfont.h"] = std::make_unique<StaticFont>();
	}
	else {
		fontMap[fontFileName] = std::make_unique<DynamicFont>();
	}
	GetFont(fontFileName)->LoadFont(fontFileName);
}

IFont* FontManager::GetFont(const std::string & fontName)
{
	if (fontMap.find(fontName) == fontMap.end())
		return nullptr;
	return fontMap[fontName].get();
}

IFont* FontManager::GetActiveFont()
{
	return GetFont(activeFont);
}

void FontManager::setActiveFont(const std::string& name)
{
	activeFont = name;
}

bool StaticFont::LoadFont(const std::string& fontfileName)
{
	ADD_FONT_DATA("General Char", full_char);
	ADD_FONT_DATA("Half Char", half_char);
	ADD_FONT_DATA("Matra", matra);
	ADD_FONT_DATA("Special Char", special_char);
	return true;
}

std::vector<std::string> StaticFont::getTypeList()
{
	std::vector<std::string> list;
	for (const auto& [key, value] : fontData)
		list.push_back(key);
	return list;
}

size_t StaticFont::getGlyphCount(const std::string& type)
{
	if (fontData.find(type) == fontData.end())
		return 0;
	return std::get<1>(fontData[type]);
}

std::vector<unsigned char> StaticFont::getGlyphCode(const std::string& type, int index)
{
	assert(getGlyphCount(type) > 0);
	unsigned char* glyphSet = std::get<0>(fontData[type]);
	int columns = std::get<2>(fontData[type]);

	std::vector<unsigned char> res;
	for (int col = 0; col < columns; ++col) {
		unsigned char code = *(glyphSet + (index * columns) + col);
		if (code != 0)	// TODO remove only trailing zeros
			res.push_back(code);
	}
	return res;
}

bool DynamicFont::LoadFont(const std::string& fontfileName)
{
	return false;
}

std::vector<std::string> DynamicFont::getTypeList()
{
	return std::vector<std::string>();
}

size_t DynamicFont::getGlyphCount(const std::string& type)
{
	return size_t();
}

std::vector<unsigned char> DynamicFont::getGlyphCode(const std::string& type, int index)
{
	return std::vector<unsigned char>();
}
