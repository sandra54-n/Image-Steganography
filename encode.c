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
#include "types.h"
#include<string.h>
#include"common.h"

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
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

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
    // Src Image file
    //file pointer pointing to beautiful.bmp
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    //check if proper bmp file is passed
    //just check extension
    if(strcmp(strchr(argv[2], '.'), ".bmp") == 0)
    encInfo -> src_image_fname = argv[2];
    else
    return e_failure;
//check if proper txt file is passed
    if(strcmp(strrchr(argv[3], '.'), ".txt") == 0)
    encInfo -> secret_fname = argv[3];
    else
    return e_failure;
////check if the output file name is passed
    if(argv[4] == NULL)
    encInfo -> stego_image_fname = "stego.bmp";
    else
    encInfo -> stego_image_fname = argv[4];
    return e_success;

}

Status check_capacity(EncodeInfo *encInfo)
{
encInfo -> image_capacity =  get_image_size_for_bmp(encInfo -> fptr_src_image);
encInfo -> size_secret_file = get_file_size(encInfo -> fptr_secret);
if(encInfo -> image_capacity > (54 + (2 + 4 + 4 + 4 + encInfo -> size_secret_file)*8))
return e_success;
else
return e_failure;
}
uint get_file_size(FILE *fptr)
{
    //get the position of EOF for getting file size, as EOF indicate the last character of the file
    fseek(fptr, 0, SEEK_END);
    //return current position of the file pointer
    return ftell(fptr);
}
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    fseek(fptr_src_image, 0, SEEK_SET);
    char str[54];//string to copy 54 bytes of header from beautiful.bmp tp stego.bmp
    fread(str, 54,1, fptr_src_image);//read 54 bytes of header from beautiful.bmp
    fwrite(str, 54,1, fptr_dest_image);//write that 54 bytes to stego.bmp
    return e_success;
}
//Encode the key string 
Status encode_magic_string(char *magic_string, EncodeInfo *encInfo)
{
    //call encode data to image to convert to image
    encode_data_to_image(magic_string, 2, encInfo);
    return e_success;
}
Status encode_data_to_image(char *data, int size, EncodeInfo *encInfo)
{
    for(int i = 0; i < size; i++)
    {
        //for 1 byte of data we need 8 byte image data
        fread(encInfo -> image_data, 8, 1, encInfo ->fptr_src_image);
        //hide 1 char in these 8 bytes
        encode_byte_to_lsb(data[i], encInfo->image_data);
        //write the encoded data from beautiful.bmp to stego.bmp
        fwrite(encInfo->image_data, 8, 1, encInfo->fptr_stego_image);
    }
    return e_success;
}
/* Encode a byte into LSB of image data array */
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for(int i = 0; i < 8; i++)
    {
        image_buffer[i] = (image_buffer[i] & 0xFE) | ((data >> (7 - i)) & 1);
    } 
    return e_success;
}

Status encode_size_to_lsb(int data, char *image_buffer)
{
for(int i = 0; i < 32; i++)
    {
        image_buffer[i] = (image_buffer[i] & 0xFE) | ((data >> (31 - i)) & 1);
    } 
    return e_success;
}
//Encode secret file extension size
Status encode_secret_file_extn_size(int extn_size, EncodeInfo *encInfo)
{
   //Encode the extension size into stego.bmp
   char buffer[32];
   //1 byte encode we need 8 byte, here we need to encode 4, so 32 bytes data required
   //read 32 bytes from beautiful.bmp
   fread(buffer, 32, 1, encInfo-> fptr_src_image);
   //encode the extension size into the buffer
   encode_size_to_lsb(extn_size, buffer);
   //write the encoded data into stego.bmp
   fwrite(buffer, 32, 1, encInfo->fptr_stego_image);
   return e_success;
}
Status encode_secret_file_extn(char *file_extn, EncodeInfo *encInfo)
{
   encode_data_to_image(file_extn, strlen(file_extn),encInfo);
   return e_success;
}

