FROM gcc:13-bookworm

RUN apt-get update && \
    apt-get install -y --no-install-recommends \
        cmake \
        cppcheck \
        gcovr \
        git \
        bash \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /workspace