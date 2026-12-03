FROM ubuntu:22.04

RUN apt-get update && apt-get install -y \
    g++ cmake make git unzip \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY . .

RUN cmake -B build && cmake --build build
RUN ctest --test-dir build --output-on-failure

CMD ["./build/monitor_app"]
