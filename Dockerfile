FROM gcc:13

RUN apt update && apt install -y \
    cmake \
    libpq-dev \
    libpqxx-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY . .

RUN cmake -B build && cmake --build build -j

EXPOSE 8080

CMD ["sh", "-c", "./myteams_server $SERVER_PORT"]
# sh -c pour garder les variables d'environnement