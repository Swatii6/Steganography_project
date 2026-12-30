//functions declaration, structures and macros in this file
#include"types.h"

#define MAGIC_STRLEN 2
#define MAX_IMAGE_BUFFER_SIZE  8
#define MAX_EXT_SIZE_INT  (MAX_IMAGE_BUFFER_SIZE * 4)
#define MAX_EXTN_SIZE 10


typedef struct DecodeInfo
{
    //source file
    char *Decode_source_fname;
    FILE *fptr_decode_src;
    char magic_str[MAGIC_STRLEN + 1];
    char image_buffer_decode[MAX_IMAGE_BUFFER_SIZE];
    char array[MAX_IMAGE_BUFFER_SIZE];
    unsigned int src_image_extn_size;
    char src_image_extn[MAX_EXTN_SIZE];
    unsigned int  src_data_size;

    //output file
    char decoded_output_fname[100];
    FILE *fptr_decode_output;

}DecodeInfo;

//validation of input arg.
Status read_and_validate_decode_arg(DecodeInfo *decodeInfo, char **argv );

//function for openig the source and destination files
Status open_all_files(DecodeInfo *decodeInfo,char **argv);  //argv added remember...

//function for performing decoding
Status do_decoding(DecodeInfo *decodeInfo,char **argv);   ///same here..

//decoding the magic string
Status decoding_magic_string(DecodeInfo *decodeInfo);

//get the source file extension size
Status get_src_file_extn_size(DecodeInfo *decodeInfo);

//decode source file extension 
Status decode_src_extn_type(DecodeInfo *decodeInfo,char **argv);

//to open the output file
Status output_file_opening(DecodeInfo *decodeInfo, char **argv);

//Decode the secret file size
Status decode_src_file_size(DecodeInfo *decodeInfo);

//decoding secret data
Status decoding_secret_data(DecodeInfo *decodeInfo);

