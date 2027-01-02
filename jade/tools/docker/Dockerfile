FROM ubuntu:24.04
RUN apt-get update && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends build-essential binutils-arm-none-eabi gcc-arm-none-eabi libnewlib-arm-none-eabi libpng-dev git rsync python3 gdb-multiarch ca-certificates && rm -rf /var/lib/apt/lists/*
RUN git config --global --add safe.directory '*'
