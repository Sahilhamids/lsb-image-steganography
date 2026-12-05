#ifndef ENCODE_H
#define ENCODE_H

#include <stdio.h>
#include "types.h"

/* Prototype for validation */
Status read_and_validate_args(int argc, char *argv[], EncodeInfo *encInfo);

// Prototype for decoding
Status do_encoding(EncodeInfo*);
Status encode_byte_to_lsb(char data_byte, char *image_buffer); //helper function 
Status copy_bmp_header(EncodeInfo *encInfo);

// Prototypes for checking file size compatibility
Status can_encode(EncodeInfo *encInfo);
unsigned long int calculate_file_size(FILE *fp);
void close_files(EncodeInfo *encInfo);

#endif