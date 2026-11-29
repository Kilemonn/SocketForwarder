# Build image with tag

# MAKE SURE VERSION IN main.cpp MATCHES

# docker build -t kilemon/socket-forwarder:0.1.0 .
# docker tag kilemon/socket-forwarder:0.1.0 kilemon/socket-forwarder:latest
#
# Push image to remote
# docker push kilemon/socket-forwarder:0.1.0

# FROM alpine:3.20.2 AS builder
FROM ubuntu:24.04 AS builder

WORKDIR /builder

# For alpine linux
# RUN apk update && apk upgrade && apk add g++ cmake make git bluez-dev glib-dev bluez gdb

RUN apt update && apt install g++ cmake make git libbluetooth-dev libglib2.0-dev bluez gdb uuid-dev liblog4cxx-dev -y

COPY ./socket-forwarder ./socket-forwarder
COPY ./tests ./tests
COPY ./CMakeLists.txt ./CMakeLists.txt

RUN ["cmake", "-B", "build", "."]

WORKDIR /builder/build
RUN ["make", "all"]

# Run the test executable directly so output logs are sent to stdout
WORKDIR /builder/build/tests
RUN ["./SocketForwarderTests"]

FROM ubuntu:24.04 AS log4cxx-builder

RUN apt-get update && apt-get install -y --no-install-recommends \
        build-essential cmake wget ca-certificates \
        libapr1-dev libaprutil1-dev libexpat1-dev \
    && rm -rf /var/lib/apt/lists/*

# Build log4cxx 1.8.0 and install into /usr/local (for building your app)
# AND into a staging dir (to copy into the runtime image)
RUN cd /tmp \
    && wget https://downloads.apache.org/logging/log4cxx/1.8.0/apache-log4cxx-1.8.0.tar.gz \
    && tar xf apache-log4cxx-1.8.0.tar.gz \
    && cmake -S apache-log4cxx-1.8.0 -B build \
         -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF \
         -DCMAKE_INSTALL_PREFIX=/usr/local \
    && cmake --build build -j"$(nproc)" \
    && cmake --install build \
    && DESTDIR=/staging cmake --install build \
    && ldconfig \
    && rm -rf /tmp/apache-log4cxx-1.8.0* /tmp/build

# FROM alpine:3.20.2 AS runner
FROM ubuntu:24.04 AS runner

WORKDIR /socket-forwarder

# For alpine linux
# RUN apk update && apk upgrade && apk add libstdc++

# RUN apt update && apt upgrade -y && apt install liblog4cxx-dev -y && rm -rf /var/cache/apt/archives/* && rm -rf /var/lib/apt/lists/*
# RUN apt update && apt upgrade -y && rm -rf /var/cache/apt/archives/* && rm -rf /var/lib/apt/lists/*
RUN apt-get update && apt-get install -y --no-install-recommends \
        libaprutil1 libexpat1 \
    && rm -rf /var/lib/apt/lists/*

COPY --from=log4cxx-builder /staging/usr/local/lib/liblog4cxx.so* /usr/local/lib/
RUN ldconfig

COPY --from=builder /builder/build/SocketForwarder /socket-forwarder/SocketForwarder

ENTRYPOINT ["./SocketForwarder"]
