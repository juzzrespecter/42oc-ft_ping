FROM debian:trixie-slim AS build

WORKDIR /opt
COPY . .

RUN apt update && apt install -y make gcc

RUN make build

FROM debian:trixie-slim AS deploy

RUN apt update && \
    apt install --no-install-recommends inetutils-ping -y && \
    rm -rf /var/apt/lists/*

COPY --from=build /opt/ft_ping /usr/local/bin/ft_ping

ENTRYPOINT ["ft_ping"]
CMD ["--help"]