#ifndef TYPE_H
#define TYPE_H

// enum datatype for operation type
typedef enum { e_encode, e_decode, e_unsupported } OperationType;

// status of success or failure
typedef enum { e_success, e_failure } Status;

// structure for stroing files metadata and file pointers
typedef struct _EncodeInfo {
  // Source Image Info
  char *src_image_fname;
  FILE *fptr_src_image;
  unsigned long int src_image_size;
  char image_data[3];

  // Secret file info
  char secret_fname[256];
  FILE *fptr_secret;
  char extn_secret_file[32];
  char secret_data[100];
  unsigned long int size_secret_file;

  // stego img info
  char *stego_image_fname;
  FILE *fptr_stego_image;

} EncodeInfo;

#endif