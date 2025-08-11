/*
 * ff_stub.c
 *
 *  Created on: Jul 15, 2025
 *      Author: milad
 */

#include "ff.h"
#include "ffconf.h"

// Convert lowercase ASCII letter to uppercase
WCHAR ff_wtoupper(WCHAR chr)
{
    if (chr >= 'a' && chr <= 'z') {
        return chr - 0x20; // Make uppercase
    }
    return chr;
}

// Character code conversion
WCHAR ff_convert(WCHAR chr, UINT dir)
{
    return chr;
}



