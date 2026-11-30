/* Name : Rekha Ninganagouda Melinamani
Date : 14/09/2026
Description : Least Significant (LSB) image stegnography is technique that hides secret data inside
              the smallest bits of an image's pixel values so the human eye cannot see any changes */

              
#include <stdio.h>
#include <string.h>
#include "types.h"
#include "encode.h"
#include "decode.h"

OperationType check_operation_type(char *argv[])
{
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

int main(int argc, char *argv[])
{
    EncodeInfo encInfo;
    DecodeInfo decInfo;

    if (argc < 2)
    {
        printf("Usage:\n");
        printf("./a.out -e source.bmp secret.txt [stego.bmp]\n");
        printf("./a.out -d stego.bmp [output.txt]\n");
        return 1;
    }

    OperationType operation = check_operation_type(argv);

    if (operation == e_encode)
    {
        printf("You choose encoding\n");

        if (argc < 4)
        {
            printf("Usage:\n");
            printf("./a.out -e source.bmp secret.txt [stego.bmp]\n");
            return 1;
        }

        if (read_and_validate_encode_args(argv, &encInfo) == e_success)
        {
            printf("Read and validate success\n");

            if (do_encoding(&encInfo) == e_success)
                printf("Encoding successful\n");
            else
                printf("Encoding failed\n");
        }
        else
        {
            printf("Read and validate failure\n");
        }
    }
    else if (operation == e_decode)
    {
        printf("You choose decoding\n");

        if (argc < 3)
        {
            printf("Usage:\n");
            printf("./a.out -d stego.bmp [output.txt]\n");
            return 1;
        }

        if (read_and_validate_decode_args(argv, &decInfo) == e_success)
        {
            printf("Read and validate success\n");

            if (do_decoding(&decInfo) == e_success)
                printf("Decoding successful\n");
            else
                printf("Decoding failed\n");
        }
        else
        {
            printf("Read and validate failure\n");
        }
    }
    else
    {
        printf("Unsupported operation\n");
        printf("Usage:\n");
        printf("./a.out -e source.bmp secret.txt [stego.bmp]\n");
        printf("./a.out -d stego.bmp [output.txt]\n");
    }

    return 0;
}