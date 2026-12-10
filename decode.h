/*
Sandra N
9/11/26
Project Name : Steganography
Verification :
The beautiful.bmp file and stego.bmp file have same file size.
The decoded output file is compared with the original secret file;
*/
#ifndef DECODE_H
#define DECODE_H

#include "types.h" // Contains user defined types

/* 
 * Structure to store information required for
 * encoding secret file to source Image
 * Info about output and intermediate data is
 * also stored
 */

#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 5

typedef struct _DecodeInfo
{
    /* StegoImage info */
    char *stego_image_fname;
    FILE *fptr_stego_image;
    int extn_size;
    char extn_secret_file[MAX_FILE_SUFFIX];

    /* Output File Info */
    char *Output_fname;
    FILE *fptr_output;
    long int file_size;//we will decode file size
    

} DecodeInfo;


/* Decoding function prototype */

/* Read and validate Decode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform the decoding */
Status do_decoding(DecodeInfo *decInfo);

/* Get File pointers for i/p and o/p files */
Status dopen_files(DecodeInfo *decInfo);


/* skip bmp image header */
Status skip_bmp_header(FILE *fptr_stego_image);
/* decode Magic String */
Status decode_magic_string( char *magic_string, DecodeInfo *decInfo);
//decode secret file extension size
Status decode_secret_file_extn_size(DecodeInfo *decInfo);//-
/* decode secret file extenstion */
//directly store file_size in structure member
Status decode_secret_file_extn(DecodeInfo *decInfo);//-
//merge the output filename with decoded extension then open the file in write mode
//inside secret file extemsion

/* Decode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo);//-

/* Decode secret file data*/
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Decode function, which does the real encoding */
Status decode_image_to_data( char *data, int size, DecodeInfo *decInfo);


/* Decode a LSB to byte of image data array */
char decode_lsb_to_byte(char *image_buffer);
//char decode_lsb_to_byte(char *image_buffer);
int decode_lsb_to_int(char* image_buffer);



#endif
