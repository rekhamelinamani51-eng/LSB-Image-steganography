#ifndef ENCODE_H
#define ENCODE_H

#include <stdio.h>
#include "types.h"

#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE 8
#define MAX_FILE_SUFFIX 5

typedef struct _EncodeInfo
{
    char MAGIC_STRING[20];

    /* Source Image */
    char *src_image_fname;
    FILE *fptr_src_image;
    int image_capacity;
    int bits_per_pixel;
    char image_data[MAX_IMAGE_BUF_SIZE];

    /* Secret File */
    char *secret_fname;
    FILE *fptr_secret;
    char extn_secret_file[MAX_FILE_SUFFIX];
    char secret_data[MAX_SECRET_BUF_SIZE];
    long size_secret_file;

    /* Stego Image */
    char *stego_image_fname;
    FILE *fptr_stego_image;

} EncodeInfo;


/* Operation */
OperationType check_operation_type(char *argv[]);


/* Validation */
Status read_and_validate_encode_args(char *argv[],
                                     EncodeInfo *encInfo);


/* Encoding */
Status do_encoding(EncodeInfo *encInfo);


/* File functions */
Status open_files(EncodeInfo *encInfo);
void close_files(EncodeInfo *encInfo);


/* Capacity */
Status check_capacity(EncodeInfo *encInfo);
int get_image_size_for_bmp(FILE *fptr_image);


/* BMP header */
Status copy_bmp_header(FILE *fptr_src_image,FILE *fptr_dest_image);


/* Magic string */
Status encode_size_of_ms(EncodeInfo *encInfo);

Status encode_magic_string(const char *magic_string,EncodeInfo *encInfo);


/* Secret extension */
Status encode_secret_file_extn(const char *file_extn,  EncodeInfo *encInfo);


/* Secret size */
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo);


/* Secret data */
Status encode_secret_file_data(EncodeInfo *encInfo);


/* Helper functions */
void encode_int_to_image(char *arr, int data);

void encode_char_to_image(char *arr, char data);

Status encode_data_to_image(const char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image);


/* Remaining image data */
Status copy_remaining_img_data(FILE *fptr_src,  FILE *fptr_dest);
/* Helper functions */

void encode_int_to_image(char *arr, int data);

void encode_char_to_image(char *arr, char data);

Status encode_data_to_image(const char *data,int size, FILE *fptr_src_image,FILE *fptr_stego_image);

#endif