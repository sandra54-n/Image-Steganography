/*
Sandra N
9/11/26
Project Name : Steganography
Verification :
The beautiful.bmp file and stego.bmp file have same file size.
The decoded output file is compared with the original secret file;
*/

#include <stdio.h>
#include "encode.h"
#include"decode.h"
#include "types.h"
#include<string.h>
#include "common.h"

int main(int argc, char **argv)
{
    //validateif we have sufficient no. of arguments here 2
    
    //check if the user has selected encoding or decoding
   if(check_operation_type(argv) == e_encode)
   {
    //if encoding
          printf("User selected encoding\n");
          EncodeInfo encoding;
          //call function to validate encoding arguments
          if(read_and_validate_encode_args(argv, &encoding) == e_success)
          {
            printf("Validated encoding arguments successfully\n");
            printf("<---------Started to encode-------->\n");
            //call function to do encoding
            if(do_encoding(&encoding) == e_success)
            {
                printf("Completed encoding successfully\n");
                
            }
            else
            {
                //print error message
                printf("Failed to encode succesfully\n");
                return -2;
            }
          }
          else
           {
            printf("Failed to validate encode arguments\n");
            return -1;
           }
   }
   //if decoding
   else if(check_operation_type(argv) == e_decode)
   {
    printf("User selected decoding\n");
    DecodeInfo decoding;
    //callfunction to validate arguments
    if(read_and_validate_decode_args(argv, &decoding) == e_success)
    {
        printf("Validated decoding arguments successfully\n");
    }
    //call do decoding function
    if(do_decoding(&decoding) == e_success)
    {
        printf("Completed decoding succesfully\n");
    }
    else
    {
        printf("Failed to decode successfully\n");
        return -4;
    }
   }
   else
   {
    //print alternatives if  wrong
    printf("Invalid argument\n Please Pass : \n");
    printf("For encoding : ./a.out -e beautiful.bmp secret.txt [stego.bmp]\n");
    printf("For decoding : ./a.out -d stego.bmp [output.txt]\n");
   }
   return 0;
}
//to check if user selected encoding or decoding
OperationType check_operation_type(char *argv[])
{
    //if e encoding
    if(strcmp(argv[1], "-e")== 0)//address of second string
    return e_encode ;
    // if d decoding
    else if(strcmp(argv[1], "-d") == 0)
    return e_decode ;
    else 
    return e_unsupported;
}