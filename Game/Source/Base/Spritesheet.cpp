#include "GamePCH.h"
#include "Spritesheet.h"

Spritesheet::Spritesheet(char* filename)
{
	long fileLen;
	char* fileContents = fw::LoadCompleteFile(filename, &fileLen);
	cJSON* jRoot = cJSON_Parse(fileContents);

	SpriteScale.x = cJSON_GetObjectItem(jRoot, "width")->valuedouble;
	SpriteScale.y = cJSON_GetObjectItem(jRoot, "height")->valuedouble;

	cJSON* jFiles = cJSON_GetObjectItem(jRoot, "Files");

	int numberOfSprites = cJSON_GetArraySize(jFiles);

	for (int s = 0; s < numberOfSprites; s++)
	{
		cJSON* jData = cJSON_GetArrayItem(jFiles, s);
		UVScales.push_back(vec2(0, 0));
		UVTranslations.push_back(vec2(0, 0));
		UVTranslations[s].x= cJSON_GetObjectItem(jData, "posx")->valuedouble;
		UVTranslations[s].y= cJSON_GetObjectItem(jData, "posy")->valuedouble;
		UVScales[s].x = cJSON_GetObjectItem(jData, "origw")->valuedouble;
		UVScales[s].y = cJSON_GetObjectItem(jData, "origh")->valuedouble;
	}

	delete[] fileContents;

}

Spritesheet::~Spritesheet()
{
}

vec2 Spritesheet::GetUVScale(int index)
{
	//If I assert then the program stops, but it is a way to error check
	assert(index < UVScales.size() && index >= 0 && UVScales.size() != 0);

	return UVScales.at(index);
}

vec2 Spritesheet::GetUVTranslation(int index)
{
	//If I assert then the program stops, but it is a way to error check
	assert(index < UVTranslations.size() && index >= 0 && UVScales.size() != 0);

	return UVTranslations.at(index);
}

vec2 Spritesheet::GetScaledUVScale(int index)
{
	return GetUVScale(index) / SpriteScale; //It divides the x by x and y by y
}

vec2 Spritesheet::GetScaledUVTranslation(int index)
{
	return GetUVTranslation(index) / SpriteScale; //It divides the x by x and y by y
}
