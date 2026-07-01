#!/bin/bash

echo "Building Producer and Consumer..."

g++ -o producer src/producer.cpp src/SharedMemoryIPC.cpp -lrt -pthread
g++ -o consumer src/consumer.cpp src/SharedMemoryIPC.cpp -lrt -pthread

echo "Build Complete!"
echo "Run producer in one terminal: ./producer"
echo "Run consumer in another terminal: ./consumer"