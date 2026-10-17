#pragma once
#include <string>
#include <map>
#include <memory>
#include <vector>
#include <tuple>

class IFont
{
public:
	virtual bool LoadFont(const std::string& fontfileName) = 0;
	virtual std::vector<std::string> getTypeList() = 0;
	virtual size_t getGlyphCount(const std::string& type) = 0;
	virtual std::vector<unsigned char> getGlyphCode(const std::string& type, int index) = 0;
};

class StaticFont : public IFont
{
#define ADD_FONT_DATA(name, arr)         fontData[name] =           \
                     std::make_tuple<unsigned char*, int, int>(     \
	                 &arr[0][0],                                    \
                     sizeof(arr) / sizeof(arr[0]),                  \
                     sizeof(arr[0]) / sizeof(unsigned char));

public:
	bool LoadFont(const std::string& fontfileName) override;
	std::vector<std::string> getTypeList() override;
	size_t getGlyphCount(const std::string& type) override;
	std::vector<unsigned char> getGlyphCode(const std::string& type, int index) override;
private:
	std::map < std::string, std::tuple<unsigned char*, int, int>> fontData;
};

class DynamicFont : public IFont
{
	bool LoadFont(const std::string& fontfileName) override;
	std::vector<std::string> getTypeList() override;
	size_t getGlyphCount(const std::string& type) override;
	std::vector<unsigned char> getGlyphCode(const std::string& type, int index) override;
};

class FontManager
{
public:
	void LoadFont(const std::string& fontfileName);
	IFont* GetFont(const std::string& fontName);
	IFont* GetActiveFont();
	void setActiveFont(const std::string& name);
private:
	std::map<std::string, std::unique_ptr<IFont>> fontMap;
	std::string activeFont;
};
