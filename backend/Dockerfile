FROM gcc:13-bookworm AS build
WORKDIR /app
RUN apt-get update && apt-get install -y --no-install-recommends libcurl4-openssl-dev && rm -rf /var/lib/apt/lists/*
COPY . .
RUN make clean && make

FROM debian:bookworm-slim
WORKDIR /app
RUN apt-get update && apt-get install -y --no-install-recommends libcurl4 ca-certificates && rm -rf /var/lib/apt/lists/*
COPY --from=build /app/sms_server /app/sms_server
EXPOSE 8080
CMD ["/app/sms_server"]
