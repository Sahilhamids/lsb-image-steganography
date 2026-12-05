#include "encode.h"
#include "types.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Status do_encoding(EncodeInfo *encInfo) {
  // Validate image size is sufficient for secret message or not
  if (can_encode(encInfo) == e_failure) {
    return e_failure;
  }
  // Step 1: Copy the header for source image to output file (stego file)
  copy_bmp_header(encInfo);

  // Step 2: load all bytes from src image after header
  long int buffer_size = encInfo->src_image_size - 54;
  char *buffer = malloc(buffer_size);
  if (buffer == NULL) {
    printf("ERROR: Memory allocation failed for buffer in fun do_encoding\n");
    return e_failure;
  }
  int idx = 0; // index for buffer traversal

  if (fread(buffer, buffer_size, 1, encInfo->fptr_src_image) != 1) {
    printf(
        "ERROR: In fun: do_encoding buffer loading from src_image failed!\n");
    free(buffer);
    return e_failure;
  }

  // Step 3: Encode the magic string "#*"
  char magic_str[] = "#*";
  for (int i = 0; magic_str[i] != '\0'; i++) {
    encode_byte_to_lsb(magic_str[i], (buffer + idx));
    idx += 8; // 1 byte of message needs 8 bytes of pixcel
  }
  printf("✔ Encoding magic string ........ done\n");
  // Step 4: Encode extension size
  unsigned int ext_size = strlen(encInfo->extn_secret_file);
  char *byte_ptr = (char *)&ext_size;
  for (int i = 0; i < sizeof(unsigned int); i++) {
    encode_byte_to_lsb(byte_ptr[i], buffer + idx);
    idx += 8;
  }

  // Step 5: Encode extension
  for (int i = 0; encInfo->extn_secret_file[i] != '\0'; i++) {
    encode_byte_to_lsb(encInfo->extn_secret_file[i], (buffer + idx));
    idx += 8; // 1 byte of message needs 8 bytes of pixcel
  }

  // Step 6: Encode size of the secret message
  unsigned long int secret_size = encInfo->size_secret_file;
  unsigned long int N = sizeof(unsigned long int);
  byte_ptr = (char *)&secret_size;

  for (int i = 0; i < N; i++) {
    encode_byte_to_lsb(byte_ptr[i], buffer + idx);
    idx += 8;
  }

  printf("✔ Encoding file size ........... done\n");
  // Step 7: Encode secret message/file
  char *secret_buffer = (char *)malloc(
      sizeof(char) *
      encInfo->size_secret_file); // buffer to store secret message
  if (secret_buffer == NULL) {
    printf(
        "ERROR: In function do_encoding() secret_buffer allocation failed!\n");
    free(buffer);
    return e_failure;
  }

  rewind(encInfo->fptr_secret); // Ensure pointer is at start
  if (fread(secret_buffer, encInfo->size_secret_file, 1,
            encInfo->fptr_secret) != 1) {
    printf("ERROR: Failed to read secret file contents!\n");
    free(buffer);
    free(secret_buffer);
    return e_failure;
  }

  // do encoding
  for (int i = 0; i < encInfo->size_secret_file; i++) {
    encode_byte_to_lsb(secret_buffer[i], buffer + idx);
    idx += 8;
  }

  printf("✔ Encoding secret data ......... done\n");
  // Step 8: Copy buffer to the output file
  if (fwrite(buffer, buffer_size, 1, encInfo->fptr_stego_image) != 1) {
    printf("Error: In function do_encoding() writing to output file failed!\n");
    free(buffer);
    free(secret_buffer);
    return e_failure;
  }
  // Step 9: Close all files, free heap mem and return success
  close_files(encInfo);

  free(buffer);
  free(secret_buffer);
  printf("🎉 Encoding successful → %s\n", encInfo->stego_image_fname);
  return e_success;
}

Status encode_byte_to_lsb(char data_byte, char *image_buffer) {
  // Loop through all 8 bits of the data byte
  for (int i = 0; i < 8; i++) {
    // 1. Get the i-th bit of the data byte
    char bit = (data_byte >> i) & 1;

    // 2. Clear LSB and inject the bit into the image buffer byte
    image_buffer[i] = (image_buffer[i] & 0xFE) | bit;
  }
  return e_success;
}

