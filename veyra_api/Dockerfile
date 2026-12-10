# =========================================================
# DEVELOPMENT STAGE
# =========================================================

FROM debian:trixie-slim AS development

RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        cmake \
        g++ \
        make \
        gdb \
        git \
        curl \
        ca-certificates \
        libdrogon-dev \
        libjsoncpp-dev \
        libpq-dev \
        libssl-dev \
        uuid-dev \
        zlib1g-dev \
        libbrotli-dev \
        libhiredis-dev \
        libsqlite3-dev \
        libmariadb-dev \
        libyaml-cpp-dev \
        libgtest-dev \
        libgmock-dev \
    && rm -rf /var/lib/apt/lists/*

# =========================================================
# BUILD STAGE
# =========================================================

FROM development AS build

WORKDIR /src

COPY CMakeLists.txt .
COPY src/ src/

RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
    && cmake --build build --parallel

# =========================================================
# RUNTIME STAGE
# =========================================================

FROM debian:trixie-slim AS runtime

RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        libdrogon1t64 \
        libpq5 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY --from=build /src/build/veyra_api ./veyra_api

ENV VEYRA_HOST=0.0.0.0
ENV VEYRA_PORT=8080

EXPOSE 8080

CMD ["./veyra_api"]