/*
Sandra N
9/11/26
Project Name : Steganography
Verification :
The beautiful.bmp file and stego.bmp file have same file size.
The decoded output file is compared with the original secret file;
*/
#include <stdio.h>
#include "decode.h"
#include "types.h"
#include<string.h>
#include"common.h"
#include<stdlib.h>

Status dopen_files(DecodeInfo *decInfo)
{
    //open stego image
     decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "r");
    // Do Error handling
    if (decInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_image_fname);

    	return e_failure;
    }
    //open output.txt
     decInfo->fptr_output = fopen(decInfo->Output_fname, "w");
    // Do Error handling
    if (decInfo->fptr_output == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->Output_fname);

    	return e_failure;
    }
    return e_success;

}

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    //Validate the stego image file extension
    if(strcmp(strchr(argv[2], '.'), ".bmp") == 0)
    //Store the stego image filename
    decInfo -> stego_image_fname = argv[2];
    else
    return e_failure;
    if(argv[3] == NULL)
    decInfo -> Output_fname = "output.txt";
    else
    decInfo -> Output_fname = argv[3];
    return e_success;
}


Status skip_bmp_header(FILE *fptr_stego_image)
{
    //skip the file pointer to 54th position
  fseek(fptr_stego_image, 54, SEEK_SET);
  return e_success;
}

/* decode Magic String */
Status decode_magic_string( char *magic_string, DecodeInfo *decInfo)
{
  decode_image_to_data(magic_string, 2, decInfo);
  return e_success;
}
/* Decode function, which does the real decoding */
Status decode_image_to_data( char *data, int size, DecodeInfo *decInfo)
{
  char ch = 0;
  // outer loop for size times of magic string that is 2
  for(int i = 0; i < size; i++)
  {
    ch = 0;
    //inner loop for * times, each byte need 8 bytes
    for(int j = 0; j < 8; j++)
    {
        char image;
        //read one byte from stego image
        fread(&image, 1, 1, decInfo->fptr_stego_image);
        //store the LSB by shifting
        ch = (ch << 1) | (image & 1);
    }
    data[i] = ch;


  }
  return e_success;
}
//decode secret file extension size
Status decode_secret_file_extn_size(DecodeInfo *decInfo)//-
{
   char buffer[32];
   fread(buffer, 32 ,1, decInfo->fptr_stego_image);
   
   decInfo->extn_size = decode_lsb_to_int(buffer); 
   return e_success;
}
/* decode secret file extenstion */
//directly store file_size in structure member
Status decode_secret_file_extn(DecodeInfo *decInfo)//-
{
    //merge the output filename with decoded extension then open the file in write mode
//inside secret file extemsion
  char buffer[8];
  //Read the encode extension one byte at a time
  for(int i = 0; i < decInfo->extn_size; i++)
  {
  fread(buffer, 8, 1, decInfo-> fptr_stego_image);
  //Decode one byte of secret file extension
  decInfo->extn_secret_file[i]= decode_lsb_to_byte(buffer);
  }
  //add null chaarcter to terminate the extension string 
  decInfo->extn_secret_file[decInfo->extn_size] = '\0';
  //allocate memory for output file name
  decInfo->Output_fname = malloc(strlen("Output") + strlen(decInfo->extn_secret_file) + 1);
  if(decInfo->Output_fname == NULL)
  {
    return e_failure;
  }
  /*printf("Extension size = %d\n", decInfo->extn_size);
  printf("Decoded extension = %s\n", decInfo->extn_secret_file);*/
  //create output filename using decoded extension
  strcpy(decInfo->Output_fname, "output");
  //open output file in output mode
  strcat(decInfo->Output_fname, decInfo->extn_secret_file);
  
  decInfo->fptr_output = fopen(decInfo->Output_fname, "w");
  return e_success;
}


/* Decode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo)//-
{
    char buffer[32];
   // printf("Decoded file size = %ld\n", decInfo->file_size);
   //Read 32 bytes from stego image
    fread(buffer, 32, 1, decInfo->fptr_stego_image);
    //decode file size ans stofe it in structure member
    decInfo->file_size = decode_lsb_to_int(buffer);
    return e_success;
}

/* Decode secret file data*/
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char buffer[8];
    char ch;
    //loop file size times
    for(int i = 0; i < decInfo->file_size; i++)
    {
        //read 8 bytes from stego image
        fread(buffer, 8, 1, decInfo->fptr_stego_image);
        //store the secret file data  in  ch
        ch = decode_lsb_to_byte(buffer);
        //write contents of ch into output file
        fwrite(&ch, 1, 1, decInfo->fptr_output);
    }
    return e_success;
}




/* Decode a LSB to byte of image data array */
char decode_lsb_to_byte(char *image_buffer)
{
  char decode = 0;
  for(int i = 0; i < 8; i++)
  {
    decode = (decode << 1) | (image_buffer[i] & 1);
  }
  return decode;
}
//char decode_lsb_to_byte(char *image_buffer);
int decode_lsb_to_int(char* image_buffer)
{
    int decoded = 0;
    for(int i = 0; i < 32; i++)
    {
        int bit = image_buffer[i] & 1;
       decoded = (decoded << 1) | bit;

    }
    return decoded;
}

Status do_decoding(DecodeInfo *decInfo)
{
    //open files req for decoding in req modes
    if(dopen_files(decInfo) == e_success)
    {
        printf("Opened required files successfully\n ");
    }
    else
    {
        printf("Failed to open files succesfully\n");
        return e_failure;
    }
    //skip the header content
    if(skip_bmp_header(decInfo->fptr_stego_image) == e_success)
    {
        printf("Skipped the bmp header succesfully\n");
    }
    else
    {
        printf("Failed to skip the bmp header successfully\n");
        return e_failure;
    }
    char magic_string[3];
    //decode magic string
    if(decode_magic_string(magic_string, decInfo) == e_success)
    {
        printf("Decoded magic string successfully\n");
    }
    else
    {
        printf("Failed to decode magicstring successfully\n");
        return e_failure;
    }
    do
    {
        //read magic string from user
    printf("Enter the magic string to proceed : ");
    scanf("%s", magic_string);
    //if it matches with the program proceed
    if(strcmp(magic_string,MAGIC_STRING) == 0)
    {
        printf("Entered magic string is correct\n");
        //decode step  by step
        if(decode_secret_file_extn_size(decInfo) == e_success)
        {
           printf("Decoded secret file extension size successfully\n");
        }
        else
        {
            printf("Failed to decode secret file extension size \n");
            return e_failure;
        }
        if(decode_secret_file_extn(decInfo) == e_success)
        {
           printf("Decoded secret file extension successfully\n");
        }
        else
        {
            printf("Failed to decode secret file extension  \n");
            return e_failure;
        }
        if(decode_secret_file_size(decInfo) == e_success)
        {
            printf("Decoded secret file size successfully\n");
        }
        else
        {
            printf("Failed to decode secret file size successfully\n");
            return e_failure;
        }
        if(decode_secret_file_data(decInfo) == e_success)
        {
            printf("Decoded secret file data successfully\n");
        }
        else
        {
            printf("Failed to decode secret file data successfully\n");
            return e_failure;
        }

        break;
    }
    else
    {
        printf("Your magic string is incorrect\n");
        
    }
}while(1);

    return e_success;
}