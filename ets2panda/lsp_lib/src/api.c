#include "../include/api.h"
#include "cpp_api.h"

#include <stddef.h>

DefinitionInfo *getDefinitionAtPosition(char *fileName, int position)
{
    return getDefinitionAtPositionImpl(fileName, position);
}

LSPAPI lsp_impl = {
    getDefinitionAtPosition,
};

LSPAPI const *lspApi_GetImpl(int version)
{
    return &lsp_impl;
}