FROM gcc:13

RUN apt update && apt install -y \
    cmake \
    libpq-dev \
    git \
    && rm -rf /var/lib/apt/lists/*

RUN git clone https://github.com/jtv/libpqxx.git && \
    cd libpqxx && \
    git checkout 7.10.2 && \
    cmake -B build -DCMAKE_POSITION_INDEPENDENT_CODE=ON && \
    cmake --build build -j && \
    cmake --install build

WORKDIR /app
COPY . .

RUN cmake -B build && cmake --build build -j

EXPOSE 8080

CMD ["sh", "-c", "./myteams_server $SERVER_PORT"]
# sh -c pour garder les variables d'environnement