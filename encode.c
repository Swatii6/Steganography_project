#include <stdio.h>
#include<string.h>
#include "encode.h"
#include "types.h"
#include "common.h"

/* Function Definitions */

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    //validate ".bmp" file @ argv[2]
    if(argv[2] == NULL)
    {
        printf("No bmp file was passed");
        return e_failure;
    }
    if(strstr(argv[2], ".bmp") == NULL)
    {
        printf("INCORRECT file was passed");
        return e_failure;
    }
        encInfo->src_image_fname = argv[2];

        //validate ".txt" file @ argv[3]
    if(argv[3] == NULL)
    {
        printf("No txt file was passed");
        return e_failure;
    }
    if(strstr(argv[3] , ".txt") == NULL)
    {
        printf("INCORRECT file was passed");
        return e_failure;
    }
        encInfo->secret_fname = argv[3];

    //optional output image file @argv[4]
    if(argv[4] == NULL)
    {
        encInfo->stego_image_fname =  "stego.bmp";
    }
    else if(strstr(argv[4] , ".bmp") == NULL)
    {
        printf("INCORRECT file was passed");
        return e_failure;
    }
    else 
        encInfo->stego_image_fname = argv[4];
        return e_success;
}

OperationType check_operation_type(char** argv)
{
    if(strcmp(argv[1] , "-e") == 0)
    {
        return e_encode;
    }
    else if(strcmp(argv[1] , "-d") == 0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupport;
    }
}
Status encode_size(int size, FILE *fptr_src_image, FILE *fptr_stego_image )
{
    char str[32]; //to store 4 bytes integer
    fread(str, 32, sizeof(char), fptr_src_image);
    encode_size_to_lsb(size, str);
    fwrite(str, 32, sizeof(char), fptr_stego_image);
    return e_success;
}

//encode the character in the lsb of the RGB
Status encode_size_to_lsb(int data, char *image_buffer)
{
    unsigned int mask = 1 << 31;
    for(int i=0; i<32; i++)
    {
        image_buffer[i] = ((image_buffer[i] & 0xFE ) | (data & mask) >> (31-i));
        mask = mask >> 1;
    }
      return e_success;
}

