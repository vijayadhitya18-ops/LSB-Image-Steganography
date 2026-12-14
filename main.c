#include <stdio.h>
#include <string.h>

#include "encode.h"
#include "decode.h"
#include "types.h"


int main()
{
    int choice;

    EncodeInfo encInfo;
    DecodeInfo decInfo;

    char source_image[100];
    char stego_image[100];

    char decode_image[100];


    while (1)
    {
        printf("\n===== STEGANOGRAPHY =====\n");
        printf("1. Encode\n");
        printf("2. Decode\n");
        printf("3. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);


        /* ENCODE */
        if (choice == 1)
        {
            printf("\nEnter source image file: ");
            scanf("%s", source_image);


            printf("Enter secret message: ");

            getchar();

            fgets(
                encInfo.secret_message,
                MAX_MESSAGE_SIZE,
                stdin);


            /* Remove newline */
            encInfo.secret_message[
                strcspn(encInfo.secret_message, "\n")] = '\0';


            encInfo.message_size =
                strlen(encInfo.secret_message);


            printf("Enter output stego image file: ");
            scanf("%s", stego_image);


            encInfo.src_image_fname =
                source_image;

            encInfo.stego_image_fname =
                stego_image;


            if (do_encoding(&encInfo) == e_success)
            {
                printf("\nEncoding successful!\n");
            }
            else
            {
                printf("\nEncoding failed!\n");
            }
        }


        /* DECODE */
        else if (choice == 2)
        {
            printf("\nEnter stego image file: ");
            scanf("%s", decode_image);


            decInfo.stego_image_fname =
                decode_image;


            if (do_decoding(&decInfo) == e_success)
            {
                printf("\nDecoding successful!\n");
            }
            else
            {
                printf("\nDecoding failed!\n");
            }
        }


        /* EXIT */
        else if (choice == 3)
        {
            printf("\nExiting...\n");
            break;
        }


        else
        {
            printf("\nInvalid choice!\n");
        }
    }


    return 0;
}