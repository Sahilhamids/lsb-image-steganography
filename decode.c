#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "decode.h"
#include "types.h"


Status do_decoding(EncodeInfo *encInfo)
{
    printf("Info: Decoding bmp image.");
    //Step 1: Move the pointer ahead of header
    fseek(encInfo->fptr_stego_image, 54, SEEK_SET);
    printf(".");

    //Step 2: Check for magic string
    char magic_str[10];
    unsigned char byte;
    for (int i = 0; i < 2; i++)
    {
        byte = decode_byte_from_lsb(encInfo);
        magic_str[i] = byte;
    }
    magic_str[2] = '\0';
    printf(".");
    if (strcmp(magic_str,"#*") != 0)
    {
        printf("ERROR: Secrete message not found in this image.\n");
        fclose(encInfo->fptr_stego_image);
        return e_failure;
    }
    printf(".");

    // Step 3: Decode the size of file extension
    unsigned int extn_size = 0;
    int no_of_bytes = sizeof(unsigned int);
    for (int i=0; i < no_of_bytes; i++)
    {
        byte = decode_byte_from_lsb(encInfo);
        extn_size |= ((unsigned int)byte << (i * 8)); // shift decoded byte by 1 byte each time 
    }
    printf(".");

    // Step 4: Extract file extension bytes
    char extn_str[32];
    for (int i = 0; i < extn_size; i++)
    {
        extn_str[i] = decode_byte_from_lsb(encInfo);
    }
    extn_str[extn_size] = '\0'; // Null terminate the string
    strcat(encInfo->secret_fname, extn_str);
    printf(".");

    // Step 5: Extract secret_file size
    unsigned long int secret_size = 0;
    no_of_bytes = sizeof(unsigned long int);
    for (int i = 0; i < no_of_bytes; i++)
    {
        byte = decode_byte_from_lsb(encInfo);
        secret_size |= ((unsigned long int)byte << (i * 8));
    }
    printf(".");

    // Step 6: Extract the secret message in buffer and save it to the file
    // Allocate a buffer for message based on secret_size
    char *buffer = malloc(sizeof(char) * secret_size);
    if (buffer == NULL)
    {
        printf("ERROR: Heap allocation failed for secret buffer in do_decoding\n");
        fclose(encInfo->fptr_stego_image);
        return e_failure;
    }
    printf(".");

    // Read the secret message bytes into the buffer
    for(unsigned long int i = 0; i < secret_size; i++)
    {
        buffer[i] = decode_byte_from_lsb(encInfo);
    }
    printf(".");

    // Step 7: Open output file and save decoded content
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "w");
    if (encInfo->fptr_secret == NULL)
    {
        printf("ERROR: Unable to create output secret file.\n");
        free(buffer);
        fclose(encInfo->fptr_stego_image);
        return e_failure;
    }
    if (fwrite(buffer, 1, secret_size, encInfo->fptr_secret) != secret_size)
    {
        printf("ERROR: Writing to output file failed!\n");
        fclose(encInfo->fptr_secret);
        fclose(encInfo->fptr_stego_image);
        free(buffer);
        return e_failure;
    }
    printf(".\n");

    // Clean up
    free(buffer);
    fclose(encInfo->fptr_secret);
    fclose(encInfo->fptr_stego_image);
    
    printf("Info: Secret file decoded successfully as '%s'!\n", encInfo->secret_fname);
    return e_success;
}

char decode_byte_from_lsb(EncodeInfo *encInfo)
{
    char image_buffer[8];
    char decoded_byte = 0;
    
    // Read 8 bytes from bmp file into the image_buffer
    if (fread(image_buffer, 1, 8, encInfo->fptr_stego_image) != 8)
    {
        return 0; // read error
    }

    // Loop through the 8 image bytes and extract their lsb
    for(int i = 0; i < 8; i++)
    {
        // Get the lsb bit of currect image byte
        char lsb = image_buffer[i] & 1;

        // Shift the bit to correct position and pack it into decoded_byte
        decoded_byte |= (lsb << i);
    }

    return decoded_byte;
}

Status read_validate_decode_args(int argc, char *argv[], EncodeInfo *encInfo)
{   
    // Check if the stego image argument is provided
    if (argc < 3)
    {
        printf("ERROR: Encoded image argument missing.\n");
        printf("Usage: ./a.out -d <stego_image.bmp> [output_file.txt]\n");
        return e_failure;
    }

    // Step 1: Validate User provided bmp file and open the stego image for reading
    encInfo->stego_image_fname = argv[2];
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "rb");
    if (encInfo->fptr_stego_image == NULL)
    {
        printf("ERROR: Stego image file '%s' not found or unable to open.\n", encInfo->stego_image_fname);
        return e_failure;
    }

    // Step 2: Handle the output secret file name safely
    if (argc >= 4)
    {
        // Copy user-provided name into struct array
        strcpy(encInfo->secret_fname, argv[3]);
    }
    else
    {
        // Default output file name if not provided
        strcpy(encInfo->secret_fname, "decoded"); // Omit extension here so strcat appends cleanly
    }
    return e_success;
}

