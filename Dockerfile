FROM ubuntu:latest

ENV DEBIAN_FRONTEND=noninteractive \
    TZ="Asia/Taipei" \
    LANG="en_US.UTF-8" \
    TERM="xterm-256color"

RUN set -xe && \
    echo "========== Installing dependencies ==========" && \
    apt-get update -y && \
    apt-get install -y --no-install-recommends \
    # Basic System and Network Tools
    software-properties-common \
    git \
    locales \
    # Development Tools
    build-essential \
    cmake \
    make \
    gcc \
    g++ \
    pkg-config \
    tzdata && \
    apt-get clean && \
    rm -rf /var/lib/apt/lists/*

RUN set -xe && \
    echo "========== Setting locale ==========" && \
    locale-gen ${LANG} && \
    update-locale LANG=${LANG} && \
    echo "========== Setting timezone ==========" && \
    ln -snf /usr/share/zoneinfo/${TZ} /etc/localtime && \
    echo ${TZ} > /etc/timezone

# Create working directory
WORKDIR /app/get-current-time-comparison

CMD ["/bin/bash", "--login"]
