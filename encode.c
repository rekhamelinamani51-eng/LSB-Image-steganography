#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "encode.h"
#include "types.h"

// Read and validate arguments 
Status read_and_validate_encode_args(char *argv[],EncodeInfo *encInfo)
{
    //Source image 

    if (strstr(argv[2], ".bmp") != NULL)
    {
        printf(".bmp is present\n");

        encInfo->src_image_fname =
            malloc(strlen(argv[2]) + 1);

        if (encInfo->src_image_fname == NULL)
        {
            return e_failure;
        }

        strcpy(encInfo->src_image_fname, argv[2]);
    }
    else
    {
        printf(".bmp is not present\n");
        return e_failure;
    }

    if (strstr(argv[3], ".txt") != NULL)
    {
        printf(".txt is present\n");

        encInfo->secret_fname =
            malloc(strlen(argv[3]) + 1);

        if (encInfo->secret_fname == NULL)
        {
            return e_failure;
        }

        strcpy(encInfo->secret_fname, argv[3]);
        char *ptr = strrchr(encInfo->secret_fname, '.');

        if (ptr != NULL)
        {
            strcpy(encInfo->extn_secret_file, ptr);
        }
    }
    else
    {
        printf(".txt is not present\n");
        return e_failure;
    }


    //Output image 

    if (argv[4] == NULL)
    {
        printf("Output file is stego.bmp\n");

        encInfo->stego_image_fname =
            malloc(strlen("stego.bmp") + 1);

        if (encInfo->stego_image_fname == NULL)
        {
            return e_failure;
        }

        strcpy(encInfo->stego_image_fname, "stego.bmp");
    }
    else
    {
        printf("Output file is %s\n", argv[4]);

        if (strstr(argv[4], ".bmp") != NULL)
        {
            encInfo->stego_image_fname =
                malloc(strlen(argv[4]) + 1);

            if (encInfo->stego_image_fname == NULL)
            {
                return e_failure;
            }

            strcpy(encInfo->stego_image_fname, argv[4]);
        }
        else
        {
            printf("Output file must be .bmp\n");
            return e_failure;
        }
    }

    return e_success;
}

// Open files
Status open_files(EncodeInfo *encInfo)
{
    //Source image 

    encInfo->fptr_src_image =
        fopen(encInfo->src_image_fname, "rb");

    if (encInfo->fptr_src_image == NULL)
    {
        printf("Error: unable to open %s\n",
               encInfo->src_image_fname);

        return e_failure;
    }
    //Secret file 

    encInfo->fptr_secret =
        fopen(encInfo->secret_fname, "rb");

    if (encInfo->fptr_secret == NULL)
    {
        printf("Error: unable to open %s\n",
               encInfo->secret_fname);

        fclose(encInfo->fptr_src_image);

        return e_failure;
    }
    //Stego image

    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");

    if (encInfo->fptr_stego_image == NULL)
    {
        printf("Error: unable to create %s\n",encInfo->stego_image_fname);

        fclose(encInfo->fptr_src_image);
        fclose(encInfo->fptr_secret);

        return e_failure;
    }

    return e_success;
}
//Close files 

void close_files(EncodeInfo *encInfo)
{
    if (encInfo->fptr_src_image != NULL) fclose(encInfo->fptr_src_image);

    if (encInfo->fptr_secret != NULL)  fclose(encInfo->fptr_secret);

    if (encInfo->fptr_stego_image != NULL) fclose(encInfo->fptr_stego_image);
}
// get BMP imag size
int get_image_size_for_bmp(FILE *fptr_image)
{
    uint width;
    uint height;

    //Width is at byte offset 18 

    fseek(fptr_image, 18, SEEK_SET);

    fread(&width, sizeof(uint), 1, fptr_image);
    fread(&height, sizeof(uint), 1, fptr_image);

    printf("Width  = %u\n", width);
    printf("Height = %u\n", height);

    rewind(fptr_image);

    /*
     For 24-bit BMP:
     3 bytes per pixel
     */

    return width * height * 3;
}
// check capacity
Status check_capacity(EncodeInfo *encInfo)
{
    printf("Enter the magic string: ");

    scanf("%19s", encInfo->MAGIC_STRING);
    //Find secret file size 

    fseek(encInfo->fptr_secret, 0, SEEK_END);

    long secret_file_size =
        ftell(encInfo->fptr_secret);

    rewind(encInfo->fptr_secret);

    long size_of_info = strlen(encInfo->MAGIC_STRING) + sizeof(int)+ strlen(encInfo->extn_secret_file)+ sizeof(int) + secret_file_size;
    // Get image capacity 

    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
    printf("Image capacity = %u bytes\n",encInfo->image_capacity);

    printf("Required capacity = %ld bytes\n", size_of_info * 8);
    if ((size_of_info * 8) <=
        encInfo->image_capacity)
    {
        return e_success;
    }

    return e_failure;
}
//copy BMP header
Status copy_bmp_header(FILE *fptr_src_image,FILE *fptr_dest_image)
{
    char header[54];

    if (fread(header, 1, 54,fptr_src_image) != 54)
    {
        return e_failure;
    }

    if (fwrite(header, 1, 54,  fptr_dest_image) != 54)
    {
        return e_failure;
    }

    return e_success;
}

// Encode size of magic string 

