FROM ubuntu:24.04

RUN apt-get update

RUN apt-get install -y gcc make

WORKDIR /usr/local/asciisocket

COPY build/Makefile /usr/local/asciisocket/build/

COPY include/* /usr/local/asciisocket/include/

COPY src/* /usr/local/asciisocket/src/

RUN cd build && make setup

RUN cd build && make build

EXPOSE 5050

CMD ["./bin/server"]