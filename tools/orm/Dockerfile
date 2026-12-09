FROM debian:trixie-slim

RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        drogon \
        jq \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /generator

COPY model.json /generator/model.json

CMD ["drogon_ctl", "version"]