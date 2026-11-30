#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h"

#define MAX_SECRET_BUF_SIZE 1
#define MAX_FILE_SUFFIX 5

typedef struct _DecodeInfo
{
    /* Stego Image */
    char *stego_image_fname;
    FILE *fptr_stego_image;

    /* Magic String */
    char MAGIC_STRING[20];
    int magic_string_size;

    /* Secret File Extension */
    char extn_secret_file[MAX_FILE_SUFFIX];

    /* Secret File Size */
    long size_secret_file;

    /* Output File */
    char *output_fname;
    FILE *fptr_output;

} DecodeInfo;


/* Validation */
Status read_and_validate_decode_args(char *argv[],DecodeInfo *decInfo);


/* Decoding */
Status do_decoding(DecodeInfo *decInfo);


/* File functions */
Status open_decode_files(DecodeInfo *decInfo);
void close_decode_files(DecodeInfo *decInfo);


/* BMP header */
Status skip_bmp_header(FILE *fptr_stego_image);


/* Decode integer */
Status decode_int_from_image(FILE *fptr_stego_image,int *data);


/* Decode character */
Status decode_char_from_image(FILE *fptr_stego_image, char *data);


/* Magic string */
Status decode_magic_string(DecodeInfo *decInfo);


/* Secret file extension */
Status decode_secret_file_extn(DecodeInfo *decInfo);


/* Secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo);


/* Secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo);

#endif