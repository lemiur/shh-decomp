#include "RenderAPI.h"
#include "RndParser.h"
#include "../../../Standard/StdAssert.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma intrinsic(strlen)
#include <exception>
char TRndParser::m_pLastString[1024] = { 0 };
const char* TRndParser::m_pCurrentBuffer = 0;
unsigned int TRndParser::m_currentLine = 1;
unsigned int TRndParser::m_currentChar = 0;
static const char* s_tokenNames[TOKEN_NUMTYPES] =
{
	"Name",
	"Class",
	"SystemName",
	"Version",
	"Description",
	"ClassVersion",
	"SystemVersion",
	"NumGroups",
	"Group",
	"NumUVChannels",
	"UsingProceduralTextures",
	"ProcTexture",
	"PROCTEXTURE_GLOBAL",
	"PROCTEXTURE_MATERIAL",
	"PROCTEXTURE_MODEL",
	"PROCTEXTURE_MESH",
	"NumTextures",
	"Texture",
	"Tex2DMap",
	"Tex3DMap",
	"TexCubeMap",
	"TexNormalMap",
	"TexHeightMapConvert",
	"TexHeightMapPreserve",
	"WRAP",
	"CLAMP",
	"MIRROR",
	"BORDER",
	"SortingGroup",
	"UVelocity",
	"VVelocity",
	"ZTest",
	"ZWrite",
	"ZBias",
	"BackfaceCull",
	"AlphaTestMode",
	"AlphaTestThreshold",
	"ShadowmapCastEnable",
	"ShadowmapAlphaTestMode",
	"ShadowmapAlphaTestThreshold",
	"FinalBlend",
	"GREATER",
	"LESS",
	"REPLACE",
	"MULTIPLY",
	"ADD",
	"ADDALPHA",
	"SUBTRACT",
	"MULTIPLYADD",
	"ALPHA",
	"ParameterBlockByteLength",
	"NumParameters",
	"Parameter",
	"ENUM",
	"STRING",
	"BOOL",
	"MINMAXINTEGER",
	"INTEGER",
	"MINMAXFLOAT",
	"FLOAT",
	"COLOR",
	"TRUE",
	"FALSE",
	"",
	"",
	"",
	"VtxFormat",
	"VtxFormatBlockSize",
	"DX8",
	"DX9",
	"Xenon",
	"XBox",
	"PS2",
	"PS3",
	"NumAttributes",
	"Attribute",
	"POSITION",
	"NORMAL",
	"BINORMAL",
	"TANGENT",
	"TEXCOORD",
	"NONE",
	"FLOAT32_1",
	"FLOAT32_2",
	"FLOAT32_3",
	"FLOAT32_4",
	"FLOAT16_1",
	"FLOAT16_2",
	"FLOAT16_3",
	"FLOAT16_4",
	"SHORT_1",
	"SHORT_2",
	"SHORT_3",
	"SHORT_4",
	"BYTE_1",
	"BYTE_2",
	"BYTE_3",
	"BYTE_4",
	"D3DCOLOR",
	"FILE",
	"",
};
int TRndParser::m_lastInteger;
float TRndParser::m_lastFloat;





































// Returns whether the character is a letter from a to z or A to Z.
bool IsLetter(char c) // FUNCTION: SHH 0x11153d70
{
	return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}


// Returns whether the character is a digit from 0 to 9.
bool IsNumber(char c) // FUNCTION: SHH 0x11153db0
{
	return c >= '0' && c <= '9';
}


// Puts the parser at line 1, character 0, with no text and no stored values.
void TRndParser::Init() // FUNCTION: SHH 0x11153de0
{
	m_pCurrentBuffer = 0;
	m_currentLine = 1;
	m_currentChar = 0;
	m_lastInteger = 0;
	m_lastFloat = 0.0f;
	m_pLastString[0] = 0;



}


// Does nothing; the parser only has static data.
void TRndParser::Shutdown() // FUNCTION: SHH 0x11153e30
{
}


// Remembers the text to parse. It is not copied, and the reading position stays as it is.
void TRndParser::SetCurrentBuffer(const char* buffer) // FUNCTION: SHH 0x11153e40
{
	m_pCurrentBuffer = buffer;
}


// Returns the text that was last given to the parser, from its beginning.
const char* TRndParser::GetCurrentBuffer() // FUNCTION: SHH 0x11153e50
{
	return m_pCurrentBuffer;
}

// Returns the token of a keyword, ignoring upper and lower case. An unknown word asserts with its line number
// and gives TOKEN_NAME.
TRndParserTokenType TRndParser::FindTokenFromString(const char* string) // FUNCTION: SHH 0x11153e60
{
	for (unsigned int i = 0; i < TOKEN_NUMTYPES; ++i)
	{
		if (StrICmp(s_tokenNames[i], string) == 0)
			return static_cast<TRndParserTokenType>(i);
	}
	char message[256];
	sprintf(message, "Unrecognized token \"%s\" at line %ld", string, m_currentLine);

	ASSERTMSG(NULL, message);
	return TOKEN_NAME;








}

