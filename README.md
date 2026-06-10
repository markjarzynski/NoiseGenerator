Noise Generator
===============

Stand alone noise generator and export to a ppm file.

To compile:

```
make
```

To run:

```
./main -w 1024 -h 1024 -s 16 -p 16,16
```

Use ImageMagick to convert to a png.

```
convert noise.ppm noise.png
```

Use texconv.exe to convert to a DDS.

```
texconv.exe noise.png -m 0 -f BC4_UNORM
```