Status encode_size_of_ms(EncodeInfo *encInfo)
{
    char arr[32];

    int size = strlen(encInfo->MAGIC_STRING);


    if (fread(arr, 1, 32, encInfo->fptr_src_image) != 32)
    {
        return e_failure;
    }


    encode_int_to_image(arr, size);


    if (fwrite(arr, 1, 32, encInfo->fptr_stego_image) != 32)
    {
        return e_failure;
    }

    return e_success;
}

//Encode integer into 32 image bytes 

void encode_int_to_image(char *arr, int data)
{
    int i;

    for (i = 0; i < 32; i++)
    {
        // Clear LSB 
        arr[i] = arr[i] & (~1);

        //Get ith bit 
        unsigned int bit =(data >> i) & 1;
        // Store bit 
        arr[i] =
            arr[i] | bit;
    }
}

//Encode magic string 
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    return encode_data_to_image(magic_string, strlen(magic_string), encInfo->fptr_src_image,encInfo->fptr_stego_image);
}

//Encode data into image 

Status encode_data_to_image(const char *data,int size,FILE *fptr_src_image, *fptr_stego_image)
{
    int i;
    for (i = 0; i < size; i++)
    {
        char arr[8];


        if (fread(arr, 1, 8,fptr_src_image) != 8)
        {
            return e_failure;
        }
        encode_char_to_image( arr,data[i]);
        if (fwrite(arr, 1, 8, fptr_stego_image) != 8)
        {
            return e_failure;
        }
    }

    return e_success;
}

//Encode one character 
void encode_char_to_image(char *arr, char data)
{
    int i;
    for (i = 0; i < 8; i++)
    {
        //Clear LSB 
        arr[i] = arr[i] & (~1);

        //Get ith bit 
        unsigned int bit = ((unsigned char)data >> i) & 1;
    //Store bit
        arr[i] = arr[i] | bit;
    }
}

//Encode secret file extension 
Status encode_secret_file_extn(const char *file_extn,EncodeInfo *encInfo)
{
    return encode_data_to_image(file_extn,strlen(file_extn),encInfo->fptr_src_image,encInfo->fptr_stego_image);
}
// Encode secret file size 

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char arr[32];
    if (fread(arr, 1, 32,encInfo->fptr_src_image) != 32)
    {
        return e_failure;
    }
    encode_int_to_image(arr,(int)file_size);


    if (fwrite(arr, 1, 32,encInfo->fptr_stego_image) != 32)
    {
        return e_failure;
    }

    return e_success;
}

//Encode secret file data

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char ch;
    rewind(encInfo->fptr_secret);

    while (fread(&ch, 1, 1,encInfo->fptr_secret) == 1)
    {
        if (encode_data_to_image( &ch,1, encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_failure)
        {
            return e_failure;
        }
    }

    return e_success;
}

//Copy remaining image data 
Status copy_remaining_img_data( FILE *fptr_src, FILE *fptr_dest)
{
    char ch;
    while (fread(&ch, 1, 1,fptr_src) == 1)
    {
        if (fwrite(&ch, 1, 1, fptr_dest) != 1)
        {
            return e_failure;
        }
    }

    return e_success;
}
//Main encoding function

Status do_encoding(EncodeInfo *encInfo)
{
    if (open_files(encInfo) == e_failure)
    {
        printf("Error: can't open files\n");
        return e_failure;
    }
    printf("Opened files successfully\n");
    if (check_capacity(encInfo) == e_failure)
    {
        printf("Error: image capacity is not enough\n");
        close_files(encInfo);
        return e_failure;
    }

    printf("Size is enough to hide secret\n");
    if (copy_bmp_header( encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        printf("Error: copying BMP header failed\n");
        close_files(encInfo);
        return e_failure;
    }
    printf("Copied header successfully\n");
    if (encode_size_of_ms(encInfo)== e_failure)
    {
        printf("Error: encoding magic string size failed\n");
        close_files(encInfo);
        return e_failure;
    }
    printf("Encoded size of magic string\n");

    if (encode_magic_string(encInfo->MAGIC_STRING,encInfo) == e_failure)
    {
        printf("Error: encoding magic string failed\n");
        close_files(encInfo);
        return e_failure;
    }
    printf("Encoded magic string\n");
    if (encode_secret_file_extn(encInfo->extn_secret_file,encInfo) == e_failure)
    {
        printf("Error: encoding secret extension failed\n");
        close_files(encInfo);

        return e_failure;
    }

    printf("Encoded secret file extension\n");
    fseek(encInfo->fptr_secret,  0, SEEK_END);
    long file_size = ftell(encInfo->fptr_secret);

    if (encode_secret_file_size( file_size, encInfo) == e_failure)
    {
        printf("Error: encoding secret file size failed\n");
        close_files(encInfo);
        return e_failure;
    }

    printf("Encoded secret file size\n");

    if (encode_secret_file_data(encInfo) == e_failure)
    {
        printf("Error: encoding secret file data failed\n");
        close_files(encInfo);
        return e_failure;
    }
    printf("Encoded secret file data\n");

    if (copy_remaining_img_data( encInfo->fptr_src_image, encInfo->fptr_stego_image)== e_failure)
    {
        printf("Error: copying remaining image data failed\n");
        close_files(encInfo);
        return e_failure;
    }
    printf("Copied remaining image data\n");
    close_files(encInfo);

    return e_success;
}