FROM gcc:latest

WORKDIR /app

COPY mmfs.h memory-fs.c ./

RUN gcc -o memory_demo memory-fs.c -Wall

CMD ["./memory_demo"]