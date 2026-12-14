#ifndef ENCODE_H
#define ENCODE_H

#include <stdio.h>
#include "types.h"

#define MAX_MESSAGE_SIZE 1000
#define MAX_IMAGE_BUF_SIZE 8

typedef struct _EncodeInfo
{
    char *src_image_fname;
    FILE *fptr_src_image;

    uint image_capacity;

    char secret_message[MAX_MESSAGE_SIZE];
    int message_size;

    char *stego_image_fname;
    FILE *fptr_stego_image;

} EncodeInfo;


Status do_encoding(EncodeInfo *encInfo);

Status open_files(EncodeInfo *encInfo);

uint get_image_size_for_bmp(FILE *fptr_image);

Status check_capacity(EncodeInfo *encInfo);

Status copy_bmp_header(FILE *fptr_src_image,FILE *fptr_dest_image);

Status encode_magic_string(const char *magic_string,EncodeInfo *encInfo);

Status encode_secret_message(EncodeInfo *encInfo);

Status encode_data_to_image(char *data,int size,FILE *fptr_src_image,FILE *fptr_stego_image);

Status encode_byte_to_lsb(char data,char *image_buffer);

Status copy_remaining_img_data(FILE *fptr_src,FILE *fptr_dest);

#endif