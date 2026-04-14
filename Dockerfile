FROM ubuntu:22.04 AS builder
ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y \
    build-essential cmake git curl zip unzip tar pkg-config

# vcpkg
RUN git clone https://github.com/Microsoft/vcpkg.git /vcpkg
RUN /vcpkg/bootstrap-vcpkg.sh

WORKDIR /app
COPY vcpkg.json CMakeLists.txt main.cpp ./


# Сборка 
RUN cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=/vcpkg/scripts/buildsystems/vcpkg.cmake
RUN cmake --build build --config Release


FROM ubuntu:22.04
WORKDIR /app

COPY --from=builder /app/build/server .

EXPOSE 3030
CMD ["./server"]
