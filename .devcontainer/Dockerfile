# Reproducible build environment — ESP32-C6 Smart LED Bulb
# REQ-FW-004: reproducible build environment (Docker container + pinned dependencies)
#
# Build: docker build -t smart-led-bulb-build .devcontainer/
# Run:   docker run --rm -v $(pwd):/workspace -w /workspace/firmware smart-led-bulb-build idf.py build

FROM ubuntu:22.04

# Pinned versions — update together when upgrading SDK
ARG ESP_IDF_VERSION=v5.4.1
ARG ESP_MATTER_TAG=v1.4.0
ARG PYTHON_VERSION=3.11

ENV DEBIAN_FRONTEND=noninteractive
ENV IDF_PATH=/opt/esp-idf
ENV ESP_MATTER_PATH=/opt/esp-matter
ENV IDF_TOOLS_PATH=/opt/esp-idf-tools

# System dependencies
RUN apt-get update && apt-get install -y --no-install-recommends \
    git \
    wget \
    curl \
    cmake \
    ninja-build \
    ccache \
    python3 \
    python3-pip \
    python3-venv \
    libusb-1.0-0-dev \
    libssl-dev \
    pkg-config \
    flex \
    bison \
    gperf \
    dfu-util \
    unzip \
    zip \
    ca-certificates \
    && rm -rf /var/lib/apt/lists/*

# Clone ESP-IDF at pinned version
RUN git clone --depth 1 --branch ${ESP_IDF_VERSION} \
    https://github.com/espressif/esp-idf.git ${IDF_PATH} && \
    cd ${IDF_PATH} && git submodule update --init --depth 1 --recursive

# Install ESP-IDF tools for ESP32-C6 only
RUN cd ${IDF_PATH} && ./install.sh esp32c6

# Clone esp-matter at pinned version
RUN git clone --depth 1 --branch ${ESP_MATTER_TAG} \
    https://github.com/espressif/esp-matter.git ${ESP_MATTER_PATH} && \
    cd ${ESP_MATTER_PATH} && git submodule update --init --depth 1 --recursive && \
    ./install.sh

# Python tool dependencies for host-side tools
COPY requirements-tools.txt /tmp/requirements-tools.txt
RUN pip3 install --no-cache-dir -r /tmp/requirements-tools.txt || true

# Source both environments in .bashrc for interactive use
RUN echo "source ${IDF_PATH}/export.sh > /dev/null 2>&1" >> /etc/bash.bashrc && \
    echo "source ${ESP_MATTER_PATH}/export.sh > /dev/null 2>&1" >> /etc/bash.bashrc

# Set up ccache for faster rebuilds
ENV CCACHE_DIR=/workspace/.ccache
RUN echo 'export PATH="/usr/lib/ccache:$PATH"' >> /etc/bash.bashrc

WORKDIR /workspace/firmware

# Default command: build the project
CMD ["/bin/bash", "-c", "source ${IDF_PATH}/export.sh && source ${ESP_MATTER_PATH}/export.sh && idf.py build"]
