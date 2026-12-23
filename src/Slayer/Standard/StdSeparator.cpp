// flags: /O2 /Ob2
#include <exception>
bool IsSeparator(char c) // FUNCTION: SHH 0x10097bd0
{
	return c == '\\' || c == '/';
}
// Returns the character to put between folder names: a backslash.
char GetSeparator() // FUNCTION: SHH 0x10097bf0
{

	return '\\';



}
