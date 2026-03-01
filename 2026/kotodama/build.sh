#!/bin/bash
docker run -p 1337:1337 --privileged $(docker build -q .)