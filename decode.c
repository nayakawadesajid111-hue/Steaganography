#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "types.h"
#include "common.h"
#include "decode.h"

/*Function definition of read and validation CLA argument
 *Formal argument - 1. char vector.
                    2. structure pointer.
 *return type - (Status - enum type) e_success/ e_failure
 * Operation
 *         1.Check for extention
 *         2.copy argument into structure member
*/
Status Decode_read_validation_arg(char *argv[], Decodeinfo *dncinfo)
{
    if (strstr(argv[2], ".bmp") != NULL)
    {
        dncinfo->stegoimg_filenme = argv[2];
    }
    else
    {
        return e_failure;
    }
    if (argv[3] != NULL)
    {
        dncinfo->output_fname = argv[3];
    }
    else
    {
        dncinfo->output_fname = "unknownname";
    }

    return e_success;
}

/*Function definition for open decodin files
 *Formal argument - structure pointer.
 *Return type - (Status - enum type) e_success/ e_failure.
 *Opration - 1.Open encrypted file(.bmp) in read mode
             2. error check.
 **/
Status open_decodefiles(Decodeinfo *dncinfo)
{
    dncinfo->fptr_stegoimg = fopen(dncinfo->stegoimg_filenme, "r");
    if (dncinfo->fptr_stegoimg == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", dncinfo->stegoimg_filenme);

        return e_failure;
    }
    printf("INFO: Opened /%s/ encrypted file.\n", dncinfo->stegoimg_filenme);
    fseek(dncinfo->fptr_stegoimg, 54, SEEK_SET);
    return e_success;
}
/*  Function definition for decode_bytes_data
 *  Formal argument -string of read data and structure pointer.Return type - returns decoded character to the called function.
 *  Operation - (1111 0011 & 1 = 00000001 << iterative index) | character. this operation for 8 time to get a encoded charater
 *  */

char decode_bytes_data(char *data, Decodeinfo *dncinfo)
{
    unsigned char a = 0;
    for (int i = 0; i < 8; i++)
    {
        a |= ((data[i] & 1) << (i));
    }
    return a;
}
/*Function definition for  decoding data image
 *Function have size and structure pointer formal argument and returns status operation (e_success or e_failure).
 *Functions read data from encrypted .bmp file uses fread function. passes read data to function decode_byte_data
 *return character storeed temp string later copied to structure member 
 */
Status decode_data_image(uint size, Decodeinfo *dncinfo)
{
    char buffer[8];
    char decodedstr[size];
    int i;
    for (i = 0; i < size; i++)
    {
        fread(buffer, 8, 1, dncinfo->fptr_stegoimg);
        decodedstr[i] = decode_bytes_data(buffer, dncinfo);
    }
    decodedstr[i] = '\0';
    strcpy(dncinfo->decoded_data, decodedstr);

    return e_success;
}
/*Function definiton for decoding magic string have magic string and structure pointer asds formal argument
 *function return status of operation call function decode_image_data and compare magic string  with decoded 
 * magic string 
 *  */

Status decode_magic_string(char *magic_string, Decodeinfo *dncinfo)
{

    decode_data_image(strlen(magic_string), dncinfo);
    if (strcmp(dncinfo->decoded_data, magic_string) == 0)
    {
        printf("INFO: Magic string matched.\n");
       
    }
    else{
        printf("INFO: Magic string not matching\n");
        return e_failure;
    }
     return e_success;
}
/*Function definition for decoding  integer from encrypted file
 * have size and structure pointer formal argument return status of  operation
 * function reads 32 bytes of data from .bmp files and decodes it into intger(size
 * */

Status decode_size_lsb(uint size, Decodeinfo *dncinfo)
{
    char buffer[32];
    uint decoded_size = 0;
    int i;
    fread(buffer, 32, 1, dncinfo->fptr_stegoimg);
    for (i = 0; i < 32; i++)
    {
        decoded_size |= ((buffer[i] & 1) << (i));
    }
    dncinfo->size = decoded_size;
    return e_success;
}
/*Function definition decoding extension size
 *Formal argument 1. strucure pointer
 *return status operation
 *calls the function decode size lsb
  */