Status encode_secret_file_size(int size, EncodeInfo *encInfo)
{
    char str[32]; //to store 4 bytes integer
    fread(str, 32, sizeof(char), encInfo->fptr_src_image);
    encode_size_to_lsb(size, str);
    fwrite(str, 32, sizeof(char), encInfo->fptr_stego_image);
    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char ch;
    fseek(encInfo->fptr_secret, 0, SEEK_SET);
    for(int i=0; i < encInfo->size_secret_file; i++)
    {
        // Read 1 byte from the secret file into 'ch'
        fread(&ch, 1, 1, encInfo->fptr_secret);
        fread(encInfo->image_data, 8, sizeof(char), encInfo->fptr_src_image);
        encode_byte_to_lsb(ch, encInfo->image_data);
        fwrite(encInfo->image_data, 8, sizeof(char), encInfo->fptr_stego_image);
    }
 

    return e_success;
}
//copying the remaining bytes to stego file
Status copy_remaining_img_data(FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char ch;
    while(fread(&ch, 1,1,fptr_src_image) > 0)
    {
        fwrite(&ch,1,1, fptr_stego_image);
    }
        return e_success;
}
// doing encoding
Status do_encoding(EncodeInfo *encInfo)
{
    //check if all files were opened.
    int ret = open_files(encInfo);
    if(ret == e_failure)
    {
       puts("FAILED to OPEN ALL FILES");
       return e_failure;
    }
    if(check_capacity(encInfo) == e_failure)
    {
        puts("Check Capacity failed");
        return e_failure;
    }
      if(copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        printf("Failed to copy the header information");
        return e_failure;
    }
    else
    {
        printf("Header information copied successfully\n");
    }
    if(encode_magic_string(MAGIC_STRING, encInfo) == e_success)
    {
        puts("Magic string Encoded Successfully");
        if(encode_size(strlen(".txt"), encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
        {
            printf("Successfully encoded secret file extension size\n"); 
            if(encode_secret_file_extn(encInfo->extn_secret_file, encInfo) == e_success)
            {
                puts("Successfully encoded secret file extension");
                if(encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_success)
                {
                    puts("Successfully encoded the secret file size");
                   if(encode_secret_file_data(encInfo) == e_success)
                    {
                        puts("Secret file data encoded successfully");
                        if(copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
                        {
                            printf("Remaining bytes of data was copied successfully\n");
                        }
                        else
                        {
                            printf("Failed to copy the remaining bytes of data\n");
                            return e_failure;
                        }
                    }
                    else
                    {
                        puts("Failed to encode secret file data");
                        return e_failure;
                    }
                }
                else
                {
                    puts("Failed to encode secret file size");
                    return e_failure;
                }
            }
            else
            {
                puts("Failed to encode the secret file extension");
                return e_failure;
            }
        } 
        else
        {
            printf("Failed to encode the secret file extension size\n");
            return e_failure;
        }
    }
    else
    {
        puts("Failed to encode the Magic String");
        return e_failure;
    } 
}
//encoding the secret file extension
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    file_extn = ".txt";
    if(encode_data_to_image(file_extn, strlen(file_extn), encInfo->fptr_src_image, encInfo->fptr_stego_image, encInfo) == e_success)
    return e_success;   
}

//encode the character in the lsb of the RGB
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    unsigned char mask = 1 << 7;
    for(int i=0; i<8; i++)
    {
        image_buffer[i] = ((image_buffer[i] & 0xFE ) | (data & mask) >> (7-i));
        mask = mask >> 1;
    }
      return e_success;
}
//character encoding
Status encode_data_to_image(const char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image, EncodeInfo *encInfo)
{
    //call encode byte to lsb to encode the data one after the other
   for(int i = 0; i<size; i++)
   {
        //read 8 bytes of RGB from the source image
        fread(encInfo->image_data, 8, sizeof(char), fptr_src_image);
        encode_byte_to_lsb(data[i], encInfo->image_data);
        fwrite(encInfo->image_data, 8, sizeof(char), fptr_stego_image);
   }
   return e_success;
}
//encoding magic string 
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    //char buffer[8];
    //every character encoding will have to call this function
    if(encode_data_to_image(magic_string, strlen(magic_string), encInfo->fptr_src_image, encInfo->fptr_stego_image, encInfo) == e_success)
    {
        e_success;
    }
}

Status check_capacity(EncodeInfo *encInfo)
{
    //get secret file extension
        strcpy(encInfo->extn_secret_file, strchr(encInfo->secret_fname, '.'));
    //get the length of the extension
        encInfo->extn_size = strlen(encInfo->extn_secret_file);
    //get the secret file size
        fseek(encInfo->fptr_secret, 0, SEEK_END);
        encInfo->size_secret_file =  ftell(encInfo->fptr_secret);
    //going back to the pointer position 0
        rewind(encInfo->fptr_secret);
    //calculating the total size needed for encoding 
    int total_size_needed = 54 + 16 + 32 + (encInfo->extn_size * 8) + 32 + (encInfo->size_secret_file * 8);
    int bmp_file_size = get_image_size_for_bmp(encInfo->fptr_src_image);
    if(total_size_needed <= bmp_file_size)
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
  //  printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
   // printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

 Status open_files(EncodeInfo *encInfo)
{
    //open the source image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");
    //error handling
    if(encInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "Error: Unable to open the file %s\n", encInfo->src_image_fname);
        return e_failure;
    }
    //open secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    //error handling
    if(encInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "Error: Unable to open the file %s\n", encInfo->secret_fname);
        return e_failure;
    }
    //opening the stego file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");
    //error handling
     if(encInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "Error: Unable to open the file %s\n", encInfo->stego_image_fname);
        return e_failure;
    }
    //no failure found 
    return e_success;
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char header[54];
    //read 54 bytes from the source image
   // rewind(encInfo->fptr_src_image);
    fseek(fptr_src_image,0,SEEK_SET);
    fread(header, 54,sizeof(char), fptr_src_image);
    // copy 54 bytes to stego file
    fwrite(header, 54, sizeof(char),fptr_stego_image);
  //  ftell(fptr_stego_image);
    return e_success;
}
