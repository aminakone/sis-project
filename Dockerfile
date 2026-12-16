FROM ubuntu:24.04 AS build
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential cmake pkg-config libpqxx-dev \
    && rm -rf /var/lib/apt/lists/*
WORKDIR /src
COPY CMakeLists.txt ./
COPY src ./src
COPY include ./include
COPY tests ./tests
RUN cmake -S . -B build && cmake --build build

FROM ubuntu:24.04
RUN apt-get update && apt-get install -y --no-install-recommends \
    libpqxx-7.8t64 postgresql-client \
    && rm -rf /var/lib/apt/lists/*
COPY --from=build /src/build/sis /usr/local/bin/sis
COPY --from=build /src/build/sis_tests /usr/local/bin/sis_tests
CMD ["tail", "-f", "/dev/null"]
