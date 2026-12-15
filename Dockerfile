# Dockerfile for the SIS C++ CLI application (multi-stage build)

# ---------- Stage 1: build ----------
FROM ubuntu:24.04 AS build
ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update \
    && apt-get install -y --no-install-recommends build-essential cmake pkg-config libpqxx-dev libpq-dev \
    && rm -rf /var/lib/apt/lists/*
WORKDIR /app
COPY CMakeLists.txt .
COPY include/ include/
COPY src/ src/
COPY tests/ tests/
RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build

# ---------- Stage 2: runtime (only the binary + runtime library) ----------
FROM ubuntu:24.04
ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update \
    && apt-get install -y --no-install-recommends libpqxx-7.8t64 \
    && rm -rf /var/lib/apt/lists/*
RUN useradd --create-home --shell /usr/sbin/nologin sis
RUN mkdir -p /var/log/sis && chown sis:sis /var/log/sis
COPY --from=build /app/build/sis /usr/local/bin/sis
USER sis
ENTRYPOINT ["sis"]
CMD ["help"]
