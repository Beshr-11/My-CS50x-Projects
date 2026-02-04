#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef uint8_t BYTE;

int main(int argc, char *argv[])
{
    // Accept a single command-line argument
    if (argc != 2)
    {
        printf("Usage: ./recover FILE\n");
        return 1;
    }
    // • Open memory card
    FILE *card = fopen(argv[1], "r");

    // • Look for beginning of a JPEG
    BYTE *block = malloc(512 * sizeof(BYTE));
    int jpg_num = 0;
    char *fileName = malloc(8 * sizeof(char));
    FILE *img;
    int byts_in_block = -1;
    // bool loop = true;
    while (byts_in_block != 0)
    {
        byts_in_block = fread(block, sizeof(BYTE), 512, card);

        if (byts_in_block != 0)
        {
            if (block[0] == 0xff && block[1] == 0xd8 && block[2] == 0xff &&
                (block[3] & 0xf0) == 0xe0)
            {
                // Making a new jpeg

                // • close the privose file if is it exist
                if (jpg_num != 0 && img != NULL)
                    fclose(img);

                // • Making a new name for the file
                sprintf(fileName, "%03i.jpg", jpg_num);
                jpg_num++;

                // • making the file with the right name
                img = fopen(fileName, "w");
                if (img == NULL)
                {
                    free(block);
                    free(fileName);
                    fclose(card);
                    printf("Could not create image file.\n");
                    return 1;
                }

                // Write to the file this data that we got from the card
                fwrite(block, sizeof(BYTE), 512, img);
            }
            else if (jpg_num != 0)
            {
                // Write to the file this data that we got from the card
                fwrite(block, sizeof(BYTE), 512, img);
            }
        }
    }

    free(block);
    free(fileName);
    if (img != NULL)
        fclose(img);
    fclose(card);
}
