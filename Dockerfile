FROM ubuntu:22.04
ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends wget ca-certificates \
    && rm -rf /var/lib/apt/lists/*

COPY third_party/userver/scripts/docs/en/deps/ubuntu-22.04.md /tmp/deps.md
RUN apt-get update \
    && apt-get install -y --no-install-recommends $(grep -v '^#' /tmp/deps.md | xargs) git \
    && rm -rf /var/lib/apt/lists/*

RUN git clone --depth 1 -b v4.3.18 https://github.com/CopernicaMarketingSoftware/AMQP-CPP.git /tmp/amqp-cpp \
    && cmake -S /tmp/amqp-cpp -B /tmp/amqp-cpp/build -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr \
    && cmake --build /tmp/amqp-cpp/build -j"$(nproc)" \
    && cmake --install /tmp/amqp-cpp/build \
    && rm -rf /tmp/amqp-cpp

WORKDIR /app
COPY third_party/userver /app/third_party/userver
COPY CMakeLists.txt /app/CMakeLists.txt
COPY src /app/src
COPY configs /app/configs

RUN cmake -S /app -B /app/build -DCMAKE_BUILD_TYPE=Release -GNinja \
    && cmake --build /app/build -j"$(nproc)"

EXPOSE 8096
CMD ["/app/build/events_bus", "--config=/app/configs/static_config.yaml"]
