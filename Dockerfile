FROM gcc:latest
COPY . /usr/src/tokserver
WORKDIR /usr/src/tokserver
RUN g++ -o server main.cpp -lstdc++
CMD ["./server"]