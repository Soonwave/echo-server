FROM ubuntu:22.04 AS builder
RUN apt-get update && apt-get install -y g++
WORKDIR /app
COPY client.cpp .
RUN g++ -O2 -o udp_client client.cpp

FROM ubuntu:22.04
WORKDIR /app
COPY --from=builder /app/udp_client .

CMD ["./udp_client"]
