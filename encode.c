#include <stdio.h>
#include <string.h>

#include "encode.h"
#include "common.h"


/* Get BMP image size */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width;
    uint height;

    fseek(fptr_image, 18, SEEK_SET);

    fread(&width, sizeof(int), 1, fptr_image);
    fread(&height, sizeof(int), 1, fptr_image);

    printf("width = %u\n", width);
    printf("height = %u\n", height);

    return width * height * 3;
}


/* Open files */
Status open_files(EncodeInfo *encInfo)
{
    encInfo->fptr_src_image =
        fopen(encInfo->src_image_fname, "r");

    if (encInfo->fptr_src_image == NULL)
    {
        printf("ERROR: Unable to open source image\n");
        return e_failure;
    }


    encInfo->fptr_stego_image =
        fopen(encInfo->stego_image_fname, "w");

    if (encInfo->fptr_stego_image == NULL)
    {
        printf("ERROR: Unable to open output image\n");
        fclose(encInfo->fptr_src_image);
        return e_failure;
    }

    return e_success;
}


/* Check capacity */
Status check_capacity(EncodeInfo *encInfo)
{
    uint required_capacity;

    encInfo->image_capacity =
        get_image_size_for_bmp(encInfo->fptr_src_image);

    /*
     * Magic string + message size + message
     *
     * Every byte requires 8 image bytes.
     */
    required_capacity =
        (strlen(MAGIC_STRING)
         + sizeof(int)
         + encInfo->message_size) * 8;


    if (encInfo->image_capacity >= required_capacity)
    {
        return e_success;
    }

    return e_failure;
}


/* Copy BMP header */
Status copy_bmp_header(FILE *fptr_src_image,FILE *fptr_dest_image)
{
    char header[54];

    fseek(fptr_src_image, 0, SEEK_SET);

    fread(header, 54, 1, fptr_src_image);

    fwrite(header, 54, 1, fptr_dest_image);

    return e_success;
}


/* Encode one byte into 8 image bytes */
Status encode_byte_to_lsb(char data,char *image_buffer)
{
    int i;

    for (i = 0; i < 8; i++)
    {
        int bit;

        bit = (data >> (7 - i)) & 1;

        image_buffer[i] =
            image_buffer[i] & ~1;

        image_buffer[i] =
            image_buffer[i] | bit;
    }

    return e_success;
}


/* Encode data into image */
Status encode_data_to_image(char *data,int size,FILE *fptr_src_image,FILE *fptr_stego_image)
{
    char image_buffer[8];

    int i;

    for (i = 0; i < size; i++)
    {
        fread(image_buffer, 8, 1, fptr_src_image);

        encode_byte_to_lsb(data[i], image_buffer);

        fwrite(image_buffer, 8, 1, fptr_stego_image);
    }

    return e_success;
}


/* Encode magic string */
Status encode_magic_string(const char *magic_string,EncodeInfo *encInfo)
{
    return encode_data_to_image(
        (char *)magic_string,
        strlen(magic_string),
        encInfo->fptr_src_image,
        encInfo->fptr_stego_image);
}


/* Encode message size */
Status encode_message_size(EncodeInfo *encInfo)
{
    int size;

    size = encInfo->message_size;

    return encode_data_to_image(
        (char *)&size,
        sizeof(int),
        encInfo->fptr_src_image,
        encInfo->fptr_stego_image);
}


/* Encode secret message */
Status encode_secret_message(EncodeInfo *encInfo)
{
    return encode_data_to_image(
        encInfo->secret_message,
        encInfo->message_size,
        encInfo->fptr_src_image,
        encInfo->fptr_stego_image);
}


/* Copy remaining image data */
Status copy_remaining_img_data(FILE *fptr_src,FILE *fptr_dest)
{
    char ch;

    while (fread(&ch, 1, 1, fptr_src) == 1)
    {
        fwrite(&ch, 1, 1, fptr_dest);
    }

    return e_success;
}


/* Main encoding function */
Status do_encoding(EncodeInfo *encInfo)
{
    printf("\n--- Encoding Started ---\n");


    /* Step 1 */
    if (open_files(encInfo) == e_failure)
    {
        return e_failure;
    }

    printf("SUCCESS: Files opened\n");


    /* Step 2 */
    if (check_capacity(encInfo) == e_failure)
    {
        printf("ERROR: Image capacity is insufficient\n");
        return e_failure;
    }

    printf("SUCCESS: Image has enough capacity\n");


    /* Step 3 */
    copy_bmp_header(
        encInfo->fptr_src_image,
        encInfo->fptr_stego_image);

    printf("SUCCESS: BMP header copied\n");


    /* Step 4 */
    encode_magic_string(
        MAGIC_STRING,
        encInfo);

    printf("SUCCESS: Magic string encoded\n");


    /* Step 5 */
    encode_message_size(encInfo);

    printf("SUCCESS: Message size encoded\n");


    /* Step 6 */
    encode_secret_message(encInfo);

    printf("SUCCESS: Secret message encoded\n");


    /* Step 7 */
    copy_remaining_img_data(
        encInfo->fptr_src_image,
        encInfo->fptr_stego_image);

    printf("SUCCESS: Remaining image data copied\n");


    fclose(encInfo->fptr_src_image);
    fclose(encInfo->fptr_stego_image);


    printf("\n--- Encoding Completed ---\n");

    return e_success;
}