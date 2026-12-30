#include<stdio.h>
#include<string.h>
#include"decode.h"
#include"common.h"

#ifndef COMMON_H
#define COMMON_H

/* Magic string to identify whether stegged or not */
#define MAGIC_STRING "#*"

#endif

/************************Function Definitions*************************/

//function for reading and validating the input arguments by user
Status read_and_validate_decode_arg(DecodeInfo *decodeInfo, char **argv )
{
    //validating argv[2]
    if(argv[2] == NULL)
    {
        puts("NO INPUT FILE PASSED");
        return d_failure;
    }
    if(strstr(argv[2] , ".bmp") == NULL)
    {
        puts("Other file than \".bmp\" file was passed");
        return d_failure;
    }
    decodeInfo->Decode_source_fname = argv[2];
    //validating argv[3]
    if(argv[3] == NULL)
    {
        return d_success;
    }
    else if(strstr(argv[3], ".txt") == NULL)
    {
       puts("Other file than \".txt\" file was passed");
       return d_failure;
    }
    else
    {
    //copying the name to the structue member for source file name
       strcpy(decodeInfo->decoded_output_fname, argv[3]);
    }
    puts("Input Validation successful");
    return d_success;
}

//function for openig the source and destination files
Status open_all_files(DecodeInfo *decodeInfo, char **argv)
{
    //opening the source file in read mode
    decodeInfo->fptr_decode_src = fopen(decodeInfo->Decode_source_fname, "rb");
    if(decodeInfo->fptr_decode_src == NULL)
    {
        perror("fopen");
        fprintf(stderr, "Error: Unable to open the file %s\n", decodeInfo->Decode_source_fname);
        return e_failure;
    }
    //opening the destination file in write mode
if(argv[3] != NULL)
{
    decodeInfo->fptr_decode_output = fopen(decodeInfo->decoded_output_fname, "wb");
    if(decodeInfo->fptr_decode_output == NULL)
    {
        perror("fopen");
        fprintf(stderr, "Error: Unable to open the file %s\n", decodeInfo->decoded_output_fname);
        return e_failure;
    }
}
    puts("Opened all files successfully");
    return d_success;
}

//function for performing decoding
Status do_decoding(DecodeInfo *decodeInfo, char **argv)
{
    int ret = open_all_files(decodeInfo,argv);
    if(ret == d_failure)
    {
        printf("failed to open all the files\n");
        return d_failure;
    }
    if(decoding_magic_string(decodeInfo) == d_failure)
    {
        puts("ERROR No Data found!!");
        return d_failure;
    }
    if(get_src_file_extn_size(decodeInfo) == e_failure)
    {
        puts("Failure to get the source file extension size");
        return e_failure;
    }
    if(decode_src_extn_type(decodeInfo,argv) == d_failure)
    {
       puts("Failure to decode the source extension type");
       return d_failure;
    }
    if(decode_src_file_size(decodeInfo) == e_failure)
    {
        puts("Failure to decode the source file size");
        return d_failure;
    }
    if(argv[3] == NULL)
    {
        if(output_file_opening(decodeInfo,argv) == e_failure)
        {
            puts("Failed to open output file");
            return d_failure;
        }
    }
    if(decoding_secret_data(decodeInfo) == e_failure)
    {
        puts("Failed to decode secret file");
        return d_failure;
    }
      return d_success;
}

//decoding the magic string
Status decoding_magic_string(DecodeInfo *decodeInfo)
{
    fseek(decodeInfo->fptr_decode_src, 54, SEEK_SET);
    for(int i=0; i<MAGIC_STRLEN; i++)
    {
        //reading input from source and copying to buffer array[8]
        fread(decodeInfo->image_buffer_decode, 8 , sizeof(char),decodeInfo->fptr_decode_src);
        for(int j = 0; j < MAX_IMAGE_BUFFER_SIZE; j++)
        {
           //copying the lsb to another array for each iteration
           decodeInfo->array[j] =  decodeInfo->image_buffer_decode[j] & 0x01;       // output is 0/1
        }
          char ch = 0;
          for(int j=0; j< MAX_IMAGE_BUFFER_SIZE; j++)
            {
               ch = (ch << 1) |  decodeInfo->array[j];
            }
            //store the decoded character
                decodeInfo->magic_str[i] = ch;
    }
        decodeInfo->magic_str[MAGIC_STRLEN] = '\0';     //adding '\0' character at end
        if(strcmp(decodeInfo->magic_str , MAGIC_STRING ) != 0)
        {
            puts("Magic string did not matched");
            return d_failure;
        }
        puts("Decoding magic string successful!!!.......");
        return d_success;
}

