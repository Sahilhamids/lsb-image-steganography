#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h"

// Function prototypes for decoding
Status read_validate_decode_args(int argc, char *argv[], EncodeInfo *encInfo);
Status do_decoding(EncodeInfo *encInfo);
char decode_byte_from_lsb(EncodeInfo *encInfo);

#endif