// Reads the next token and moves past it, skipping punctuation and line comments. The value of a number or
// string is kept in m_lastInteger, m_lastFloat or m_pLastString. Hexadecimal digits must be lower case.
TRndParserTokenType TRndParser::NextToken(const char* buffer) // FUNCTION: SHH 0x11153f60
{
	SetCurrentBuffer(buffer);
	while (!IsLetter(buffer[m_currentChar]) && !IsNumber(buffer[m_currentChar])
		&& buffer[m_currentChar] != '"' && buffer[m_currentChar] != '-'
		&& buffer[m_currentChar] != '+' && buffer[m_currentChar] != 0 && buffer[m_currentChar] != '/')
	{
		if (buffer[m_currentChar] == '\n')
			++m_currentLine;
		++m_currentChar;
	}

	if (!buffer[m_currentChar])
		return TOKEN_EOF;

	if (buffer[m_currentChar] == '/')
	{
		while (buffer[m_currentChar] != '\n' && buffer[m_currentChar] != 0 && buffer[m_currentChar] != '\r')
			++m_currentChar;
		return NextToken(buffer);
	}
	else if (IsLetter(buffer[m_currentChar]))
	{
		char keywordString[255];
		unsigned int keywordStringIndex = 0;
		while (IsLetter(buffer[m_currentChar]) || IsNumber(buffer[m_currentChar]) || buffer[m_currentChar] == '_')
		{
			keywordString[keywordStringIndex] = buffer[m_currentChar];
			++keywordStringIndex;
			++m_currentChar;
		}
		keywordString[keywordStringIndex] = 0;
		TRndParserTokenType tokenType = FindTokenFromString(keywordString);
		return tokenType;
	}
	else if (IsNumber(buffer[m_currentChar]) || buffer[m_currentChar] == '-' || buffer[m_currentChar] == '+')
	{
		char numericLiteralString[255];
		unsigned int numericLiteralStringIndex = 0;
		bool fp = false;
		bool hex = false;
		while (IsNumber(buffer[m_currentChar]) || buffer[m_currentChar] == 'f'
			|| buffer[m_currentChar] == '.' || IsLetter(buffer[m_currentChar])
			|| buffer[m_currentChar] == '-' || buffer[m_currentChar] == '+')
		{
			if (buffer[m_currentChar] == '.' || buffer[m_currentChar] == 'f')
				fp = true;
			if (buffer[m_currentChar] == 'x')
				hex = true;
			numericLiteralString[numericLiteralStringIndex] = buffer[m_currentChar];
			++numericLiteralStringIndex;
			++m_currentChar;
		}
		numericLiteralString[numericLiteralStringIndex] = 0;

		if (hex)
		{





			ASSERTMSG(numericLiteralString[0] == '0', TString("Unrecognized hex number"));
			ASSERTMSG(numericLiteralString[1] == 'x', TString("Unrecognized hex number"));

			unsigned int numNibbles = strlen(numericLiteralString) - 2;
			unsigned int currentBase16 = numNibbles - 1;
			unsigned int result = 0;
			for (unsigned short i = 0; i < numNibbles; ++i)
			{
				unsigned int digit;
				if (numericLiteralString[i + 2] >= '0' && numericLiteralString[i + 2] <= '9')
					digit = numericLiteralString[i + 2] - '0';
				else if (numericLiteralString[i + 2] >= 'a' && numericLiteralString[i + 2] <= 'f')
					digit = numericLiteralString[i + 2] - 'a' + 10;
				// The retail parser only assigns digit for decimal and lower-case hex characters.
				result += digit << (currentBase16 * 4);
				--currentBase16;
			}
			m_lastInteger = result;
			return TOKEN_INTEGER_CONSTANT;
		}
		else if (fp)
		{
			double value = atof(numericLiteralString);
			m_lastFloat = (float)value;
			return TOKEN_FLOAT_CONSTANT;
		}
		else
		{
			int value = atoi(numericLiteralString);
			m_lastInteger = value;
			return TOKEN_INTEGER_CONSTANT;
		}
	}
	else if (buffer[m_currentChar] == '"')
	{
		unsigned int constantStringIndex = 0;
		++m_currentChar;
		while (buffer[m_currentChar] != '"')
		{
			m_pLastString[constantStringIndex] = buffer[m_currentChar];
			++constantStringIndex;
			++m_currentChar;
		}
		++m_currentChar;
		m_pLastString[constantStringIndex] = 0;
		return TOKEN_STRING_CONSTANT;
	}
	else
	{










		ASSERTMSG(NULL, TString("Unrecognized character"));
	}

	return TOKEN_EOF;


































































































































}
