#include <stdio.h>
#include <string.h>

#include "decode.h"
#include "common.h"


/* Open stego image */
Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image =
        fopen(decInfo->stego_image_fname, "r");

    if (decInfo->fptr_stego_image == NULL)
    {
        printf("ERROR: Unable to open stego image\n");
        return e_failure;
    }

    return e_success;
}


/* Decode one byte */
Status decode_byte_from_lsb(char *image_buffer,char *data)
{
    int i;

    *data = 0;

    for (i = 0; i < 8; i++)
    {
        *data =
            (*data << 1) |
            (image_buffer[i] & 1);
    }

    return e_success;
}


/* Decode data */
Status decode_data_from_image(char *data,int size,FILE *fptr_stego_image)
{
    char image_buffer[8];

    int i;

    for (i = 0; i < size; i++)
    {
        fread(image_buffer, 8, 1, fptr_stego_image);

        decode_byte_from_lsb(
            image_buffer,
            &data[i]);
    }

    return e_success;
}


/* Decode magic string */
Status decode_magic_string(DecodeInfo *decInfo)
{
    char magic_string[3];

    decode_data_from_image(
        magic_string,
        2,
        decInfo->fptr_stego_image);

    magic_string[2] = '\0';

    if (strcmp(magic_string, MAGIC_STRING) == 0)
    {
        printf("SUCCESS: Magic string matched\n");
        return e_success;
    }

    printf("ERROR: Magic string not matched\n");

    return e_failure;
}


/* Decode message size */
Status decode_message_size(DecodeInfo *decInfo)
{
    decode_data_from_image(
        (char *)&decInfo->message_size,
        sizeof(int),
        decInfo->fptr_stego_image);

    printf("Secret message size = %d\n",
           decInfo->message_size);

    return e_success;
}


/* Decode secret message */
Status decode_secret_message(DecodeInfo *decInfo)
{
    decode_data_from_image(
        decInfo->secret_message,
        decInfo->message_size,
        decInfo->fptr_stego_image);

    decInfo->secret_message[
        decInfo->message_size] = '\0';

    return e_success;
}


/* Main decoding function */
Status do_decoding(DecodeInfo *decInfo)
{
    printf("\n--- Decoding Started ---\n");


    if (open_decode_files(decInfo) == e_failure)
    {
        return e_failure;
    }

    printf("SUCCESS: File opened\n");


    /* Skip BMP header */
    fseek(
        decInfo->fptr_stego_image,
        54,
        SEEK_SET);


    /* Check magic string */
    if (decode_magic_string(decInfo) == e_failure)
    {
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }


    /* Decode message size */
    decode_message_size(decInfo);


    /* Check message size */
    if (decInfo->message_size >= MAX_MESSAGE_SIZE)
    {
        printf("ERROR: Message is too large\n");

        fclose(decInfo->fptr_stego_image);

        return e_failure;
    }


    /* Decode message */
    decode_secret_message(decInfo);


    printf("\nDecoded Message:\n");
    printf("%s\n", decInfo->secret_message);


    fclose(decInfo->fptr_stego_image);


    printf("\n--- Decoding Completed ---\n");

    return e_success;
}