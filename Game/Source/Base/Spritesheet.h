#pragma once
#include "GamePCH.h"

class Spritesheet
{
public:
	
	Spritesheet(char* filename);
	~Spritesheet();
	
	vec2 GetUVScale(int index);
	vec2 GetUVTranslation(int index);

	vec2 GetScaledUVScale(int index);
	vec2 GetScaledUVTranslation(int index);
	
private:
	std::vector<vec2> UVScales;
	std::vector<vec2> UVTranslations;
	vec2 SpriteScale;
};

