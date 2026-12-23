#pragma once

#ifndef __ASSEMBLER__
#include <soc/soc.h>

// TFT_eSPI 2.5.43 passes SPI2_HOST (1) to the C3 register macros.
// The Arduino 2.x SDK only recognizes the peripheral number (2).
#undef REG_SPI_BASE
#define REG_SPI_BASE(i) (((i) == 1 || (i) == 2) ? DR_REG_SPI2_BASE : 0)
#endif
