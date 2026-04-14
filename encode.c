#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "common.h"

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */

uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width  = %u.\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u.\n", height);

    // Return image capacity
    return width * height * 3;
}

/*
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    printf("INFO: Opening required files.\n");
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

        return e_failure;
    }
    printf("INFO: Opened-> /%s/\n", encInfo->src_image_fname);
    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s.\n", encInfo->secret_fname);

        return e_failure;
    }
    printf("INFO: Opened-> /%s/\n", encInfo->secret_fname);

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

        return e_failure;
    }
    printf("INFO: Opened-> /%s/\n", encInfo->stego_image_fname);

    // No failure return e_success
    return e_success;
}
/*Function definition for reading validating CLA argument
 *formal argument :
 *                1.Argv(filename)
 *                2.structure pointer
 * return enum(status) - 1 or 0
 *                     - 0 - e_success
 *                     - 1 - e_failure
 * Declaraed in - "encode.h" filename
 * */
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{

    if (strstr(argv[2], ".bmp") != NULL)
    {
        encInfo->src_image_fname = argv[2];
    }
    else
    {
        return e_failure;
    }
    if (strstr(argv[3], ".txt") != NULL)
    {
        encInfo->secret_fname = argv[3];
    }
    else
    {
        return e_failure;
    }

    /*When user choose -e "encoding"*/
    if ((strcmp(argv[1], "-e") == 0) && argv[4] == NULL)
    {
        encInfo->stego_image_fname = "Default.bmp";
    }
    else
    {
        if (strstr(argv[4], ".bmp") != NULL)
        {
            encInfo->stego_image_fname = argv[4];
            return e_success;
        }
        else
        {
            return e_failure;
        }
    }
    return e_success;
}
/*Function defintion for finding size of file
formal argument - file pointer  
function returns size of file*/
uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    return ftell(fptr);
}


/*Function defintion for copying bmp header
  formal argument file pointers of source bmp file and output bmp file
  function reads 54 bytes of data from source image 
  writes into  output bmp file*/
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char buffer[54];
    // Read operation
    fseek(fptr_src_image, 0, SEEK_SET);
    fread(buffer, 54, 1, fptr_src_image);

    // write operation
    fwrite(buffer, 54, 1, fptr_dest_image);
    return e_success;
}


/*Function definition for check capacity of image
 * Formal argument - structure pointer
 * Calculates image capacity and secret file size
 * compares size of source ,bmp file with size of data tobe encoded
 * Return status operation*/
Status check_capacity(EncodeInfo *encinfo)
{
    encinfo->image_capacity = get_image_size_for_bmp(encinfo->fptr_src_image);
    encinfo->size_secret_file = get_file_size(encinfo->fptr_secret);
    if (get_file_size(encinfo->fptr_src_image) > 16 + 32 + 32 + 32 + (encinfo->size_secret_file * 8))
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}


/*Function definition for encoding byte to lsb
  formal argument - 1 byte of character data to encoded for example data to be encoded is "#*"
   # is passed to the function with  8 byte of image data
    '#' = 0010 0011 
     8 byte data = 01 02 00 01 01 00 04 05 03
     1st byte  0000 0001 
     lsb of 1bye cleared and or(|) with each bit of character data  
     */
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for (int i = 0; i < 8; i++)
    {
        image_buffer[i] = (image_buffer[i] & 0xFE) | (((unsigned)data >> i) & 1);
    }
    return e_success;
}

/*Function defintion for encoding data to image
 *formal argument - data to be encoded,size of data ,structure pointer
 *uses fread function read 8 byte of data from source image to encode 1 byte data
 *copies encoded data to output image using fwrite function
 */
Status encode_data_to_image(char *data, int size, EncodeInfo *encInfo)
{
    for (int i = 0; i < size; i++)
    {
        fread(encInfo->image_data, 8, 1, encInfo->fptr_src_image);
        encode_byte_to_lsb(data[i], encInfo->image_data);
        fwrite(encInfo->image_data, 8, 1, encInfo->fptr_stego_image);
    }
    return e_success;
}
/*Function defintion for encoding magic string */
Status encode_magic_string(char *magic_string, EncodeInfo *encInfo)
{
    encode_data_to_image(magic_string, strlen(magic_string), encInfo);
    return e_success;
}
/*Function defintion encoding size of extention*/
Status encode_secret_file_ext_size(long file_size, EncodeInfo *encInfo)
{
    encode_size_lsb(file_size, encInfo);
    return e_success;
}


/*Function defintion for  encoding file extention
 *Formal argument -  secret data file extention(.txt) ,structure pointer
 *functions call encode data function later extension is encoded */

Status encode_secret_file_extn(char *file_extn, EncodeInfo *encInfo)
{
    encode_data_to_image(file_extn, strlen(file_extn), encInfo);
    return e_success;
}