Status decode_exten_size(Decodeinfo *dncinfo)
{
    decode_size_lsb(4, dncinfo);
}
/*Function definition for decoding extention of file 
 * Formal arguments - structure pointer
 * Returns status of Operation
 * calls function decode_data_image
 * if user entered output files extention in cla argument function 
 * compares it decoded extention or else user not entered any file for ouput 
 * default filename is created with decoded extention*/
Status decode_file_extn(Decodeinfo *dncinfo)
{
    decode_data_image(dncinfo->size, dncinfo);

    char temp[4];
    strcpy(temp, dncinfo->decoded_data);
    if (dncinfo->output_fname == "unknownname")
    {
        char *ptr = malloc(15);
        if(ptr == NULL)
        {
            return e_failure;
        }
        strcpy(ptr, "output"); 
        strcat(ptr, temp);

        dncinfo->output_fname = ptr;
    
    }
    else
    {
        strcpy(dncinfo->output_extn_file, strstr(dncinfo->output_fname, "."));
        if (strcmp(dncinfo->output_extn_file, temp) == 0)
        {
            printf("INFO: extention matched successfully\n");
            return e_success;
        }
        else
        {
            return e_failure;
        }

    }
    return e_success;
}
/*Function definition decoding file size
 *Formal argument 1. strucure pointer
 *return status operation
 *calls the function decode size lsb
  */
Status decode_file_size(Decodeinfo *dncinfo)
{
    decode_size_lsb(4, dncinfo);
    return e_success;
}

/*Function definition for decoding secret data
 *Formal argument - structure pointer
 *Opens output file write mode
 *calls function decode_data_image
 *decoded data written on output file(fputs function)
 */
Status decode_secret_data(Decodeinfo *dncinfo)
{
    dncinfo->fptr_outputfile = fopen(dncinfo->output_fname, "w");
    if (dncinfo->fptr_outputfile == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", dncinfo->output_fname);

        return e_failure;
    }
    decode_data_image(dncinfo->size, dncinfo);
    fputs(dncinfo->decoded_data, dncinfo->fptr_outputfile);

    fclose(dncinfo->fptr_outputfile);
    return e_success;
}


/*Function definition for do_decoding 
 * Formal argument - structure pointer
 * function calls step by step 
 * Gives msg to display of user according to operation performed*/
Status do_decoding(Decodeinfo *dncinfo)
{
    if (open_decodefiles(dncinfo) == e_success)
    {
        printf("INFO: Open file success.\n");
        printf("INFO: Decoding magic string.\n");
       
        if (decode_magic_string(MAGIC_STRING, dncinfo) == e_success)
        {
            printf("INFO: Magic string decoded successfully.\n");
            printf("INFO: Decoding file extention size.\n");
            if (decode_exten_size(dncinfo) == e_success)
            {
                printf("INFO: Decoded size of extention.\n");
                printf("INFO: Decoding of file extention.\n");
                if (decode_file_extn(dncinfo) == e_success)
                {
                    printf("INFO: Decoded extension of file successfully.\n");
                    printf("INFO: Decoding size of file.\n");
                    if (decode_file_size(dncinfo) == e_success)
                    {
                        printf("INFO: Decoded file size successfully.\n");
                        printf("INFO: Decoding secret data.\n");
                        if (decode_secret_data(dncinfo) == e_success)
                        {
                            printf("INFO: Decoded secret data successfully.\n");
                            printf("INFO: Decoded Data\n");
                            printf("----------------------------------------------------------------------\n");
                            printf("%45s\n",dncinfo->decoded_data);
                            printf("----------------------------------------------------------------------\n");

                        }
                        else
                        {
                            printf("INFO: Decoding of secret data is failed.\n");
                            return e_failure;
                        }
                    }
                    else
                    {
                        printf("INFO: Decoding of file size is failed.\n");
                        return e_failure;
                    }
                }
                else
                {
                    printf("INFO: Decoding of extention file is failed.\n");
                    return e_failure;
                }
            }
            else
            {
                printf("INFO: Decoding of extention file size is failed.\n");
                return e_failure;
            }
        }
        else
        {
            printf("INFO: Decoding of magic string is failed.\n");
            return e_failure;
        }
    }
    else
    {
        printf("INFO: Open file failed.\n");
        return e_failure;
    }
    return e_success;
}
