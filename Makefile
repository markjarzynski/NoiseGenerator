all: main

main: main.cpp include/noise.h include/float2.h include/float3.h include/util.h
	g++ -o main -I include main.cpp

.PHONY: clean convert
clean:
	rm -f main noise.ppm

convert:
	convert noise.ppm noise.png