/*Function defintion enode size lsb
 * Function reads 32 bytes from source image and intger(size)
 * is enoded at lsb of data
 * for enoding for example: 1111 0011 last bit of data  is cleared == 1111 0010
 *  if  size is 4 byte == 00000000 00000000 00000000 00000100  for each iteration
 *  last bit 1 byte is  cleared and or(|) with size
 * Based upon operation returns status
 * */
Status encode_size_lsb(long file_size, EncodeInfo *encInfo)
{
    char str[32];
    fread(str, 32, 1, encInfo->fptr_src_image);
    for (int i = 0; i < 32; i++)
    {
        str[i] = str[i] & 0xFE | ((file_size >> i) & 1);
    }
    fwrite(str, 32, 1, encInfo->fptr_stego_image);
    return e_success;
}

/*Function definition for encoding file size
 * formal argument - size ,structure pointer
 * calls function encode size lsb
 * returns status of operation */
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    encode_size_lsb(file_size, encInfo);
    return e_success;
}


/*Function definition for encoding  secret file data
 * Formal argument - Structure pointer
 * Reads data from secret text file and passed to
 * function encode data image
 * Returns status of  operation to called function*/
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char str[encInfo->size_secret_file];
    fseek(encInfo->fptr_secret, 0, SEEK_SET);
    fgets(str, encInfo->size_secret_file, encInfo->fptr_secret);
    encode_data_to_image(str, encInfo->size_secret_file, encInfo);

    return e_success;
}


/*Function defintion for copying remqaining data to output image
 *Formal argument - structure pointer
 *remaining data = header size + image capacity - size of src image
 *calculated remaining data is copied into to secret image
 */
Status copy_remaining_img_data(EncodeInfo *encInfo)
{
    int remaining_byte = 54 + encInfo->image_capacity - ftell(encInfo->fptr_src_image);
    char buffer[remaining_byte];
    fread(buffer, remaining_byte, 1, encInfo->fptr_src_image);
    fwrite(buffer, remaining_byte, 1, encInfo->fptr_stego_image);
    return e_success;
}


/*Function definition for do encoding
 *Formal argument - strucure pointer
 *Calls function step by step returns
 status to the main function.  displays msg according to operation */
Status do_encoding(EncodeInfo *encInfo)
{
    if (open_files(encInfo) == e_success)
    {
        printf("INFO: Open file success.\n");
        printf("INFO: Checking capacity\n");
        if (check_capacity(encInfo) == e_success)
        {
            printf("INFO: Check capacity success.\n");
            printf("INFO: Copying header.\n");
            if (copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
            {
                printf("INFO: Copy header of '%s' >> '%s' success.\n", encInfo->src_image_fname, encInfo->stego_image_fname);
                printf("INFO: Encoding magic string.\n");
                if (encode_magic_string(MAGIC_STRING, encInfo) == e_success)
                {
                    printf("INFO: Magic string encode success.\n");
                    printf("INFO: Encoding secret file extention size.\n");
                    strcpy(encInfo->extn_secret_file, strstr(encInfo->secret_fname, "."));
                    if (encode_secret_file_ext_size(strlen(encInfo->extn_secret_file), encInfo) == e_success)
                    {
                        printf("INFO: File extension size encode success.\n");
                        printf("INFO: Encoding file extention.\n");

                        if (encode_secret_file_extn(encInfo->extn_secret_file, encInfo) == e_success)
                        {
                            printf("INFO: Extention encode success\n");
                            printf("INFO: Encoding size of secret file.\n");
                            if (encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_success)
                            {
                                printf("INFO: Secret file size encode success\n");
                                printf("INFO: Encoding secret file data.\n");
                                if (encode_secret_file_data(encInfo) == e_success)
                                {
                                    printf("INFO: Secret file data encode success.\n");
                                    printf("INFO: Copying remaining data.\n");
                                    if (copy_remaining_img_data(encInfo) == e_success)
                                    {
                                        printf("INFO: Remaining data copy success.\n");
                                    }
                                    else
                                    {
                                        printf("INFO: Remaining data copy failed.\n");
                                        return e_failure;
                                    }
                                }
                                else
                                {
                                    printf("INFO: Secret file data encode failed.\n");
                                    return e_failure;
                                }
                            }
                            else
                            {
                                printf("INFO: Secret file size encode failed\n.");
                                return e_failure;
                            }
                        }
                        else
                        {
                            printf("INFO:Extention encode failed.\n");
                            return e_failure;
                        }
                    }
                    else
                    {
                        printf("INFO: Extention size encode failed.\n");
                    }
                }
                else
                {
                    printf("INFO: Magic string encode failed.\n");
                    return e_failure;
                }
            }
            else
            {
                printf("INFO: Copy of header failed");
                return e_failure;
            }
        }
        else
        {
            printf("INFO: checking image capacity failed.\n");
            return e_failure;
        }
    }
    else
    {
        printf("INFO: Open file failed\n");
        return e_failure;
    }
    return e_success;
}