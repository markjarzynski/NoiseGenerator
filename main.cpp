#include "noise.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <string.h>

int usage()
{
    printf("Usage: main -w width -h height -s scale\n");
    return 1;
}

int main(int argc, char** argv)
{
    int width = 256, height = 256;
    float scale = 8.f, alpha = 0.f;
    float2 period = float2(0.f, 0.f);

    int c;
    while ((c = getopt(argc, argv, "w:h:s:a:p:")) != -1)
    {
        switch (c)
        {
        case 'w':
            width = atoi(optarg);
            break;
        case 'h':
            height = atoi(optarg);
            break;
        case 's':
            scale = atof(optarg);
            break;
        case 'a':
            alpha = atof(optarg);
            break;
        case 'p':
            {
                char* token = strtok(optarg, ",");
                if (token) {
                    period.x = atof(token);
                    token = strtok(NULL, ",");
                    if (token) {
                        period.y = atof(token);
                    }
                }
            }
            break;
        default:
            return usage();
        }
    }

    uint8_t* pixels = (uint8_t*) malloc(width * height * 4);
    if (!pixels)    {
        fprintf(stderr, "Failed to allocate memory for image\n");
        return 1;
    } 

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            float2 uv = float2((float)x / width, (float)y / height);
            float n = psrdnoise(uv * scale, period, alpha) * 0.5f + 0.5f;
            uint8_t value = (uint8_t) (clamp(n) * 255.f);
            int idx = (y * width + x) * 4;
            pixels[idx] = value;
            pixels[idx + 1] = value;
            pixels[idx + 2] = value;
            pixels[idx + 3] = 255;
        }
    }

    FILE* fp = fopen("noise.ppm", "wb");
    if (!fp) {
        fprintf(stderr, "Failed to open output file\n");
        free(pixels);
        return 1;
    }

    // Write PPM header
    fprintf(fp, "P6\n%d %d\n255\n", width, height); 
    // Write pixel data
    for (int i = 0; i < width * height; i++) {
        fputc(pixels[i * 4], fp);     // R
        fputc(pixels[i * 4 + 1], fp); // G
        fputc(pixels[i * 4 + 2], fp); // B
    }

    fclose(fp);
    free(pixels);

    return 0;
}