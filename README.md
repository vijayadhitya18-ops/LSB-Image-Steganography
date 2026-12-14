# LSB Image Steganography

A command-line C project that uses the **Least Significant Bit (LSB)** technique to hide a text message inside a BMP image and extract it later.

## Features

- Encode a text message into a BMP image.
- Decode a message from an encoded BMP image.
- Check whether the image has enough capacity for the message.
- Use a magic string (`#*`) to identify an encoded image.

## Project files

| File | Description |
|---|---|
| `main.c` | Menu and user interaction for encoding and decoding |
| `encode.c`, `encode.h` | Message encoding and image handling |
| `decode.c`, `decode.h` | Message extraction from the image |
| `common.h` | Shared magic-string definition |
| `types.h` | Status and operation type definitions |

## Build

Compile the source files with GCC:

```bash
gcc main.c encode.c decode.c -o steg
```

## Run

On Linux:

```bash
./steg
```

On Windows:

```powershell
steg.exe
```

Choose **Encode** to provide a source BMP image, a message, and an output image filename. Choose **Decode** to provide the encoded BMP image.

## Notes

- Use a suitable BMP input image with enough pixel-data capacity for the message.
- The generated stego image is an output file; it is not included in this source repository.
- This repository contains the project source and headers. Build and test in your local environment.
