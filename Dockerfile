FROM gcc:13-bookworm AS build
WORKDIR /app
COPY bus_fare_website.c .
RUN gcc -std=c11 -Wall -Wextra -O2 bus_fare_website.c -o bus_fare_website

FROM debian:bookworm-slim
WORKDIR /app
COPY --from=build /app/bus_fare_website /app/bus_fare_website
ENV PORT=8080
EXPOSE 8080
CMD ["/app/bus_fare_website"]
