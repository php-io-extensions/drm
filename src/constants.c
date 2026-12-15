#include "runtime.h"
#include "../stubs/constants_arginfo.h"

void phpdr_register_constants(int module_number)
{
	register_constants_symbols(module_number);
}
