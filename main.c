#include <stdio.h>
#include <string.h>
#include "types.h"
#include "encode.h"
#include "decode.h"

// Forward declarations of helper functions
OperationType operation_type_check(char *argv[]);
Status read_and_validate_args(int argc, char *argv[], EncodeInfo *encInfo);
Status read_validate_decode_args(int argc, char *argv[], EncodeInfo *encInfo);
Status do_encoding(EncodeInfo *encInfo);
Status do_decoding(EncodeInfo *encInfo);

int main(int argc, char *argv[])
{
    // 1. Check if the user passed enough arguments for the operation flag
    if (argc < 2)
    {
        printf("ERROR: Unsupported arguments.\n");
        printf("Usage for Encoding: ./a.out -e <source_image.bmp> <secret_file.txt> [stego_image.bmp]\n");
        printf("Usage for Decoding: ./a.out -d <stego_image.bmp> [output_file.txt]\n");
        return e_failure;
    }

    // 2. Identify whether the user wants to encode or decode
    OperationType op_type = operation_type_check(argv);
    EncodeInfo enc_info; // Declare structure instance

    switch (op_type)
    {
        case e_encode:
            printf("INFO: Selected Encoding.\n");

            // For encoding, at least 4 CLA arguments are required
            if (argc < 4)
            {
                printf("ERROR: Insufficient arguments for encoding.\n");
                printf("Usage: ./a.out -e <source_image.bmp> <secret_file.txt> [stego_image.bmp]\n");
                return e_failure;
            }
            
            // Validate arguments (passing pointer &enc_info)
            if (read_and_validate_args(argc, argv, &enc_info) == e_failure)
            {
                return e_failure;
            }

            // Execute encoding orchestrator
            if (do_encoding(&enc_info) == e_failure)
            {
                printf("ERROR: Encoding process failed.\n");
                return e_failure;
            }
            break;

        case e_decode:
            printf("INFO: Selected Decoding.\n");

            // For decoding, at least 3 arguments required
            if (argc < 3)
            {
                printf("ERROR: Insufficient arguments for decoding.\n");
                printf("Usage: ./a.out -d <stego_image.bmp> [output_file.txt]\n");
                return e_failure;
            } 

            // Validate decoding arguments
            if (read_validate_decode_args(argc, argv, &enc_info) == e_failure)
            {
                return e_failure;
            }

            // Execute decoding orchestrator
            if (do_decoding(&enc_info) == e_failure)
            {
                printf("ERROR: Decoding process failed.\n");
                return e_failure;
            }
            break;

        default:
            printf("ERROR: Unsupported option '%s'. Use -e for encoding or -d for decoding.\n", argv[1]);
            return e_failure;
    }

    return e_success;
}

OperationType operation_type_check(char *argv[])
{
    // strcmp returns 0 when strings match
    if (strcmp(argv[1], "-e") == 0)
    {
        return e_encode;
    }
    else if (strcmp(argv[1], "-d") == 0) 
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}