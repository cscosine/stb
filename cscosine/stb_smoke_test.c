/* The two image headers of the package, with their implementations in one file: a 4x2 RGB image written to PNG in
 * memory and read back. */
#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image.h"
#include "stb_image_write.h"

#include <stdio.h>
#include <string.h>

typedef struct
{
  unsigned char data[4096];
  int size;
} buffer_t;

static void append(void* context, void* data, int size)
{
  buffer_t* buffer = (buffer_t*)context;
  if (buffer->size + size <= (int)sizeof(buffer->data))
  {
    memcpy(buffer->data + buffer->size, data, (size_t)size);
  }
  buffer->size += size;
}

int main(void)
{
  enum
  {
    width = 4,
    height = 2,
    channels = 3
  };
  unsigned char pixels[width * height * channels];
  for (int i = 0; i < width * height * channels; ++i)
  {
    pixels[i] = (unsigned char)(i * 9);
  }

  buffer_t png = {{0}, 0};
  if (!stbi_write_png_to_func(append, &png, width, height, channels, pixels, width * channels) ||
      png.size > (int)sizeof(png.data))
  {
    fprintf(stderr, "stbi_write_png_to_func failed\n");
    return 1;
  }

  int w = 0;
  int h = 0;
  int c = 0;
  unsigned char* loaded = stbi_load_from_memory(png.data, png.size, &w, &h, &c, channels);
  if (loaded == NULL || w != width || h != height || c != channels ||
      memcmp(loaded, pixels, sizeof(pixels)) != 0)
  {
    fprintf(stderr, "stbi_load_from_memory: wrong image\n");
    stbi_image_free(loaded);
    return 1;
  }
  stbi_image_free(loaded);
  printf("stb: PNG %dx%d written and read back\n", w, h);
  return 0;
}
