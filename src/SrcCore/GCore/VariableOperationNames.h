#ifndef VARIABLEOPERATIONNAMES_H
#define VARIABLEOPERATIONNAMES_H

// Retail holds both tables once in every object that includes them. The header's own name is not recorded.
#include <exception>
static const char* s_variableUpdateActionNames[] =
{
	"Set", "Increment", "Decrement", "Multiply", "Divide", 0
};

static const char* s_variableTestOpNames[] =
{
	"Greater Than", "Less Than", "Equal To", "Not Equal To", 0
};

#endif
