#include <stdio.h>
#include <string.h>
#include<stdlib.h>
#include "encode.h"
#include "types.h"
#include "decode.h"

int main(int argc, char *argv[])
{
    if(argc < 2)
    {
        printf("INFO: Enter valid CLA Arguments.\n");
         printf("Usage:\n1. Encode ./a.out -e beautiful.bmp secret.txt stego.bmp\n2. Decode ./a.out -d stego.bmp output.txt.\n");
        return 0;
    }

    if(strcmp(argv[1],"-e")== 0)
    {
        if(argc<4)
        {
            printf("INFO: Enter valid CLA Arguments\n");
             printf("Usage:\n1. Encode ./a.out -e beautiful.bmp secret.txt stego.bmp\n2. Decode ./a.out -d stego.bmp output.txt.\n");
            return 0;
        }
    }
    else if(strcmp(argv[1],"-d")== 0)
    {
        if(argc<3)
        {
            printf("INFO: Enter valid CLA Arguments\n");
             printf("Usage:\n1. Encode ./a.out -e beautiful.bmp secret.txt stego.bmp\n2. Decode ./a.out -d stego.bmp output.txt.\n");
            return 0;
        }
    }
    EncodeInfo E1;
    Decodeinfo D1;
    int choice = check_operation_type(argv);
    if (choice == e_encode)
    {
        printf("INFO: Encoding is selected\n");

        int flag = read_and_validate_encode_args(argv, &E1);
        if (flag == e_success)
        {
            printf("INFO: Read and validation success.\n");
            if (do_encoding(&E1) == e_success)
            {
                printf("INFO: Encoding success.\n");
            }
            else
            {
                printf("INFO: Failed to encode.\n");
                return 0;
            }
        }
        else if (flag == e_failure)
        {
            printf("INFO: Read and validation failure.\n");
            printf("INFO: File must contain extention(.bmp and .txt).\n");
            printf("Usage:\n1. Encode ./a.out -e beautiful.bmp secret.txt stego.bmp\n2. Decode ./a.out -d stego.bmp output.txt.\n");
            return 0;
        }
    }
    else if (choice == e_decode)
    {
        printf("INFO: Decoding is selected\n");
        int flag = Decode_read_validation_arg(argv, &D1);
        if (flag == e_success)
        {
            printf("INFO: Read and validation of encrepted file success.\n");
            if(do_decoding(&D1) == e_success)
            {
                printf("INFO: Decoding success.\n");

            }
            else{
                printf("INFO: Decoding failed.\n");
            }

        }
        else if (flag == e_failure)
        {
            printf("INFO: Read and validation failed.\n");
            printf("INFO: File must contain extention(.bmp and .txt).\n");
            printf("Usage:\n1. Encode ./a.out -e beautiful.bmp secret.txt stego.bmp\n2. Decode ./a.out -d stego.bmp output.txt\n");
            return 0;
        }
    }
    else
    {
        printf("Inavlid choice\n");
        printf("Usage:\n1. Encode ./a.out -e beautiful.bmp secret.txt stego.bmp\n2. Decode ./a.out -d stego.bmp output.txt\n");

        return 0;
    }
    return 0;
}
/*Function definition for check operation type
  Formal argument - string literal from CLA
  returns e_encode/e_decode based upon CLA */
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

