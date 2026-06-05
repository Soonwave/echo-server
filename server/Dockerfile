FROM ubuntu:22.04 AS builder
RUN apt-get update && apt-get install -y g++
WORKDIR /app
COPY server.cpp .
RUN g++ -O2 -o udp_nf server.cpp
FROM ubuntu:22.04
RUN apt-get update && apt-get install -y netcat-openbsd && rm -rf /var/lib/apt/lists/*
COPY --from=builder /app/udp_nf .
EXPOSE 8080/udp
HEALTHCHECK --interval=15s --timeout=3s --retries=3 \
  CMD nc -uz 127.0.0.1 8080 || exit 1
CMD ["./udp_nf"]
