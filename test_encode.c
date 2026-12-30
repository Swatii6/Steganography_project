/*******************************************************************************
----------------------------------DOCUMENTATION--------------------------------
NAME         : SWATI GHODESWAR
DATE         : 08-09-2026
DESCRIPTION  : LSB IMAGE STEGANOGRAPHY
--------------------------------------------------------------------------------
********************************************************************************/

#include<stdio.h>
#include<unistd.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

int main(int argc, char** argv)
{
    //check if the operation performed is encoding or decoding 
    int ret = check_operation_type(argv);
    DecodeInfo decodeInfo;     
    uint img_size;
    EncodeInfo encInfo;
    if(ret == e_encode)
    {
        puts("YOU CHOSE TO ENCODE");
        //validate the CLA Inputs
        ret = read_and_validate_encode_args(argv, &encInfo);
        if(ret == e_failure)
        { 
            puts("Failed to Validate the input arguments.");
            return 0;
        }
        puts("Read and Validation of Encode Arguments is Successful !...");
        //encoding  
        ret = do_encoding(&encInfo);
        if(ret == e_failure)
        {
            puts("Encoding Failed!!!!!");
            return 0;
        }
            puts("Encoding Completed !!....");
            return 0;
    }
    else if(ret == e_decode)
    {
        puts("YOU CHOSE TO DECODE");
        ret = read_and_validate_decode_arg(&decodeInfo, argv);
        if(ret == d_success)
        {
            puts("Read and Validation of Decode Arguments is Successful !...");
        }
        ret = do_decoding(&decodeInfo, argv);
        if(ret == d_failure)
          {
            puts("Decoding Failed!!!!!");
            return 0;
          }
        puts("Decoding Completed !!....");
        return 0;
    }
    else if(ret == e_unsupport)
    {
        puts("\n===============INVALID INPUT===============");
        sleep(1);
        puts("---------PLEASE ENTER INPUT AS PER FOLLOWING-----------");
        puts("              |   |   |   |   |   |       ");
        puts("              V   V   V   V   V   V       ");
        sleep(1);
        puts("---->FOR ENCODING ENTER : ./a.out -e beautiful.bmp secret.txt stego.bmp");
        puts("---->FOR DECODING ENTER : ./a.out -d stego.bmp" );
        puts("===============================================\n");
    }
     
    return 0;
}
 