Status copy_bmp_header(EncodeInfo *encInfo) {
  char header[54];

  // Read 54 bytes from the source image
  if (fread(header, 54, 1, encInfo->fptr_src_image) != 1) {
    printf("ERROR: Failed to read BMP header from source image.\n");
    return e_failure;
  }

  // Write those 54 bytes directly into the stego image
  if (fwrite(header, 54, 1, encInfo->fptr_stego_image) != 1) {
    printf("ERROR: Failed to write BMP header to stego image.\n");
    return e_failure;
  }

  // Now the bothe the src image and stego image file pointers are sitting at 54
  // byte position

  return e_success;
}

Status read_and_validate_args(int argc, char *argv[], EncodeInfo *encInfo) {
  // 1. Store and Validate and open Source Image (.bmp)
  encInfo->src_image_fname = argv[2]; // Save filename string
  encInfo->fptr_src_image = fopen(argv[2], "rb");
  if (encInfo->fptr_src_image == NULL) {
    printf("ERROR: Source image file '%s' not found or unable to open.\n",
           argv[2]);
    return e_failure;
  }

  // 2. Store and Validate and open Secret File (must exist for encoding)
  strcpy(encInfo->secret_fname, argv[3]);
  encInfo->fptr_secret = fopen(argv[3], "rb");
  if (encInfo->fptr_secret == NULL) {
    printf("ERROR: Secret text file '%s' not found.\n", argv[3]);
    return e_failure;
  }
  // 3. Extract and Store extension
  char *ext = strrchr(argv[3], '.');
  if (ext == NULL) {
    printf("ERROR: Secret file has no extension.\n");
    return e_failure;
  }
  // Copy the extension into our structure array
  strcpy(encInfo->extn_secret_file, ext);

  // 4. Handle Stego Image (Output)
  if (argc >= 5) {
    // User provided a custom stego image name
    encInfo->stego_image_fname = argv[4];
  } else {
    // Default stego image name if not provided
    encInfo->stego_image_fname = "stego.bmp";
  }

  // Open stego image in write binary mode
  encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");
  if (encInfo->fptr_stego_image == NULL) {
    printf("ERROR: Unable to create stego image file '%s'.\n",
           encInfo->stego_image_fname);
    return e_failure;
  }

  return e_success;
}

unsigned long int calculate_file_size(FILE *fp) {
  fseek(fp, 0, SEEK_END);    // Moves the file pointer to the EOF
  long int size = ftell(fp); // Returns byte position of EOF
  rewind(fp);                // Resets pointer back to start
  return size;
}

Status can_encode(EncodeInfo *encInfo) {
  // 1. Get the secret text file size
  encInfo->size_secret_file = calculate_file_size(encInfo->fptr_secret);

  // 2. Calculate required payload size in bytes:
  // Magic string (2) + Extension size int (4) + Extension string length + File
  // size long  (8) + Secret file data
  long long payload_bytes =
      2 + sizeof(unsigned int) + strlen(encInfo->extn_secret_file) +
      sizeof(unsigned long int) + encInfo->size_secret_file;

  // 3. Convert payload bytes to required image pixels/bytes (1 byte of payload
  // needs 8 bytes of image data)
  long long required_capacity = payload_bytes * 8;

  // 4. Get the source BMP file size
  encInfo->src_image_size = calculate_file_size(encInfo->fptr_src_image);

  // 5. Available capacity = Total source image size minus the 54-byte BMP
  // header
  long long available_capacity = encInfo->src_image_size - 54;

  // Read BMP width/height (offsets 18 and 22 in the header)
  int width = 0, height = 0;
  fseek(encInfo->fptr_src_image, 18, SEEK_SET);
  if (fread(&width, sizeof(int), 1, encInfo->fptr_src_image) != 1 ||
      fread(&height, sizeof(int), 1, encInfo->fptr_src_image) != 1) {
    printf("ERROR: Unable to read BMP dimensions.\n");
    return e_failure;
  }
  rewind(encInfo->fptr_src_image);
  printf("✔ Image size: %d x %d\n", width, height < 0 ? -height : height);
  printf("✔ Message size: %lu bytes\n", encInfo->size_secret_file);

  // 6. Validate capacity
  if (available_capacity < required_capacity) {
    printf("ERROR: Image size is too small to hold the secret data.\n");
    return e_failure;
  }
  printf("✔ Capacity check passed\n");

  return e_success;
}

void close_files(EncodeInfo *encInfo) {
  fclose(encInfo->fptr_stego_image);
  fclose(encInfo->fptr_src_image);
  fclose(encInfo->fptr_secret);
}
