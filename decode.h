#ifndef DECODE_H
#define DECODE_H

#include "types.h"
#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 4

/*Structure _Decodeinfo renamed Decodeinfo */
typedef struct _Decodeinfo
{
    char*stegoimg_filenme;
    FILE*fptr_stegoimg;
   

    /* Secret File Info */
    char *output_fname;
    FILE *fptr_outputfile;
    char output_extn_file[MAX_FILE_SUFFIX];
    char decoded_data[MAX_SECRET_BUF_SIZE];
    uint size;
    
}Decodeinfo;


/*Read validation of input files*/
Status Decode_read_validation_arg(char*argv[],Decodeinfo*dncinfo);

/*Fnction prototype for starting  decoding*/
Status do_decoding(Decodeinfo*dncinfo);

/*Function prototype for opening file */
Status open_decodefiles(Decodeinfo*dncinfo);

/*function prototype decoding magic string*/
Status decode_magic_string(char*magic_string,Decodeinfo*dncinfo);

/*Function prototype for decoding character data*/
Status decode_data_image(uint size,Decodeinfo*dncinfo);
 
/*function prototype decoding data at lsb*/
char decode_bytes_data(char*data, Decodeinfo*dncinfo);

/*Function prototype for decoding extention size*/
Status decode_exten_size(Decodeinfo*dncinfo);

/*Function prototype for decoding integer data  */
Status decode_size_lsb(uint size,Decodeinfo*dncinfo); 

/*Function prototype for decoding extention */
Status decode_file_extn(Decodeinfo*dncinfo);

/*Function prototype for  decoding  size of secrett data*/
Status decode_file_size(Decodeinfo*dncinfo);

/*Function prototype for decoding secret data*/
Status decode_secret_data(Decodeinfo*dncinfo);




#endif