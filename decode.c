#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "decode.h"
#include "types.h"


//Read and validate decoding arguments                     

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if (strstr(argv[2], ".bmp") != NULL)
    {
        decInfo->stego_image_fname =
            malloc(strlen(argv[2]) + 1);

        if (decInfo->stego_image_fname == NULL)
        {
            return e_failure;
        }

        strcpy(decInfo->stego_image_fname, argv[2]);
    }
    else
    {
        printf("Error: Please provide a .bmp file\n");
        return e_failure;
    }


    if (argv[3] == NULL)
    {
        decInfo->output_fname = malloc(strlen("output.txt") + 1);

        if (decInfo->output_fname == NULL)
        {
            return e_failure;
        }

        strcpy(decInfo->output_fname, "output.txt");
        printf("Output file is output.txt\n");
    }
    else
    {
        decInfo->output_fname = malloc(strlen(argv[3]) + 1);
        if (decInfo->output_fname == NULL)
        {
            return e_failure;
        }
        strcpy(decInfo->output_fname, argv[3]);

        printf("Output file is %s\n", decInfo->output_fname);
    }

    return e_success;
}

// Open files                                                

Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");

    if (decInfo->fptr_stego_image == NULL)
    {
        printf("Error: Cannot open %s\n", decInfo->stego_image_fname);
        return e_failure;
    }

    printf("Opened stego image successfully\n");
    decInfo->fptr_output = fopen(decInfo->output_fname, "wb");

    if (decInfo->fptr_output == NULL)
    {
        printf("Error: Cannot create %s\n", decInfo->output_fname);
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }

    printf("Output file opened successfully\n");
    return e_success;
}
//Close files                                               

void close_decode_files(DecodeInfo *decInfo)
{
    if (decInfo->fptr_stego_image != NULL)
    {
        fclose(decInfo->fptr_stego_image);
    }

    if (decInfo->fptr_output != NULL)
    {
        fclose(decInfo->fptr_output);
    }

    if (decInfo->stego_image_fname != NULL)
    {
        free(decInfo->stego_image_fname);
    }

    if (decInfo->output_fname != NULL)
    {
        free(decInfo->output_fname);
    }
}
// Skip BMP header                                          

Status skip_bmp_header(FILE *fptr_stego_image)
{
    if (fseek(fptr_stego_image, 54, SEEK_SET) != 0)
    {
        return e_failure;
    }

    printf("Skipped BMP header successfully\n");
    return e_success;
}
// Decode integer                                            
Status decode_int_from_image(FILE *fptr_stego_image, int *data)
{
    char arr[32];
    int i;
    int value = 0;
    if (fread(arr, 1, 32, fptr_stego_image) != 32)
    {
        return e_failure;
    }
    for (i = 0; i < 32; i++)
    {
        int bit;

        bit = arr[i] & 1;

        value = value | (bit << i);
    }
    *data = value;

    return e_success;
}
// Decode character                                         

Status decode_char_from_image(FILE *fptr_stego_image, char *data)
{
    char arr[8];
    int i;
    char value = 0;
    if (fread(arr, 1, 8, fptr_stego_image) != 8)
    {
        return e_failure;
    }
    for (i = 0; i < 8; i++)
    {
        int bit;

        bit = arr[i] & 1;

        value = value | (bit << i);
    }
    *data = value;

    return e_success;
}
// Decode magic string
Status decode_magic_string(DecodeInfo *decInfo)
{
    int size;
    int i;
    char user_magic[20];

    if (decode_int_from_image(decInfo->fptr_stego_image, &size) == e_failure)
    {
        return e_failure;
    }

    decInfo->magic_string_size = size;

    if (size <= 0 || size >= 20)
    {
        return e_failure;
    }

    for (i = 0; i < size; i++)
    {
        if (decode_char_from_image(decInfo->fptr_stego_image, &decInfo->MAGIC_STRING[i]) == e_failure)
        {
            return e_failure;
        }
    }

    decInfo->MAGIC_STRING[size] = '\0';

    printf("Enter the magic string: ");
    scanf("%19s", user_magic);

    return e_success;
}
// Decode secret file size                                 

Status decode_secret_file_size(DecodeInfo *decInfo)
{
    int size;
    if (decode_int_from_image(decInfo->fptr_stego_image,&size) == e_failure)
    {
        printf("Error: Cannot decode secret file size\n");
        return e_failure;
    }
    decInfo->size_secret_file = size;
    printf("Decoded secret file size = %ld\n", decInfo->size_secret_file);
    if (size < 0)
    {
        printf("Error: Invalid secret file size\n");
        return e_failure;
    }


    return e_success;
}
//Decode secret file data                                 

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    long i;
    char ch;
    for (i = 0; i < decInfo->size_secret_file; i++)
    {
        if (decode_char_from_image(decInfo->fptr_stego_image,&ch) == e_failure)
        {
            printf("Error: Cannot decode secret file data\n");
            return e_failure;
        }
        fwrite(&ch, 1, 1, decInfo->fptr_output);
    }
    return e_success;
}
// Decode secret file extension
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    int i;

    for (i = 0; i < 4; i++)
    {
        if (decode_char_from_image(decInfo->fptr_stego_image, decInfo->extn_secret_file[i]) == e_failure)
        {
            return e_failure;
        }
    }

    decInfo->extn_secret_file[4] = '\0';

    printf("Decoded extension = %s\n", decInfo->extn_secret_file);

    return e_success;
}
//Main decoding function                                 
Status do_decoding(DecodeInfo *decInfo)
{
    if (open_decode_files(decInfo) == e_failure)
    {
        return e_failure;
    }
    if (skip_bmp_header(decInfo->fptr_stego_image) == e_failure)
    {
        printf("Error: Cannot skip BMP header\n");
        close_decode_files(decInfo);
        return e_failure;
    }
    if (decode_magic_string(decInfo) == e_failure)
    {
        printf("\nDecoding failed\n");
        close_decode_files(decInfo);
        return e_failure;
    }

    if (decode_secret_file_extn(decInfo) == e_failure)
    {
        printf("\nDecoding failed\n");
        close_decode_files(decInfo);
        return e_failure;
    }

    if (decode_secret_file_size(decInfo) == e_failure)
    {
        printf("\nDecoding failed\n");
        close_decode_files(decInfo);
        return e_failure;
    }
// Decode secret data

    if (decode_secret_file_data(decInfo) == e_failure)
    {
        printf("\nDecoding failed\n");
        close_decode_files(decInfo);
        return e_failure;
    }
   printf("\nDecoding completed successfully\n");
    close_decode_files(decInfo);
    return e_success;
}