//get the secret file extension size:
Status get_src_file_extn_size(DecodeInfo *decodeInfo)
{
    unsigned char str[32];  //to store 4 bytes of integer
    fread(str ,32, sizeof(char),decodeInfo->fptr_decode_src);
    unsigned int ch = 0;
    for(int i=0; i<32; i++)
    {
        ch = (ch << 1) | (str[i] & 0x01);
    }
      decodeInfo->src_image_extn_size = ch;
      if(decodeInfo->src_image_extn_size >= MAX_EXTN_SIZE)
      {
        puts("Invalid extension size");
        return e_failure;
      }
      //printf("The size of source extension is : %d\n", decodeInfo->src_image_extn_size);
      return e_success;
}

//decode the secret file extension 
Status decode_src_extn_type(DecodeInfo *decodeInfo, char **argv)
{
    for(int i=0; i < decodeInfo->src_image_extn_size; i++)
    {
        fread(decodeInfo->image_buffer_decode, 8, sizeof(char), decodeInfo->fptr_decode_src); //read 8 bytes from secret file
        unsigned char ch = 0;
       for(int j=0; j< MAX_IMAGE_BUFFER_SIZE; j++)
       {
            //get the lsb
            ch = (ch << 1) | (decodeInfo->image_buffer_decode[j] & 0x01);
       }
            decodeInfo->src_image_extn[i] = ch;
    }
            decodeInfo->src_image_extn[decodeInfo->src_image_extn_size] = '\0';
            return d_success;
}

//to open the output file
Status output_file_opening(DecodeInfo *decodeInfo, char **argv)
{
    sprintf(decodeInfo->decoded_output_fname,"output%s",decodeInfo->src_image_extn);
    //opening the destination file in write mode
    decodeInfo->fptr_decode_output = fopen(decodeInfo->decoded_output_fname, "wb");
    if(decodeInfo->fptr_decode_output == NULL)
    {
        perror("fopen");
        fprintf(stderr, "Error: Unable to open the file %s\n", decodeInfo->decoded_output_fname);
        return e_failure;
    }
    puts("Successfully opened output file");
    return d_success;
}

//Function for decoding the secret file size
Status decode_src_file_size(DecodeInfo *decodeInfo)
{
    unsigned char str[32];  //to store 4 bytes of integer
    fread(str, sizeof(char), 32, decodeInfo->fptr_decode_src); //fetch 32 bits from secret file
    unsigned int ch = 0;
    for(int i=0; i<32; i++)
    {
        ch = (ch << 1) | (str[i] & 0x01);  //fetch bit from lsb and form a number
    }
      decodeInfo->src_data_size = ch;
     // printf("The size of source file is : %d\n", decodeInfo->src_data_size);
      return e_success;
}

//decoding secret data
Status decoding_secret_data(DecodeInfo *decodeInfo)
{
    for(int i=0; i < decodeInfo->src_data_size; i++)
    {
        fread(decodeInfo->image_buffer_decode, sizeof(char) ,8, decodeInfo->fptr_decode_src);
        unsigned char ch = 0;
       for(int j=0; j< MAX_IMAGE_BUFFER_SIZE; j++)
       {
            //get the lsb
            ch = (ch << 1) | (decodeInfo->image_buffer_decode[j] & 0x01);
       }

           fwrite(&ch, sizeof(char),1 , decodeInfo->fptr_decode_output);
    } 
            printf("Successfully decoded the data\n");
            return d_success;
}

 