/* Encode secret file size */
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    //buffer to read 32 bytes data
    char buffer[32];
    //read 32 bytes from beautiful.bmp
    fread(buffer, 32, 1, encInfo -> fptr_src_image);
    encode_size_to_lsb(file_size, buffer);
    //after encoding write into stego.bmp
    fwrite(buffer, 32, 1, encInfo->fptr_stego_image);
    return e_success;
}

/* Encode secret file data*/
Status encode_secret_file_data(EncodeInfo *encInfo)
{
  //we dont know file size, so we read each character 1 byte
  char ch;
  //rewind to keep file pointer to first position
  rewind(encInfo -> fptr_secret);
  //loop repeat for size of secret file times
  for(int i = 0; i < encInfo->size_secret_file; i++)
  {
    //read 1 byte of secret data
     fread(&ch, 1, 1, encInfo->fptr_secret);
    //encode the 1 byte of secret data form src to dest file
     encode_data_to_image(&ch, 1, encInfo);
     
  }
  return e_success;
}
Status copy_remaining_img_data(FILE *fptr_src_image, FILE *fptr_dest_image)
{
 char buffer[32];
 int bytes;
 //copy remaning image data  from source to destination
 //read 32 bytes at a time until the end of the source image
 for(; ;)
 {
    //Reading 32 bytes from source
 bytes = fread(buffer, 1, 32, fptr_src_image);
 //Stop copying when end of file is reached
 if(bytes == 0)
 {
    break;
 }
 //write the raed bytes to destination
 fwrite(buffer, 1, bytes, fptr_dest_image);
}
return e_success;
}

Status do_encoding(EncodeInfo *encInfo)
{
    //open required files in req modes
    if(open_files(encInfo) == e_success)
    {
       printf("Opened files succesfully\n");
    }
    else
    {
        //else print error message
        printf("Unable to open files\n");
        return e_failure;
    }
    
    //check beautiful.bmp is sufficient to perform encoding
    if(check_capacity(encInfo) == e_success)
    {
    printf("Check capacity is successfull\n");
    printf("\"%s\" File is suitable for encoding\n", encInfo -> src_image_fname);
    }
    else
    {
        printf("\"%s\" File is suitable for encoding\n", encInfo -> src_image_fname);
      return e_failure; 
    }
    //copy the header of beautiful.bmp to stego.bmp
    if(copy_bmp_header(encInfo -> fptr_src_image, encInfo -> fptr_stego_image)== e_success)
    {
        printf("Copied header succesfully\n");
    }
    else
    {
        printf("Failed to copy bmp header succesfully\n");
        return e_failure;
    }
    //encode the provided magic string
    if(encode_magic_string(MAGIC_STRING, encInfo) == e_success)
    {
        printf("Encoding magic string successfully\n");
    }
    else
    {
        printf("Failed to encode magic string\n");
        return e_failure;
    }
    char *extn = strstr(encInfo -> secret_fname, ".");
    printf("ext len => %ld\n", strlen(extn));
    //encode secret file extn size
    if(encode_secret_file_extn_size(strlen(extn), encInfo) == e_success)
    {
        printf("Encoding secret file extension size successfully\n");
    }
    else
    {
        printf("Failed to encode file extension size\n");
        return e_failure;
    }
    //encode secret file ext
    if(encode_secret_file_extn(extn, encInfo) == e_success)
    {
        printf("Encoding secret file extension succesfully\n");
    }
    else{
        printf("Failed to encode secret file extension\n");
        return e_failure;
    }
    //go to check capacity to get the structure member
   // printf("Secret file size = %ld\n", encInfo->size_secret_file);
    if(encode_secret_file_size(encInfo-> size_secret_file, encInfo) == e_success)
    {
      printf("Encoding secret file size succesfully\n");
    }
    else
    {
        printf("Failed to encode secret file size\n");
        return e_failure;
    }
    if(encode_secret_file_data(encInfo) == e_success)
    {
      printf("Encoding secret file data succesfully\n");
    }
    else
    {
        printf("Failed to encode secret file data\n");
        return e_failure;
    }
    //copy the remainig data of beautiful.bmp into stego.bmp
    if(copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image)== e_success)
    {
      printf("Copied remaining data  succesfully\n");
    }
    else
    {
        printf("Failed to copy remaining data\n");
        return e_failure;
    }
    return e_success;

}
