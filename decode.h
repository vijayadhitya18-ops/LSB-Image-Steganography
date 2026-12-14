#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h"

#define MAX_MESSAGE_SIZE 1000

typedef struct _DecodeInfo
{
    char *stego_image_fname;
    FILE *fptr_stego_image;

    char secret_message[MAX_MESSAGE_SIZE];

    int message_size;

} DecodeInfo;


Status do_decoding(DecodeInfo *decInfo);

Status open_decode_files(DecodeInfo *decInfo);

Status decode_magic_string(DecodeInfo *decInfo);

Status decode_message_size(DecodeInfo *decInfo);

Status decode_secret_message(DecodeInfo *decInfo);

Status decode_byte_from_lsb(char *image_buffer,char *data);

Status decode_data_from_image(char *data,int size,FILE *fptr_stego_image);

#endif