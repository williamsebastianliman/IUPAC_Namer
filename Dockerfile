FROM gcc:latest

WORKDIR /usr/src/app

COPY . .

RUN g++ -std=c++17 -o app *.cpp

CMD ["./app"]